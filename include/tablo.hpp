#pragma once
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

namespace okul {

// Konsola hizalı sütunlar yazar. Sütunlar en uzun hücreye göre genişler.
class Tablo {
public:
    explicit Tablo(std::vector<std::string> basliklar);

    // Eksik hücreler boş kalır, fazlası atılır
    void satirEkle(std::vector<std::string> hucreler);
    friend std::ostream& operator<<(std::ostream& os, const Tablo& t);

private:
    std::vector<std::string> basliklar_;
    std::vector<std::vector<std::string>> satirlar_;
};

// Ekranda kaplanan sütun sayısı: "Ayşe" 5 bayttır ama 4 sütun kaplar
std::size_t genislik(const std::string& metin);
std::string doldur(const std::string& metin, std::size_t hedef);  // sağa boşluk ekler
std::string bicimle(double sayi, int ondalik);

}  // namespace okul
