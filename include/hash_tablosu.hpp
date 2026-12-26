#pragma once
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace okul {

// Ayrık zincirlemeli hash tablosu: anahtarın özeti kovayı seçer, aynı kovaya
// düşenler o kovanın dizisinde yan yana durur. Arama ortalama O(1).
template<typename K, typename V>
class HashTablosu {
public:
    HashTablosu() : kovalar_(8) {}

    // Anahtar varsa değeri değişir, yoksa eklenir
    void ekle(const K& anahtar, V deger) {
        for (auto& cift : kovalar_[kovaIndisi(anahtar)]) {
            if (cift.first == anahtar) {
                cift.second = std::move(deger);
                return;
            }
        }
        if (boyut_ + 1 > kovalar_.size()) buyut();  // yük faktörü 1'i aşmasın
        kovalar_[kovaIndisi(anahtar)].emplace_back(anahtar, std::move(deger));
        ++boyut_;
    }

    const V* bul(const K& anahtar) const {  // yoksa nullptr
        for (const auto& cift : kovalar_[kovaIndisi(anahtar)]) {
            if (cift.first == anahtar) return &cift.second;
        }
        return nullptr;
    }

    std::size_t boyut() const { return boyut_; }
    std::size_t kovaSayisi() const { return kovalar_.size(); }

private:
    std::size_t kovaIndisi(const K& anahtar) const {
        return std::hash<K>{}(anahtar) % kovalar_.size();
    }

    // Kova sayısı değişince her anahtarın kovası yeniden hesaplanmalıdır
    void buyut() {
        std::vector<std::vector<std::pair<K, V>>> eski(kovalar_.size() * 2);
        eski.swap(kovalar_);
        for (auto& kova : eski) {
            for (auto& cift : kova) {
                kovalar_[kovaIndisi(cift.first)].push_back(std::move(cift));
            }
        }
    }

    std::vector<std::vector<std::pair<K, V>>> kovalar_;
    std::size_t boyut_ = 0;
};

}  // namespace okul
