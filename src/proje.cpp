#include "proje.hpp"

#include <ostream>
#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik),
      rapor_(dogrula(rapor)),
      sunum_(dogrula(sunum)) {}

void Proje::yaz(std::ostream& os) const {
    ortakYaz(os, "PROJE");
    os << ' ' << rapor_ << ' ' << sunum_;
}

}  // namespace okul
