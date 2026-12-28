#include "sinav.hpp"

#include <ostream>
#include <utility>

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double ham)
    : Degerlendirme(std::move(ad), agirlik), ham_(dogrula(ham)) {}

void Sinav::yaz(std::ostream& os) const {
    ortakYaz(os, "SINAV");
    os << ' ' << ham_;
}

}  // namespace okul
