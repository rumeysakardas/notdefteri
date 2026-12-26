#pragma once
#include <compare>
#include <iosfwd>
#include <string>

namespace okul {

class Ogrenci {
public:
    Ogrenci(std::string no, std::string ad, std::string soyad);

    const std::string& no() const { return no_; }
    std::string adSoyad() const { return ad_ + " " + soyad_; }
    bool gecerliMi() const;  // numara 9 rakam, ad ve soyad boş değil

    // İki öğrencinin aynı olması yalnız numaraya bağlıdır, bu yüzden = default değil
    bool operator==(const Ogrenci& o) const { return no_ == o.no_; }
    auto operator<=>(const Ogrenci& o) const { return no_ <=> o.no_; }
    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);

private:
    std::string no_;
    std::string ad_;
    std::string soyad_;
};

}  // namespace okul
