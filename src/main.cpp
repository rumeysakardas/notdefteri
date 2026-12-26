// Yalnız menü: girdiyi okur, NotDefteri'yi çağırır, sonucu yazar.
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "hatalar.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace {

struct GirdiBitti {};  // Ctrl+Z / Ctrl+D: döngüye girmeden çıkmak için

template<typename Sayi>
Sayi sayiOku(const std::string& soru) {
    std::cout << soru;
    Sayi deger{};
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) throw GirdiBitti{};
        std::cin.clear();              // hata bayrağını sil
        std::cin.ignore(10000, '\n');  // satırın kalanını at
        std::cout << "Lütfen bir sayı girin: ";
    }
    std::cin.ignore(10000, '\n');
    return deger;
}

std::string metinOku(const std::string& soru) {
    std::cout << soru;
    std::string satir;
    if (!std::getline(std::cin, satir)) throw GirdiBitti{};
    return satir;
}

void ogrenciEkle(okul::NotDefteri& defter) {
    auto no = metinOku("Öğrenci no (9 rakam): ");
    auto ad = metinOku("Ad: ");
    auto soyad = metinOku("Soyad: ");
    defter.ogrenciEkle(okul::Ogrenci(no, std::move(ad), std::move(soyad)));
    std::cout << "Eklendi: " << defter.ogrenci(no) << "\n";
}

void dersTanimla(okul::NotDefteri& defter) {
    auto kod = metinOku("Ders kodu: ");
    auto ad = metinOku("Ders adı: ");
    const int kredi = sayiOku<int>("Kredi: ");
    const auto ders = defter.dersEkle(std::move(kod), std::move(ad), kredi);
    std::cout << "Tanımlandı: " << ders->kod << " " << ders->ad << "\n";
}

void derseKaydet(okul::NotDefteri& defter) {
    const auto no = metinOku("Öğrenci no: ");
    const auto kod = metinOku("Ders kodu: ");
    defter.derseKaydet(no, defter.ders(kod));
    std::cout << "Kaydedildi.\n";
}

void notGir(okul::NotDefteri& defter) {
    const auto no = metinOku("Öğrenci no: ");
    const auto kod = metinOku("Ders kodu: ");
    okul::DersKaydi& kayit = defter.kayit(no, kod);

    const int tur = sayiOku<int>("Tür (1 Sınav, 2 Ödev, 3 Proje): ");
    if (tur < 1 || tur > 3) throw okul::GecersizNot("tür 1, 2 ya da 3 olmalı");
    auto ad = metinOku("Değerlendirme adı: ");
    const double agirlik = sayiOku<double>("Ağırlık (%): ");
    std::unique_ptr<okul::Degerlendirme> yeni;
    if (tur == 1) {
        const double ham = sayiOku<double>("Puan: ");
        yeni = std::make_unique<okul::Sinav>(std::move(ad), agirlik, ham);
    } else if (tur == 2) {
        const double ham = sayiOku<double>("Ham puan: ");
        const int gun = sayiOku<int>("Gecikme (gün): ");
        yeni = std::make_unique<okul::Odev>(std::move(ad), agirlik, ham, gun);
    } else {
        const double rapor = sayiOku<double>("Rapor puanı: ");
        const double sunum = sayiOku<double>("Sunum puanı: ");
        yeni = std::make_unique<okul::Proje>(std::move(ad), agirlik, rapor, sunum);
    }
    kayit += std::move(yeni);
    std::cout << "Not eklendi. Ağırlık toplamı: %" << kayit.agirlikToplami() << "\n";
    if (!kayit.tamMi()) std::cout << "UYARI: ağırlık toplamı henüz 100 değil.\n";
}

void ogrencileriListele(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayıtlı öğrenci yok.\n";
        return;
    }
    const int sira = sayiOku<int>("Sıra (1 ekleme, 2 soyada göre): ");
    if (sira == 2) {
        for (const auto& o : defter.alfabetikListe()) std::cout << o << "\n";
    } else {
        for (const auto& o : defter.ogrenciler()) std::cout << o << "\n";
    }
}

void karneGoster(const okul::NotDefteri& defter) {
    const auto no = metinOku("Öğrenci no: ");
    // Önce bul: numara yanlışsa başlık yazılmadan hata fırlar
    const okul::Ogrenci& ogrenci = defter.ogrenci(no);
    std::cout << "--- Karne: " << ogrenci << " ---\n";
    defter.karne(no).yazdir(std::cout);
}

void onurListesi(const okul::NotDefteri& defter) {
    const auto liste = defter.onurListesi(sayiOku<int>("Kaç öğrenci: "));
    if (liste.empty()) std::cout << "Listelenecek öğrenci yok.\n";
    int sira = 1;
    for (const auto& [gano, ad] : liste) {
        std::cout << sira++ << ". " << std::fixed << std::setprecision(2) << gano
                  << "  " << ad << "\n";
    }
}

void menuyuYaz() {
    std::cout << "\n====== NotDefteri ======\n"
                 "1) Öğrenci ekle      2) Ders tanımla      3) Derse kaydet\n"
                 "4) Not gir           5) Karne göster      6) Ders raporu\n"
                 "7) Örnek veri yükle  8) Onur listesi      9) Öğrencileri listele\n"
                 "0) Çıkış\n";
}

// Çıkış seçilince false döner
bool islet(okul::NotDefteri& defter, int secim) {
    switch (secim) {
        case 0: return false;
        case 1: ogrenciEkle(defter); break;
        case 2: dersTanimla(defter); break;
        case 3: derseKaydet(defter); break;
        case 4: notGir(defter); break;
        case 5: karneGoster(defter); break;
        case 6: defter.dersRaporu(metinOku("Ders kodu: ")).yazdir(std::cout); break;
        case 7:
            defter.ornekVeriEkle();
            std::cout << "Örnek veri yüklendi.\n";
            break;
        case 8: onurListesi(defter); break;
        case 9: ogrencileriListele(defter); break;
        default: std::cout << "Menüde böyle bir seçenek yok.\n";
    }
    return true;
}

}  // namespace

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");  // konsolda Türkçe karakterler
#endif
    okul::NotDefteri defter;
    bool devam = true;
    while (devam) {
        menuyuYaz();
        try {
            devam = islet(defter, sayiOku<int>("Seçiminiz: "));
        } catch (const okul::NotDefteriHatasi& hata) {
            std::cout << "HATA: " << hata.what() << "\n";
        } catch (const GirdiBitti&) {
            devam = false;
        }
        // Raporların ondalık ayarı sonraki çıktılara taşmasın
        std::cout << std::defaultfloat << std::setprecision(6);
    }
    std::cout << "\nGüle güle.\n";
}
