// Yalnız menü: girdiyi okur, NotDefteri'yi çağırır, sonucu yazar.
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "dosya.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "tablo.hpp"

namespace {

struct GirdiBitti {};  // Ctrl+Z / Ctrl+D: döngüye girmeden çıkmak için

struct Vazgecildi {  // işlemden menüye dönmek için
    std::string neden = "Vazgeçildi.";
};

// Programın çalıştırıldığı klasörde
const std::filesystem::path kDosya = "notdefteri.txt";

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

// 1'den adet'e kadar bir sıra numarasıysa onu, değilse 0 döndürür
int sirayaCevir(const std::string& metin, std::size_t adet) {
    if (metin.empty() || metin.size() > 4) return 0;
    if (metin.find_first_not_of("0123456789") != std::string::npos) return 0;
    const int sira = std::stoi(metin);
    return sira <= static_cast<int>(adet) ? sira : 0;
}

void dersOlmali(const okul::NotDefteri& defter) {
    if (defter.dersler().empty()) {
        throw Vazgecildi{"Henüz ders yok. Önce 2 ile ders tanımlayın."};
    }
}

// Öğrencileri listeler; sıra numarası da öğrenci numarası da kabul edilir
std::string ogrenciSec(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        throw Vazgecildi{"Henüz öğrenci yok. Önce 1 ile öğrenci ekleyin ya da 7 ile "
                         "örnek veri yükleyin."};
    }
    int sira = 1;
    for (const auto& o : defter.ogrenciler()) {
        std::cout << "  " << sira++ << ". " << o << "\n";
    }
    const auto cevap = metinOku("Öğrenci (sıra ya da no, 0 vazgeç): ");
    if (cevap == "0") throw Vazgecildi{};
    sira = sirayaCevir(cevap, defter.ogrenciler().boyut());
    for (const auto& o : defter.ogrenciler()) {
        if (--sira == 0) return o.no();
    }
    return defter.ogrenci(cevap).no();  // yoksa OgrenciBulunamadi
}

std::shared_ptr<const okul::DersTanimi> dersSec(const okul::NotDefteri& defter) {
    const auto& dersler = defter.dersler();
    dersOlmali(defter);
    for (std::size_t i = 0; i < dersler.size(); ++i) {
        std::cout << "  " << i + 1 << ". " << dersler[i]->kod << " " << dersler[i]->ad
                  << "\n";
    }
    const auto cevap = metinOku("Ders (sıra ya da kod, 0 vazgeç): ");
    if (cevap == "0") throw Vazgecildi{};
    const int sira = sirayaCevir(cevap, dersler.size());
    if (sira > 0) return dersler[static_cast<std::size_t>(sira - 1)];
    return defter.ders(cevap);  // yoksa DersBulunamadi
}

void notlariYaz(const okul::DersKaydi& kayit) {
    if (kayit.bilesenler().empty()) return;
    okul::Tablo tablo({"Sıra", "Tür", "Değerlendirme", "Ağırlık", "Puan"});
    int sira = 1;
    for (const auto& d : kayit.bilesenler()) {
        tablo.satirEkle({std::to_string(sira++), d->tur(), d->ad(),
                         "%" + okul::bicimle(d->agirlik(), 0),
                         okul::bicimle(d->puan(), 1)});
    }
    std::cout << tablo;
}

void ogrenciEkle(okul::NotDefteri& defter) {
    auto no = metinOku("Öğrenci no (9 rakam): ");
    auto ad = metinOku("Ad: ");
    auto soyad = metinOku("Soyad: ");
    defter.ogrenciEkle(okul::Ogrenci(no, std::move(ad), std::move(soyad)));
    std::cout << "Eklendi: " << defter.ogrenci(no) << "\n";
}

