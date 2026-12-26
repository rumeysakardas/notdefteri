#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

// En büyük eleman kökte duran ikili öbek (max-heap). T için operator< gerekir.
template<typename T>
class Obek {
public:
    void ekle(T deger) {
        veri_.push_back(std::move(deger));
        yukariSiz(veri_.size() - 1);
    }

    // Öbek boşken çağrılmamalıdır
    T cikar() {
        std::swap(veri_.front(), veri_.back());
        T enBuyuk = std::move(veri_.back());
        veri_.pop_back();
        asagiSiz(0);
        return enBuyuk;
    }

    bool bosMu() const { return veri_.empty(); }
    std::size_t boyut() const { return veri_.size(); }

private:
    void yukariSiz(std::size_t i) {
        while (i > 0) {
            const std::size_t ebeveyn = (i - 1) / 2;
            if (!(veri_[ebeveyn] < veri_[i])) break;
            std::swap(veri_[ebeveyn], veri_[i]);
            i = ebeveyn;
        }
    }

    void asagiSiz(std::size_t i) {
        while (true) {
            std::size_t enBuyuk = i;
            for (std::size_t cocuk : {2 * i + 1, 2 * i + 2}) {
                if (cocuk < veri_.size() && veri_[enBuyuk] < veri_[cocuk]) {
                    enBuyuk = cocuk;
                }
            }
            if (enBuyuk == i) return;
            std::swap(veri_[i], veri_[enBuyuk]);
            i = enBuyuk;
        }
    }

    std::vector<T> veri_;
};

}  // namespace okul
