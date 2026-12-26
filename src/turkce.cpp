#include "turkce.hpp"

#include <cstddef>
#include <iterator>
#include <vector>

namespace okul {

namespace {
// Alfabe sırasıyla: küçük harf, büyük harf
constexpr const char* kAlfabe[][2] = {
    {"a", "A"}, {"b", "B"}, {"c", "C"}, {"ç", "Ç"}, {"d", "D"}, {"e", "E"},
    {"f", "F"}, {"g", "G"}, {"ğ", "Ğ"}, {"h", "H"}, {"ı", "I"}, {"i", "İ"},
    {"j", "J"}, {"k", "K"}, {"l", "L"}, {"m", "M"}, {"n", "N"}, {"o", "O"},
    {"ö", "Ö"}, {"p", "P"}, {"r", "R"}, {"s", "S"}, {"ş", "Ş"}, {"t", "T"},
    {"u", "U"}, {"ü", "Ü"}, {"v", "V"}, {"y", "Y"}, {"z", "Z"}};

// Her harfi alfabedeki sırasına çevirir; boşluk gibi diğerleri harflerden önce
std::vector<int> siralar(const std::string& metin) {
    std::vector<int> sonuc;
    std::size_t i = 0;
    while (i < metin.size()) {
        int sira = -1;
        std::size_t uzunluk = 1;  // ç, ğ gibi harfler UTF-8'de 2 bayttır
        for (std::size_t h = 0; h < std::size(kAlfabe) && sira < 0; ++h) {
            for (const std::string harf : {kAlfabe[h][0], kAlfabe[h][1]}) {
                if (metin.compare(i, harf.size(), harf) == 0) {
                    sira = static_cast<int>(h);
                    uzunluk = harf.size();
                }
            }
        }
        sonuc.push_back(sira);
        i += uzunluk;
    }
    return sonuc;
}
}  // namespace

bool turkceOnce(const std::string& a, const std::string& b) {
    return siralar(a) < siralar(b);
}

}  // namespace okul
