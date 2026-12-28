#include "tablo.hpp"

#include <algorithm>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

namespace okul {

namespace {
void satirYaz(std::ostream& os, const std::vector<std::size_t>& genislikler,
              const std::vector<std::string>& hucreler) {
    os << "  ";
    for (std::size_t i = 0; i < genislikler.size(); ++i) {
        os << doldur(hucreler[i], genislikler[i] + 2);  // sütun arası 2 boşluk
    }
    os << "\n";
}
}  // namespace

Tablo::Tablo(std::vector<std::string> basliklar) : basliklar_(std::move(basliklar)) {}

void Tablo::satirEkle(std::vector<std::string> hucreler) {
    hucreler.resize(basliklar_.size());  // her satır aynı sayıda hücre taşır
    satirlar_.push_back(std::move(hucreler));
}

std::ostream& operator<<(std::ostream& os, const Tablo& t) {
    std::vector<std::size_t> genislikler;
    for (std::size_t i = 0; i < t.basliklar_.size(); ++i) {
        std::size_t enGenis = genislik(t.basliklar_[i]);
        for (const auto& s : t.satirlar_) enGenis = std::max(enGenis, genislik(s[i]));
        genislikler.push_back(enGenis);
    }
    satirYaz(os, genislikler, t.basliklar_);
    for (const auto& s : t.satirlar_) satirYaz(os, genislikler, s);
    return os;
}

std::size_t genislik(const std::string& metin) {
    std::size_t adet = 0;
    for (const char c : metin) {
        // UTF-8'de bir harfin ilk baytından sonrakiler 10xxxxxx biçimindedir
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) ++adet;
    }
    return adet;
}

std::string doldur(const std::string& metin, std::size_t hedef) {
    const std::size_t simdiki = genislik(metin);
    return simdiki >= hedef ? metin : metin + std::string(hedef - simdiki, ' ');
}

std::string bicimle(double sayi, int ondalik) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(ondalik) << sayi;
    return os.str();
}

}  // namespace okul
