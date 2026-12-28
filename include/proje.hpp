#pragma once
#include "degerlendirme.hpp"

namespace okul {

// Rapor %40, sunum %60
class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double rapor, double sunum);
    double puan() const override { return rapor_ * 0.4 + sunum_ * 0.6; }
    std::string tur() const override { return "Proje"; }
    void yaz(std::ostream& os) const override;

private:
    double rapor_;
    double sunum_;
};

}  // namespace okul
