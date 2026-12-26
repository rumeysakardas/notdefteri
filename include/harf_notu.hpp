#pragma once
#include <string>

namespace okul {

constexpr double kGecmeNotu = 60;  // DD ve üstü geçer

double yuvarla(double sayi);  // iki ondalığa
std::string harfNotu(double ortalama);
double katsayi(double ortalama);  // 4'lük sistem

}  // namespace okul
