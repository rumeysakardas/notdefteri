#pragma once
#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum> sonraki;
};

template<typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}
    T& operator*() const { return dugum_->deger; }
    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    Dugum<T>* dugum_;  // gözlemci, sahiplik almaz
};

template<typename T>
class ListeConstYineleyici {
public:
    explicit ListeConstYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}
    const T& operator*() const { return dugum_->deger; }
    ListeConstYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeConstYineleyici& d) const {
        return dugum_ != d.dugum_;
    }

private:
    const Dugum<T>* dugum_;
};

// Tek bağlı liste. Eleman eklemek önceki elemanların adresini değiştirmez,
// bu yüzden bir elemana alınan referans sonraki eklemelerden etkilenmez.
template<typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeConstYineleyici<T>;

    Liste() = default;
    ~Liste() { temizle(); }

    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;

    // = default yetmez: ham son_ işaretçisi kaynakta eski düğümü göstermeye
    // devam ederdi
    Liste(Liste&& d) noexcept
        : bas_(std::move(d.bas_)),
          son_(std::exchange(d.son_, nullptr)),
          boyut_(std::exchange(d.boyut_, 0)) {}
    Liste& operator=(Liste&& d) noexcept {
        if (this != &d) {
            temizle();
            bas_ = std::move(d.bas_);
            son_ = std::exchange(d.son_, nullptr);
            boyut_ = std::exchange(d.boyut_, 0);
        }
        return *this;
    }

    // O(1). Eklenen elemanın listedeki hâlini döndürür.
    T& ekleSona(T deger) {
        auto yeni = std::unique_ptr<Dugum<T>>(
            new Dugum<T>{std::move(deger), nullptr});
        Dugum<T>* ham = yeni.get();  // taşımadan ÖNCE alınmalı
        if (son_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
        return ham->deger;
    }

    bool bosMu() const { return bas_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    iterator begin() { return iterator(bas_.get()); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    // Zincir baştan tek tek çözülür; yoksa düğümler birbirini özyinelemeli
    // yok eder ve çok uzun listede çağrı yığını taşar
    void temizle() {
        while (bas_) bas_ = std::move(bas_->sonraki);
        son_ = nullptr;
        boyut_ = 0;
    }

    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;  // gözlemci
    std::size_t boyut_ = 0;
};

}  // namespace okul
