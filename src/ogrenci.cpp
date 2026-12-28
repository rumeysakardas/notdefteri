#include "ogrenci.hpp"

#include <ostream>
#include <utility>

#include "donem.hpp"

namespace okul {

namespace {
bool bosMu(const std::string& metin) {
    return metin.find_first_not_of(" \t") == std::string::npos;
}
}  // namespace

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad, int yariyil)
    : no_(std::move(no)),
      ad_(std::move(ad)),
      soyad_(std::move(soyad)),
      yariyil_(yariyil) {}

bool Ogrenci::gecerliMi() const {
    return no_.size() == 9 &&
           no_.find_first_not_of("0123456789") == std::string::npos &&
           !bosMu(ad_) && !bosMu(soyad_) && yariyilGecerliMi(yariyil_);
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    return os << o.adSoyad() << " (" << o.no_ << ")";
}

}  // namespace okul
