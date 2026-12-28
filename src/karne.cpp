#include "karne.hpp"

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

void Karne::yazdir(std::ostream& os) const {
    if (kayitlar_.bosMu()) os << "Kayıtlı ders yok.\n";
    for (const auto& k : kayitlar_) {
        os << "\n" << k.ders().kod << " " << k.ders().ad << " (" << k.ders().kredi
           << " kredi)\n";
        Tablo tablo({"Tür", "Değerlendirme", "Ağırlık", "Puan", "Katkı", "Açıklama"});
        for (const auto& d : k.bilesenler()) {
            tablo.satirEkle({d->tur(), d->ad(), "%" + bicimle(d->agirlik(), 0),
                             bicimle(d->puan(), 1),
                             bicimle(d->puan() * d->agirlik() / 100, 1),
                             d->aciklama()});
        }
        os << tablo;
        if (k.tamMi()) {
            os << "  Ortalama: " << bicimle(k.ortalama(), 1)
               << "  Harf: " << harfNotu(k.ortalama()) << "\n";
        } else {
            os << "  UYARI: ağırlık toplamı %" << bicimle(k.agirlikToplami(), 0)
               << ", 100 olmadan harf notu verilmez ve GANO'ya katılmaz.\n";
        }
    }
    if (tamKredi() == 0) {
        os << "\nGANO: hesaplanamadı (tamamlanmış ders yok)\n";
    } else {
        os << "\nGANO: " << bicimle(gano(), 2) << "\n";
    }
}

}  // namespace okul
