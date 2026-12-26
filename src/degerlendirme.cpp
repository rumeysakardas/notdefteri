#include "degerlendirme.hpp"

#include <utility>

#include "hatalar.hpp"

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {
    // Koşul olumlu yazılıp tersi alınır: NaN da böylece reddedilir
    if (!(agirlik_ > 0 && agirlik_ <= 100)) {
        throw AgirlikHatasi("ağırlık 0'dan büyük, en çok 100 olmalı");
    }
}

double Degerlendirme::dogrula(double puan) {
    if (!(puan >= 0 && puan <= 100)) {
        throw GecersizNot("puan 0 ile 100 arasında olmalı");
    }
    return puan;
}

}  // namespace okul
