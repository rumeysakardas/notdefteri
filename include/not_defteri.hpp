#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ders_raporu.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

// Programın iş kuralları. Ekrandan ve klavyeden habersizdir; hatalı işlemde
// NotDefteriHatasi türlerinden birini fırlatır.
class NotDefteri {
public:
    void ogrenciEkle(Ogrenci ogrenci);
    std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad,
                                               int kredi);
    DersKaydi& derseKaydet(const std::string& no,
                           std::shared_ptr<const DersTanimi> ders);

    std::shared_ptr<const DersTanimi> ders(const std::string& kod) const;
    const Ogrenci& ogrenci(const std::string& no) const;
    const Karne& karne(const std::string& no) const;
    DersKaydi& kayit(const std::string& no, const std::string& kod);
    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }

    DersRaporu dersRaporu(const std::string& kod) const;
    // GANO'su en yüksek n öğrenci: (GANO, ad soyad)
    std::vector<std::pair<double, std::string>> onurListesi(int n) const;

    void ornekVeriEkle();  // yalnız defter boşken

private:
    Karne& karneBul(const std::string& no);

    Liste<Ogrenci> ogrenciler_;
    Liste<Karne> karneler_;  // her öğrenciye bir karne, numarayla eşleşir
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
};

}  // namespace okul
