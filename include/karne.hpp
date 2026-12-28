#pragma once
#include <iosfwd>
#include <memory>
#include <string>

#include "ders_kaydi.hpp"
#include "liste.hpp"

namespace okul {

// Bir öğrencinin ders kayıtları
class Karne {
public:
    explicit Karne(std::string ogrenciNo);

    // Aynı ders ikinci kez eklenirse GecersizKayit
    DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* bul(const std::string& kod);  // yoksa nullptr
    const DersKaydi* bul(const std::string& kod) const;

    const std::string& ogrenciNo() const { return ogrenciNo_; }
    const Liste<DersKaydi>& kayitlar() const { return kayitlar_; }
    // Yalnız ağırlığı 100'e tamamlanmış dersler hesaba katılır
    int tamKredi() const;
    double gano() const;  // tamKredi() 0 ise 0
    void yazdir(std::ostream& os) const;

private:
    std::string ogrenciNo_;
    Liste<DersKaydi> kayitlar_;
};

}  // namespace okul
