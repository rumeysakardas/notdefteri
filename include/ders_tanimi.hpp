#pragma once
#include <string>
#include <vector>

namespace okul {

// Derste yapılacak bir değerlendirme: "%40 ağırlıklı, Ara Sınav adlı sınav"
struct PlanKalemi {
    std::string etiket;  // SINAV, ODEV ya da PROJE
    std::string ad;
    double agirlik = 0;
};

// Bir dersin değişmeyen bilgileri; o dersi alan tüm öğrencilerce paylaşılır
struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;
    std::vector<PlanKalemi> plan{};  // boşsa notlar serbestçe girilir
    int yariyil = 1;                // müfredatta okutulduğu yarıyıl
};

}  // namespace okul
