#pragma once
#include <string>
#include <vector>

namespace okul {

constexpr double kGecmeNotu = 60;  // DD ve üstü geçer

struct HarfEsigi {
    double alt;  // bu harfi almak için en düşük ortalama
    std::string harf;
    double katsayi;  // 4'lük sistem
};

// AA'dan FF'ye. Kural tek yerde: eşik değişirse yalnız bu tablo değişir
const std::vector<HarfEsigi>& harfTablosu();

double yuvarla(double sayi);  // iki ondalığa
std::string harfNotu(double ortalama);
double katsayi(double ortalama);  // 4'lük sistem

}  // namespace okul
