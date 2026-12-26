#include "sinav.hpp"

#include <utility>

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double ham)
    : Degerlendirme(std::move(ad), agirlik), ham_(dogrula(ham)) {}

}  // namespace okul
