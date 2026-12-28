#pragma once
#include <compare>
#include <iosfwd>
#include <string>

namespace okul {

class Ogrenci {
public:
    Ogrenci(std::string no, std::string ad, std::string soyad, int yariyil = 1);

    const std::string& no() const { return no_; }
    const std::string& ad() const { return ad_; }
    const std::string& soyad() const { return soyad_; }
    int yariyil() const { return yariyil_; }
    void yariyilIlerlet() { ++yariyil_; }
    std::string adSoyad() const { return ad_ + " " + soyad_; }
    bool gecerliMi() const;  // numara 9 rakam, ad ve soyad boş değil, yarıyıl 1-8

    // İki öğrencinin aynı olması yalnız numaraya bağlıdır, bu yüzden = default değil
    bool operator==(const Ogrenci& o) const { return no_ == o.no_; }
    auto operator<=>(const Ogrenci& o) const { return no_ <=> o.no_; }
    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);

private:
    std::string no_;
    std::string ad_;
    std::string soyad_;
    int yariyil_;
};

}  // namespace okul
