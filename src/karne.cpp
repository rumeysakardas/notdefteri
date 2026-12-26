#include "karne.hpp"

#include <iomanip>
#include <ostream>
#include <utility>

#include "harf_notu.hpp"
#include "hatalar.hpp"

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
    os << std::fixed;
    if (kayitlar_.bosMu()) os << "Kayıtlı ders yok.\n";
    for (const auto& k : kayitlar_) {
        os << k.ders().kod << " " << k.ders().ad << " (" << k.ders().kredi
           << " kredi)\n";
        for (const auto& d : k.bilesenler()) {
            os << "  " << d->tur() << " " << d->ad() << "  %"
               << std::setprecision(0) << d->agirlik() << "  "
               << std::setprecision(1) << d->puan();
            const std::string ek = d->aciklama();
            if (!ek.empty()) os << " " << ek;
            os << "\n";
        }
        if (k.tamMi()) {
            os << "  Ortalama: " << k.ortalama()
               << "  Harf: " << harfNotu(k.ortalama()) << "\n";
        } else {
            os << "  UYARI: ağırlık toplamı %" << std::setprecision(0)
               << k.agirlikToplami() << std::setprecision(1)
               << ", 100 olmadan harf notu verilmez ve GANO'ya katılmaz.\n";
        }
    }
    if (tamKredi() == 0) {
        os << "GANO: hesaplanamadı (tamamlanmış ders yok)\n";
    } else {
        os << "GANO: " << std::setprecision(2) << gano() << "\n";
    }
}

}  // namespace okul
