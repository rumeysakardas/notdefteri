#pragma once
#include <iosfwd>
#include <string>

namespace okul {

// Soyut taban: her tür kendi puan() kuralını yazmak zorundadır
class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;  // 0-100 arası
    virtual std::string tur() const = 0;
    virtual std::string aciklama() const { return ""; }  // karnede ek bilgi

    virtual void yaz(std::ostream& os) const = 0;  // dosya satırı, etiketle başlar

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }  // 40 = %40

protected:
    void ortakYaz(std::ostream& os, const char* etiket) const;
    // 0-100 dışında GecersizNot fırlatır, uygunsa puanı geri verir
    static double dogrula(double puan);

private:
    std::string ad_;
    double agirlik_;
};

}  // namespace okul
