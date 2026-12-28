#include "karne.hpp"

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <utility>

#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "tablo.hpp"

namespace okul {

Karne::Karne(std::string ogrenciNo) : ogrenciNo_(std::move(ogrenciNo)) {}

DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
    if (ders && bul(ders->kod) != nullptr) {
        throw GecersizKayit("öğrenci bu derse zaten kayıtlı: " + ders->kod);
    }
    return kayitlar_.ekleSona(DersKaydi(std::move(ders)));
}

DersKaydi* Karne::bul(const std::string& kod) {
    for (auto& k : kayitlar_) {
        if (k.ders().kod == kod) return &k;
    }
    return nullptr;
}

const DersKaydi* Karne::bul(const std::string& kod) const {
    for (const auto& k : kayitlar_) {
        if (k.ders().kod == kod) return &k;
    }
    return nullptr;
}

int Karne::tamKredi() const {
    int toplam = 0;
    for (const auto& k : kayitlar_) {
        if (k.tamMi()) toplam += k.ders().kredi;
    }
    return toplam;
}

double Karne::gano() const {
    const int kredi = tamKredi();
    if (kredi == 0) return 0;
    double toplam = 0;
    for (const auto& k : kayitlar_) {
        if (k.tamMi()) toplam += katsayi(k.ortalama()) * k.ders().kredi;
    }
    return toplam / kredi;
}

DonemOzeti Karne::donemOzeti(int yariyil, int gerekenKredi) const {
    DonemOzeti ozet;
    ozet.yariyil = yariyil;
    ozet.gereken = gerekenKredi;
    double toplam = 0;
    for (const auto& k : kayitlar_) {
        if (k.ders().yariyil != yariyil || !k.tamMi()) continue;
        ozet.notlanan += k.ders().kredi;
        toplam += katsayi(k.ortalama()) * k.ders().kredi;
        if (yuvarla(k.ortalama()) >= kGecmeNotu) ozet.kazanilan += k.ders().kredi;
    }
    if (ozet.notlanan > 0) ozet.ortalama = toplam / ozet.notlanan;
    return ozet;
}

namespace {
void dersYaz(std::ostream& os, const DersKaydi& k) {
    os << "\n" << k.ders().kod << " " << k.ders().ad << " (" << k.ders().kredi
       << " kredi)\n";
    std::size_t en = genislik("Ortalama");  // iki noktalar alt alta gelsin
    for (const auto& d : k.bilesenler()) en = std::max(en, genislik(d->ad()));
    for (const auto& d : k.bilesenler()) {
        os << "  " << doldur(d->ad(), en) << ": " << bicimle(d->puan(), 1) << "  ("
           << d->tur() << ", %" << bicimle(d->agirlik(), 0) << ")";
        const std::string ek = d->aciklama();
        if (!ek.empty()) os << " " << ek;
        os << "\n";
    }
    if (k.tamMi()) {
        os << "  " << doldur("Ortalama", en) << ": " << bicimle(k.ortalama(), 1)
           << "\n  " << doldur("Harf", en) << ": " << harfNotu(k.ortalama()) << "\n";
    } else {
        os << "  UYARI: ağırlık toplamı %" << bicimle(k.agirlikToplami(), 0)
           << ", 100 olmadan harf notu verilmez ve GANO'ya katılmaz.\n";
    }
}
}  // namespace

void Karne::yazdir(std::ostream& os, const std::vector<DonemOzeti>& donemler) const {
    int gereken = 0;
    int kazanilan = 0;
    for (const auto& d : donemler) {
        gereken += d.gereken;
        kazanilan += d.kazanilan;
        os << "\n--- " << yariyilAdi(d.yariyil) << " ---\n";
        bool dersVar = false;
        for (const auto& k : kayitlar_) {
            if (k.ders().yariyil != d.yariyil) continue;
            dersVar = true;
            dersYaz(os, k);
        }
        if (!dersVar) os << "Kayıtlı ders yok.\n";
        os << "\nDönem kredisi: " << d.notlanan << " / " << d.gereken << " notlandı\n";
        if (d.notlanan > 0) os << "Dönem ortalaması: " << bicimle(d.ortalama, 2) << "\n";
    }
    os << "\n--- Genel ---\nKazanılan kredi: " << kazanilan << " / " << gereken << "\n";
    if (tamKredi() == 0) {
        os << "GANO: hesaplanamadı (tamamlanmış ders yok)\n";
        return;
    }
    os << "GANO: " << bicimle(gano(), 2);
    if (tamKredi() < gereken) {
        os << " (geçici: gereken " << gereken << " kredinin " << tamKredi()
           << " kredisi notlandı)";
    }
    os << "\n";
}

}  // namespace okul