void dersTanimla(okul::NotDefteri& defter) {
    auto kod = metinOku("Ders kodu (ör. BILB2001): ");
    auto ad = metinOku("Ders adı: ");
    const int kredi = sayiOku<int>("Kredi: ");
    const auto ders = defter.dersEkle(std::move(kod), std::move(ad), kredi);
    std::cout << "Tanımlandı: " << ders->kod << " " << ders->ad << "\n";
}

void derseKaydet(okul::NotDefteri& defter) {
    dersOlmali(defter);
    const auto no = ogrenciSec(defter);
    const auto ders = dersSec(defter);
    defter.derseKaydet(no, ders);
    std::cout << defter.ogrenci(no) << ", " << ders->kod << " dersine kaydedildi.\n";
}

void notGir(okul::NotDefteri& defter) {
    dersOlmali(defter);
    const auto no = ogrenciSec(defter);
    const auto ders = dersSec(defter);
    if (defter.karne(no).bul(ders->kod) == nullptr) {
        std::cout << "Öğrenci bu derse kayıtlı değil.\n";
        if (sayiOku<int>("Kaydedilsin mi? (1 evet, 0 hayır): ") != 1) throw Vazgecildi{};
        defter.derseKaydet(no, ders);
    }
    okul::DersKaydi& kayit = defter.kayit(no, ders->kod);
    if (kayit.tamMi()) {
        throw Vazgecildi{"Bu dersin notları tamam (%100). Değiştirmek için önce 10 ile "
                         "not silin."};
    }
    notlariYaz(kayit);
    std::cout << "Kalan ağırlık: %" << 100 - kayit.agirlikToplami() << "\n";

    const int tur = sayiOku<int>("Tür (1 Sınav, 2 Ödev, 3 Proje, 0 vazgeç): ");
    if (tur == 0) throw Vazgecildi{};
    if (tur < 1 || tur > 3) throw okul::GecersizNot("tür 1, 2 ya da 3 olmalı");
    auto ad = metinOku("Değerlendirme adı (ör. Ara Sınav): ");
    const double agirlik = sayiOku<double>("Ağırlık (%): ");
    std::unique_ptr<okul::Degerlendirme> yeni;
    if (tur == 1) {
        const double ham = sayiOku<double>("Puan (0-100): ");
        yeni = std::make_unique<okul::Sinav>(std::move(ad), agirlik, ham);
    } else if (tur == 2) {
        const double ham = sayiOku<double>("Ham puan (0-100): ");
        const int gun = sayiOku<int>("Gecikme (gün): ");
        yeni = std::make_unique<okul::Odev>(std::move(ad), agirlik, ham, gun);
    } else {
        const double rapor = sayiOku<double>("Rapor puanı (0-100): ");
        const double sunum = sayiOku<double>("Sunum puanı (0-100): ");
        yeni = std::make_unique<okul::Proje>(std::move(ad), agirlik, rapor, sunum);
    }
    kayit += std::move(yeni);
    std::cout << "Not eklendi. Ağırlık toplamı: %" << kayit.agirlikToplami() << "\n";
    if (!kayit.tamMi()) std::cout << "UYARI: ağırlık toplamı henüz 100 değil.\n";
}

void notSil(okul::NotDefteri& defter) {
    dersOlmali(defter);
    const auto no = ogrenciSec(defter);
    okul::DersKaydi& kayit = defter.kayit(no, dersSec(defter)->kod);
    if (kayit.bilesenler().empty()) throw Vazgecildi{"Bu derste silinecek not yok."};
    notlariYaz(kayit);
    const int sira = sayiOku<int>("Silinecek not (sıra, 0 vazgeç): ");
    if (sira == 0) throw Vazgecildi{};
    if (sira < 0) throw okul::GecersizNot("böyle bir not yok");
    kayit.sil(static_cast<std::size_t>(sira - 1));
    std::cout << "Not silindi.\n";
}

