#pragma once
#include "degerlendirme.hpp"

namespace okul {

class Sinav : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double ham);
    double puan() const override { return ham_; }
    std::string tur() const override { return "Sınav"; }

private:
    double ham_;
};

}  // namespace okul
