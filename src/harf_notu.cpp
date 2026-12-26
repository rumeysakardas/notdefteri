#include "harf_notu.hpp"

#include <cmath>

namespace okul {

namespace {
struct Esik {
    double alt;
    const char* harf;
    double katsayi;
};

// Kural tek yerde: eşik değişirse yalnız bu tablo değişir
constexpr Esik kTablo[] = {{90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0},
                           {75, "CB", 2.5}, {70, "CC", 2.0}, {65, "DC", 1.5},
                           {60, "DD", 1.0}, {50, "FD", 0.5}, {0, "FF", 0.0}};

const Esik& esikBul(double ortalama) {
    // Bellekte 89.99999999 duran 90, AA alabilsin diye önce yuvarlanır
    const double x = yuvarla(ortalama);
    for (const auto& e : kTablo) {
        if (x >= e.alt) return e;
    }
    return kTablo[8];
}
}  // namespace

double yuvarla(double sayi) { return std::round(sayi * 100) / 100; }
std::string harfNotu(double ortalama) { return esikBul(ortalama).harf; }
double katsayi(double ortalama) { return esikBul(ortalama).katsayi; }

}  // namespace okul
