#include "hatalar.hpp"

namespace okul {

NotDefteriHatasi::NotDefteriHatasi(const std::string& mesaj)
    : std::runtime_error(mesaj) {}
GecersizNot::GecersizNot(const std::string& neden)
    : NotDefteriHatasi("Geçersiz not: " + neden) {}
AgirlikHatasi::AgirlikHatasi(const std::string& neden)
    : NotDefteriHatasi("Ağırlık hatası: " + neden) {}
OgrenciBulunamadi::OgrenciBulunamadi(const std::string& no)
    : NotDefteriHatasi("Öğrenci bulunamadı: " + no) {}
DersBulunamadi::DersBulunamadi(const std::string& kod)
    : NotDefteriHatasi("Ders bulunamadı: " + kod) {}
GecersizKayit::GecersizKayit(const std::string& neden)
    : NotDefteriHatasi("Geçersiz kayıt: " + neden) {}

DosyaHatasi::DosyaHatasi(const std::string& neden)
    : NotDefteriHatasi("Kayıt dosyası: " + neden) {}

}  // namespace okul
