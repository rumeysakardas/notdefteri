#include "odev.hpp"

#include <sstream>
#include <utility>

#include "hatalar.hpp"

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      ham_(dogrula(ham)),
      gecikmeGun_(gecikmeGun) {
    if (gecikmeGun_ < 0) {
        throw GecersizNot("gecikme günü negatif olamaz");
    }
}

double Odev::puan() const {
    const double p = ham_ - 10.0 * gecikmeGun_;
    return p < 0 ? 0 : p;
}

std::string Odev::aciklama() const {
    if (gecikmeGun_ == 0) return "";
    std::ostringstream metin;
    metin << "(ham " << ham_ << ", " << gecikmeGun_ << " gün gecikme)";
    return metin.str();
}

}  // namespace okul