void sinifListesi(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayıtlı öğrenci yok.\n";
        return;
    }
    okul::Tablo tablo({"No", "Ad soyad", "Ders", "GANO"});
    const auto ekle = [&](const okul::Ogrenci& o) {
        const auto& karne = defter.karne(o.no());
        tablo.satirEkle({o.no(), o.adSoyad(), std::to_string(karne.kayitlar().boyut()),
                         karne.tamKredi() > 0 ? okul::bicimle(karne.gano(), 2) : "-"});
    };
    if (sayiOku<int>("Sıra (1 ekleme, 2 soyada göre): ") == 2) {
        for (const auto& o : defter.alfabetikListe()) ekle(o);
    } else {
        for (const auto& o : defter.ogrenciler()) ekle(o);
    }
    std::cout << tablo;
}

void karneGoster(const okul::NotDefteri& defter) {
    const auto no = ogrenciSec(defter);
    std::cout << "\n--- Karne: " << defter.ogrenci(no) << " ---\n";
    defter.karne(no).yazdir(std::cout);
}

void onurListesi(const okul::NotDefteri& defter) {
    const auto liste = defter.onurListesi(sayiOku<int>("Kaç öğrenci: "));
    if (liste.empty()) {
        std::cout << "Listelenecek öğrenci yok.\n";
        return;
    }
    okul::Tablo tablo({"Sıra", "Öğrenci", "GANO"});
    int sira = 1;
    for (const auto& [gano, ad] : liste) {
        tablo.satirEkle({std::to_string(sira++), ad, okul::bicimle(gano, 2)});
    }
    std::cout << tablo;
}

// Her harf için kalan ağırlıktan kaç puan alınması gerektiğini gösterir
void hedefNot(okul::NotDefteri& defter) {
    dersOlmali(defter);
    const auto no = ogrenciSec(defter);
    const okul::DersKaydi& kayit = defter.kayit(no, dersSec(defter)->kod);
    if (kayit.tamMi()) throw Vazgecildi{"Bu dersin notları tamam, kalan ağırlık yok."};

    std::cout << "\n" << defter.ogrenci(no) << ", " << kayit.ders().kod
              << "\nŞu ana kadar: " << okul::bicimle(kayit.ortalama(), 1)
              << " puan. Kalan ağırlık: %"
              << okul::bicimle(100 - kayit.agirlikToplami(), 0) << "\n";
    okul::Tablo tablo({"Hedef", "Alt sınır", "Kalandan gereken puan"});
    for (const auto& e : okul::harfTablosu()) {
        if (e.alt < okul::kGecmeNotu) break;  // geçer notlar yeterli
        const double gereken = kayit.gerekenPuan(e.alt);
        // Yukarı yuvarlanır: 73.33 yerine 73.3 yazılsa hedef kıl payı kaçardı
        std::string sonuc = okul::bicimle(std::ceil(gereken * 10 - 1e-6) / 10, 1);
        if (gereken > 100) sonuc = "olanaksız";
        if (gereken <= 0) sonuc = "garanti";
        tablo.satirEkle({e.harf, okul::bicimle(e.alt, 0), sonuc});
    }
    std::cout << tablo;
}

void menuyuYaz(const okul::NotDefteri& defter) {
    const std::string ozet = std::to_string(defter.ogrenciler().boyut()) + " öğrenci, " +
                             std::to_string(defter.dersler().size()) + " ders";
    std::cout
        << "\n  ╔══════════════════════════════════════════════════════════════════╗\n"
        << "  ║  " << okul::doldur("NotDefteri: Öğrenci Not Yönetim Sistemi", 64) << "║\n"
        << "  ║  " << okul::doldur(ozet, 64) << "║\n"
        << "  ╚══════════════════════════════════════════════════════════════════╝\n"
           "   KAYIT                  NOTLAR                 RAPORLAR\n"
           "    1) Öğrenci ekle        4) Not gir             5) Karne göster\n"
           "    2) Ders tanımla       10) Not sil             6) Ders raporu\n"
           "    3) Derse kaydet       12) Hedef not           8) Onur listesi\n"
           "                                                  9) Sınıf listesi\n"
           "   DEFTER\n"
           "    7) Örnek veri yükle   11) Defteri sıfırla     0) Çıkış\n\n";
    if (defter.ogrenciler().bosMu() && defter.dersler().empty()) {
        std::cout << "  Defter boş. Denemek için 7, kendi verileriniz için sırayla "
                     "1, 2 ve 4.\n";
    }
}

