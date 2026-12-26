#include "proje.hpp"

#include <utility>

namespace okul {

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik),
      rapor_(dogrula(rapor)),
      sunum_(dogrula(sunum)) {}

}  // namespace okul
