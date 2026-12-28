#pragma once
#include <cstddef>
#include <memory>
#include <vector>

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

namespace okul {

// Bir öğrencinin bir dersi: tanımı paylaşır, değerlendirmelere tek başına sahiptir
class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    // Ağırlık toplamı 100'ü aşarsa AgirlikHatasi; kayıt değişmeden kalır
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);
    void sil(std::size_t sira);  // 0'dan başlar; yoksa GecersizNot

    const DersTanimi& ders() const { return *ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const {
        return bilesenler_;
    }
    double ortalama() const;
    double agirlikToplami() const;
    // Ortalamanın hedefe ulaşması için kalan ağırlıktan alınması gereken puan.
    // 0'ın altı: hedef garanti. 100'ün üstü: olanaksız. Ders tamsa AgirlikHatasi.
    double gerekenPuan(double hedef) const;
    // Ders planında olup notu henüz girilmemiş değerlendirmeler
    std::vector<PlanKalemi> eksikler() const;
    bool tamMi() const;  // ağırlık toplamı 100 mü?

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

}  // namespace okul
