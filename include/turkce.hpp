#pragma once
#include <string>

namespace okul {

// Türk alfabesine göre a, b'den önce mi gelir? (ç, c'den sonra; ş, s'den sonra)
// Büyük-küçük harf ayrımı yapılmaz. Metinler UTF-8'dir.
bool turkceOnce(const std::string& a, const std::string& b);

}  // namespace okul
