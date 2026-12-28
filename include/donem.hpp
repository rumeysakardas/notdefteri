#pragma once
#include <string>

namespace okul {

constexpr int kSonYariyil = 8;  // 4 yıllık bölüm

bool yariyilGecerliMi(int yariyil);
std::string yariyilAdi(int yariyil);  // 3 -> "2. sınıf Güz (3. yarıyıl)"

// Bir öğrencinin bir yarıyıldaki durumu
struct DonemOzeti {
    int yariyil = 1;
    int gereken = 0;     // müfredatta o yarıyılda bulunan derslerin kredisi
    int notlanan = 0;    // notları tamamlanmış derslerin kredisi
    int kazanilan = 0;   // geçilen derslerin kredisi
    double ortalama = 0; // yalnız o yarıyılın dersleriyle, 4'lük sistem
};

}  // namespace okul
