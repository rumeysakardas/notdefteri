#include "donem.hpp"

namespace okul {

bool yariyilGecerliMi(int yariyil) { return yariyil >= 1 && yariyil <= kSonYariyil; }

std::string yariyilAdi(int yariyil) {
    const int sinif = (yariyil + 1) / 2;  // 1 ve 2 -> 1. sınıf, 3 ve 4 -> 2. sınıf
    return std::to_string(sinif) + ". sınıf " + (yariyil % 2 == 1 ? "Güz" : "Bahar") +
           " (" + std::to_string(yariyil) + ". yarıyıl)";
}

}  // namespace okul
