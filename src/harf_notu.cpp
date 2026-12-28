#include "harf_notu.hpp"

#include <cmath>

namespace okul {

const std::vector<HarfEsigi>& harfTablosu() {
    static const std::vector<HarfEsigi> tablo{
        {90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0},
        {75, "CB", 2.5}, {70, "CC", 2.0}, {65, "DC", 1.5},
        {60, "DD", 1.0}, {50, "FD", 0.5}, {0, "FF", 0.0}};
    return tablo;
}

namespace {
const HarfEsigi& esikBul(double ortalama) {
    // Bellekte 89.99999999 duran 90, AA alabilsin diye önce yuvarlanır
    const double x = yuvarla(ortalama);
    for (const auto& e : harfTablosu()) {
        if (x >= e.alt) return e;
    }
    return harfTablosu().back();
}
}  // namespace

double yuvarla(double sayi) { return std::round(sayi * 100) / 100; }
std::string harfNotu(double ortalama) { return esikBul(ortalama).harf; }
std::string onurUnvani(double ortalama) {
    const double x = yuvarla(ortalama);
    if (x > 3.50) return "Yüksek onur";
    if (x >= 3.00) return "Onur";
    return "";
}
double katsayi(double ortalama) { return esikBul(ortalama).katsayi; }

}  // namespace okul
