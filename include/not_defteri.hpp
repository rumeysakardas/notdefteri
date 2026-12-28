#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "ders_raporu.hpp"
#include "hash_tablosu.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

namespace okul {

// Programın iş kuralları. Ekrandan ve klavyeden habersizdir; hatalı işlemde
// NotDefteriHatasi türlerinden birini fırlatır.
class NotDefteri {
public:
    NotDefteri() = default;
    // Kopyanın tablosu asıl defterin düğümlerini gösterirdi
    NotDefteri(const NotDefteri&) = delete;
    NotDefteri& operator=(const NotDefteri&) = delete;

    void ogrenciEkle(Ogrenci ogrenci);
    // Plan verilirse ağırlıkları toplamı 100 olmalı, adları tekrarlanmamalı
    std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad,
                                               int kredi,
                                               std::vector<PlanKalemi> plan = {},
                                               int yariyil = 1);
    // Üst yarıyıldan ders alınamaz; alttan ders alınabilir
    DersKaydi& derseKaydet(const std::string& no,
                           std::shared_ptr<const DersTanimi> ders);

    // Öğrencinin yarıyılındaki, henüz almadığı tüm dersler; eklenenlerin kodları
    std::vector<std::string> donemDerslerineKaydet(const std::string& no);
    // Bulunduğu yarıyılın tüm notları tamamsa öğrenciyi sonraki yarıyıla geçirir
    void yariyilIlerlet(const std::string& no);

    // O yarıyılda okutulan derslerin toplam kredisi
    int gerekenKredi(int yariyil) const;
    // 1. yarıyıldan öğrencinin yarıyılına kadar
    std::vector<DonemOzeti> donemler(const std::string& no) const;
    bool ganoKesinMi(const std::string& no) const;  // gereken her kredi notlandı mı?

    std::shared_ptr<const DersTanimi> ders(const std::string& kod) const;
    const Ogrenci& ogrenci(const std::string& no) const;
    const Karne& karne(const std::string& no) const;
    DersKaydi& kayit(const std::string& no, const std::string& kod);
    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const {
        return dersler_;
    }

    DersRaporu dersRaporu(const std::string& kod) const;
    // Gereken tüm dersleri notlanmış ve GANO'su en az 3.00 olanlardan en yüksek
    // n tanesi: (GANO, ad soyad)
    std::vector<std::pair<double, std::string>> onurListesi(int n) const;

    // Soyada, sonra ada göre Türk alfabesiyle sıralı
    std::vector<Ogrenci> alfabetikListe() const;

    void ornekVeriEkle();  // yalnız defter boşken

private:
    // Bir öğrencinin iki listedeki yeri. Gözlemcidir; sahip olan listelerdir.
    struct Konum {
        Ogrenci* ogrenci;
        Karne* karne;
    };
    const Konum& bul(const std::string& no) const;  // yoksa OgrenciBulunamadi

    Liste<Ogrenci> ogrenciler_;
    Liste<Karne> karneler_;  // her öğrenciye bir karne, numarayla eşleşir
    HashTablosu<std::string, Konum> numarayaGore_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
};

}  // namespace okul
