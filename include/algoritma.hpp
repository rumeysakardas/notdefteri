#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

// Koşulu sağlayan elemanların kopyasını döndürür
template<typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& kap, Kosul kosul) {
    std::vector<T> sonuc;
    for (const auto& x : kap) {
        if (kosul(x)) sonuc.push_back(x);
    }
    return sonuc;
}

// Seçmeli sıralama, O(n^2). once(a, b): a, b'den önce mi gelmeli?
template<typename T, typename Olcut>
void sirala(std::vector<T>& kap, Olcut once) {
    for (std::size_t i = 0; i + 1 < kap.size(); ++i) {
        std::size_t secilen = i;
        for (std::size_t j = i + 1; j < kap.size(); ++j) {
            if (once(kap[j], kap[secilen])) secilen = j;
        }
        if (secilen != i) std::swap(kap[i], kap[secilen]);
    }
}

}  // namespace okul
