#pragma once
#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct AgacDugumu {
    T deger;
    std::unique_ptr<AgacDugumu> sol;
    std::unique_ptr<AgacDugumu> sag;
};

// İkili arama ağacı: küçükler solda, büyük ve eşitler sağda. T için operator<
// gerekir. Ağaç dengelenmez; sıralı veri eklenirse derinliği n'e çıkar.
template<typename T>
class AramaAgaci {
public:
    void ekle(T deger) { ekle(kok_, std::move(deger)); }
    bool bosMu() const { return kok_ == nullptr; }

    // İç sıra gezinme: elemanları küçükten büyüğe ziyaret eder
    template<typename Ziyaret>
    void icSira(Ziyaret ziyaret) const {
        icSira(kok_.get(), ziyaret);
    }

private:
    static void ekle(std::unique_ptr<AgacDugumu<T>>& dal, T deger) {
        if (dal == nullptr) {
            dal = std::unique_ptr<AgacDugumu<T>>(
                new AgacDugumu<T>{std::move(deger), nullptr, nullptr});
        } else if (deger < dal->deger) {
            ekle(dal->sol, std::move(deger));
        } else {
            ekle(dal->sag, std::move(deger));
        }
    }

    template<typename Ziyaret>
    static void icSira(const AgacDugumu<T>* dal, Ziyaret& ziyaret) {
        if (dal == nullptr) return;
        icSira(dal->sol.get(), ziyaret);
        ziyaret(dal->deger);
        icSira(dal->sag.get(), ziyaret);
    }

    std::unique_ptr<AgacDugumu<T>> kok_;
};

}  // namespace okul