// Sonuç okunabilsin diye Enter beklenir, sonra ekran temizlenir
void bekleVeTemizle() {
    metinOku("\nMenüye dönmek için Enter'a basın...");
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\x1b[2J\x1b[H";
#endif
}

// Defter kopyalanamaz ve atanamaz; sıfırlamak için yenisi kurulur
void sifirla(std::unique_ptr<okul::NotDefteri>& defter) {
    if (metinOku("Tüm kayıtlar silinecek. Onay için SIL yazın: ") != "SIL") {
        throw Vazgecildi{};
    }
    defter = std::make_unique<okul::NotDefteri>();
    std::cout << "Defter sıfırlandı.\n";
}

// Çıkış seçilince false döner
bool islet(std::unique_ptr<okul::NotDefteri>& defter, int secim) {
    switch (secim) {
        case 0: return false;
        case 1: ogrenciEkle(*defter); break;
        case 2: dersTanimla(*defter); break;
        case 3: derseKaydet(*defter); break;
        case 4: notGir(*defter); break;
        case 5: karneGoster(*defter); break;
        case 6: defter->dersRaporu(dersSec(*defter)->kod).yazdir(std::cout); break;
        case 7:
            defter->ornekVeriEkle();
            std::cout << "Örnek veri yüklendi.\n";
            break;
        case 8: onurListesi(*defter); break;
        case 9: sinifListesi(*defter); break;
        case 10: notSil(*defter); break;
        case 11: sifirla(defter); break;
        case 12: hedefNot(*defter); break;
        default: std::cout << "Menüde böyle bir seçenek yok.\n";
    }
    return true;
}

// Bozuk dosyanın üstüne yazılmaz: adı değiştirilip boş defterle başlanır
std::unique_ptr<okul::NotDefteri> defteriAc() {
    try {
        return okul::yukle(kDosya);
    } catch (const okul::DosyaHatasi& hata) {
        std::cout << "HATA: " << hata.what() << "\n";
        std::filesystem::rename(kDosya, "notdefteri-bozuk.txt");
        std::cout << "Dosya notdefteri-bozuk.txt adıyla saklandı.\n";
        return std::make_unique<okul::NotDefteri>();
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul");  // konsolda Türkçe karakterler
#endif
    std::unique_ptr<okul::NotDefteri> defter;
    try {
        defter = defteriAc();
    } catch (const std::filesystem::filesystem_error&) {
        std::cout << "Kayıt dosyası açılamıyor, program kapatılıyor.\n";
        return 1;
    }
    bool devam = true;
    while (devam) {
        menuyuYaz(*defter);
        try {
            devam = islet(defter, sayiOku<int>("Seçiminiz: "));
        } catch (const okul::NotDefteriHatasi& hata) {
            std::cout << "HATA: " << hata.what() << "\n";
        } catch (const Vazgecildi& v) {
            std::cout << v.neden << "\n";
        } catch (const GirdiBitti&) {
            devam = false;
        }
        // Her işlemden sonra kaydet: pencere kapatılsa da veri kalır
        try {
            okul::kaydet(*defter, kDosya);
        } catch (const okul::DosyaHatasi& hata) {
            std::cout << "UYARI: " << hata.what() << "\n";
        }
        try {
            if (devam) bekleVeTemizle();
        } catch (const GirdiBitti&) {
            devam = false;
        }
    }
    std::cout << "\nGüle güle.\n";
}
