#pragma once
#include "degerlendirme.hpp"

namespace okul {

// Geç teslimde gün başına 10 puan kırılır, puan sıfırın altına inmez
class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);
    double puan() const override;
    std::string tur() const override { return "Ödev"; }
    std::string aciklama() const override;
    void yaz(std::ostream& os) const override;

private:
    double ham_;
    int gecikmeGun_;
};

}  // namespace okul
