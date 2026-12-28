#include "odev.hpp"

#include <ostream>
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

void Odev::yaz(std::ostream& os) const {
    ortakYaz(os, "ODEV");
    os << ' ' << ham_ << ' ' << gecikmeGun_;
}

}  // namespace okul
