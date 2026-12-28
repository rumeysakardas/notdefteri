#include "ders_kaydi.hpp"

#include <cmath>
#include <utility>

#include "algoritma.hpp"
#include "hatalar.hpp"

namespace okul {

namespace {
constexpr double kPay = 0.001;  // 33.3 + 33.3 + 33.4 gibi toplamlar için
}

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {
    if (!ders_) throw GecersizKayit("ders tanımı yok");
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
    // Denetimler eklemeden önce: hata olursa kayıt hiç değişmemiş olur
    if (!d) throw GecersizNot("değerlendirme boş");
    if (agirlikToplami() + d->agirlik() > 100 + kPay) {
        throw AgirlikHatasi("ağırlık toplamı 100'ü aşıyor");
    }
    bilesenler_.push_back(std::move(d));  // sahiplik kaba geçer
    return *this;
}

void DersKaydi::sil(std::size_t sira) {
    if (sira >= bilesenler_.size()) throw GecersizNot("böyle bir not yok");
    // unique_ptr kaptan çıkınca nesne de silinir
    bilesenler_.erase(bilesenler_.begin() + static_cast<std::ptrdiff_t>(sira));
}

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;  // sanal çağrı
    }
    return toplam;
}

double DersKaydi::agirlikToplami() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) toplam += d->agirlik();
    return toplam;
}

double DersKaydi::gerekenPuan(double hedef) const {
    if (tamMi()) throw AgirlikHatasi("ders tamamlanmış, kalan ağırlık yok");
    // hedef = şu ana kadarki katkı + gereken * kalan / 100
    return (hedef - ortalama()) * 100 / (100 - agirlikToplami());
}

std::vector<PlanKalemi> DersKaydi::eksikler() const {
    return filtrele(ders_->plan, [this](const PlanKalemi& kalem) {
        for (const auto& d : bilesenler_) {
            if (d->ad() == kalem.ad) return false;
        }
        return true;
    });
}

bool DersKaydi::tamMi() const {
    return std::abs(agirlikToplami() - 100) < kPay;
}

}  // namespace okul
