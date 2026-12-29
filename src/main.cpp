// Yalnız menü: girdiyi okur, NotDefteri'yi çağırır, sonucu yazar.
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "donem.hpp"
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

// Terminal renk kodları (ANSI)
const std::string kMavi = "\x1b[96m";
const std::string kKirmizi = "\x1b[91m";
const std::string kNormal = "\x1b[0m";

void hataYaz(const std::string& mesaj) {
    std::cout << kKirmizi << "HATA: " << mesaj << kNormal << "\n";
}

void ekraniTemizle() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\x1b[2J\x1b[H";
#endif
}

// Her işlem temiz bir ekranda, kendi başlığıyla açılır
void baslikYaz(const std::string& baslik) {
    ekraniTemizle();
    std::cout << "\n" << kMavi << "====== " << baslik << " ======" << kNormal << "\n\n";
}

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

// Uygun bir değer girilene kadar sorar; hatalı giriş menüye döndürmez
double araliktaOku(const std::string& soru, double enAz, double enCok) {
    double deger = sayiOku<double>(soru);
    while (!(deger >= enAz && deger <= enCok)) {
        std::cout << enAz << " ile " << enCok << " arasında olmalı.\n";
        deger = sayiOku<double>(soru);
    }
    return deger;
}

int tamOku(const std::string& soru, int enAz, int enCok) {
    int sayi = sayiOku<int>(soru);
    while (sayi < enAz || sayi > enCok) {
        std::cout << enAz << " ile " << enCok << " arasında olmalı.\n";
        sayi = sayiOku<int>(soru);
    }
    return sayi;
}

// Her değişiklikten sonra çağrılır: pencere kapatılsa da veri kalır
void otomatikKaydet(const okul::NotDefteri& defter) {
    try {
        okul::kaydet(defter, kDosya);
    } catch (const okul::DosyaHatasi& hata) {
        std::cout << "UYARI: " << hata.what() << "\n";
    }
}

void dersOlmali(const okul::NotDefteri& defter) {
    if (defter.dersler().empty()) {
        throw Vazgecildi{"Henüz ders yok. Önce 2 ile ders tanımlayın."};
    }
}

// Öğrencileri listeler; sıra numarası da öğrenci numarası da kabul edilir
std::string ogrenciSec(const okul::NotDefteri& defter,
                       const std::string& cikisMesaji = "Vazgeçildi.") {
    if (defter.ogrenciler().bosMu()) {
        throw Vazgecildi{"Henüz öğrenci yok. Önce 1 ile öğrenci ekleyin ya da 7 ile "
                         "örnek veri yükleyin."};
    }
    int sira = 1;
    for (const auto& o : defter.ogrenciler()) {
        std::cout << "  " << sira++ << ". " << o << "\n";
    }
    const auto cevap = metinOku("Öğrenci (sıra ya da no, 0 menü): ");
    if (cevap == "0") throw Vazgecildi{cikisMesaji};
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
                  << ", " << dersler[i]->yariyil << ". yarıyıl, " << dersler[i]->kredi
                  << " kredi\n";
    }
    const auto cevap = metinOku("Ders (sıra ya da kod, 0 menü): ");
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

// Numara boş bırakılana kadar peş peşe öğrenci ekler
void ogrenciEkle(okul::NotDefteri& defter) {
    while (true) {
        auto no = metinOku("\nÖğrenci no (9 rakam, bitirmek için boş Enter): ");
        if (no.empty()) return;
        auto ad = metinOku("Ad: ");
        auto soyad = metinOku("Soyad: ");
        const int yariyil = tamOku("Yarıyıl (1-8): ", 1, okul::kSonYariyil);
        try {
            defter.ogrenciEkle(
                okul::Ogrenci(no, std::move(ad), std::move(soyad), yariyil));
            std::cout << "Eklendi: " << defter.ogrenci(no) << ", "
                      << okul::yariyilAdi(yariyil) << "\n";
            otomatikKaydet(defter);
        } catch (const okul::NotDefteriHatasi& hata) {
            hataYaz(hata.what());
        }
    }
}

bool adVarMi(const std::vector<okul::PlanKalemi>& plan, const std::string& ad) {
    for (const auto& k : plan) {
        if (k.ad == ad) return true;
    }
    return false;
}

// Bir türden kaç tane olduğunu, sonra her birinin adını ve ağırlığını sorar
void planaEkle(std::vector<okul::PlanKalemi>& plan, const std::string& etiket,
               const std::string& tur) {
    const int adet = tamOku(tur + " sayısı: ", 0, 10);
    for (int i = 1; i <= adet; ++i) {
        const std::string varsayilan = adet == 1 ? tur : std::to_string(i) + ". " + tur;
        auto ad = metinOku("  " + varsayilan + " adı (Enter: " + varsayilan + "): ");
        if (ad.empty()) ad = varsayilan;
        while (adVarMi(plan, ad) || ad.empty()) {
            ad = metinOku("  Bu ad boş ya da kullanılmış, başka bir ad: ");
        }
        const double agirlik = araliktaOku("  " + ad + " ağırlığı (%): ", 1, 100);
        plan.push_back({etiket, std::move(ad), agirlik});
    }
}

void dersTanimla(okul::NotDefteri& defter) {
    const auto kod = metinOku("Ders kodu (ör. BILB2001): ");
    for (const auto& d : defter.dersler()) {  // planı boşuna sormamak için
        if (d->kod == kod) throw Vazgecildi{"Bu ders zaten tanımlı: " + kod};
    }
    const auto ad = metinOku("Ders adı: ");
    const int kredi = tamOku("Kredi: ", 1, 30);
    const int yariyil =
        tamOku("Okutulduğu yarıyıl (1-8): ", 1, okul::kSonYariyil);
    while (true) {
        std::cout << "\nDeğerlendirme planı (ağırlıkların toplamı 100 olmalı)\n";
        std::vector<okul::PlanKalemi> plan;
        planaEkle(plan, "SINAV", "Sınav");
        planaEkle(plan, "ODEV", "Ödev");
        planaEkle(plan, "PROJE", "Proje");
        if (plan.empty()) throw Vazgecildi{"Plan boş, ders tanımlanmadı."};
        try {
            const auto ders = defter.dersEkle(kod, ad, kredi, std::move(plan), yariyil);
            std::cout << "Tanımlandı: " << ders->kod << " " << ders->ad << "\n"
                      << okul::yariyilAdi(yariyil) << " için gereken kredi: "
                      << defter.gerekenKredi(yariyil) << "\n";
            return;
        } catch (const okul::AgirlikHatasi& hata) {
            hataYaz(std::string(hata.what()) + ". Planı yeniden girin.");
        }
    }
}

// Hangi derslerin yeni eklendiğini, hangilerinin zaten kayıtlı olduğunu yazar
void donemeKaydet(okul::NotDefteri& defter, const std::string& no) {
    std::string zatenKayitli;
    for (const auto& d : defter.dersler()) {
        if (d->yariyil != defter.ogrenci(no).yariyil()) continue;
        if (defter.karne(no).bul(d->kod) == nullptr) continue;
        zatenKayitli += (zatenKayitli.empty() ? "" : ", ") + d->kod;
    }
    const auto eklenen = defter.donemDerslerineKaydet(no);
    std::cout << "\n";
    if (eklenen.empty() && zatenKayitli.empty()) {
        std::cout << "Bu dönem için tanımlı ders yok. Önce 2) Ders tanımla ile ekleyin.\n";
        return;
    }
    if (eklenen.empty()) {
        std::cout << "Yeni kayıt yapılmadı, dönemin bütün derslerine zaten kayıtlı.\n";
    } else {
        std::cout << defter.ogrenci(no).adSoyad() << " şu derslere kaydedildi:\n";
        for (const auto& kod : eklenen) {
            std::cout << "  " << kod << " " << defter.ders(kod)->ad << "\n";
        }
    }
    if (!zatenKayitli.empty()) {
        std::cout << "Zaten kayıtlı olduğu dersler: " << zatenKayitli << "\n";
    }
}

void derseKaydet(okul::NotDefteri& defter) {
    dersOlmali(defter);
    const auto no = ogrenciSec(defter);
    std::cout << "\n" << defter.ogrenci(no).adSoyad() << ", "
              << okul::yariyilAdi(defter.ogrenci(no).yariyil()) << "\n\n"
              << "Nasıl kaydedilsin?\n"
                 "  1. Bu dönemin bütün derslerine\n"
                 "  2. Yalnız seçeceğim bir derse\n";
    const int secim = tamOku("Seçim (0 menü): ", 0, 2);
    if (secim == 0) throw Vazgecildi{};
    if (secim == 1) {
        donemeKaydet(defter, no);
        return;
    }
    std::cout << "\n";
    const auto ders = dersSec(defter);
    defter.derseKaydet(no, ders);
    std::cout << "\n" << defter.ogrenci(no).adSoyad() << " şu derse kaydedildi:\n  "
              << ders->kod << " " << ders->ad << "\n";
}

// Türüne göre gereken puanları sorar ve doğru sınıfı kurar
std::unique_ptr<okul::Degerlendirme> notOku(const okul::PlanKalemi& kalem) {
    const std::string bas = "  " + kalem.ad;
    if (kalem.etiket == "SINAV") {
        const double ham = araliktaOku(bas + ": ", 0, 100);
        return std::make_unique<okul::Sinav>(kalem.ad, kalem.agirlik, ham);
    }
    if (kalem.etiket == "ODEV") {
        const double ham = araliktaOku(bas + ": ", 0, 100);
        const int gun = tamOku(bas + ", kaç gün gecikti (yoksa 0): ", 0, 365);
        return std::make_unique<okul::Odev>(kalem.ad, kalem.agirlik, ham, gun);
    }
    const double rapor = araliktaOku(bas + ", rapor puanı: ", 0, 100);
    const double sunum = araliktaOku(bas + ", sunum puanı: ", 0, 100);
    return std::make_unique<okul::Proje>(kalem.ad, kalem.agirlik, rapor, sunum);
}

// Planı olmayan (eski kayıt dosyasından gelen) derslerde tür ve ağırlık da sorulur
okul::PlanKalemi kalemOku(double kalanAgirlik) {
    const int tur = tamOku("Tür (1 Sınav, 2 Ödev, 3 Proje, 0 menü): ", 0, 3);
    if (tur == 0) throw Vazgecildi{"Not girişi bitti."};
    const char* const etiketler[] = {"SINAV", "ODEV", "PROJE"};
    auto ad = metinOku("Değerlendirme adı (ör. Ara Sınav): ");
    return {etiketler[tur - 1], std::move(ad),
            araliktaOku("Ağırlık (%): ", 0.1, kalanAgirlik)};
}

// Ders bir kez seçilir; sonra her öğrencinin eksik notları peş peşe sorulur
void notGir(okul::NotDefteri& defter) {
    const auto ders = dersSec(defter);
    while (true) {
        std::cout << "\n";
        try {
            const auto no = ogrenciSec(defter, "Not girişi bitti.");
            if (defter.karne(no).bul(ders->kod) == nullptr) {
                defter.derseKaydet(no, ders);
                std::cout << "Öğrenci " << ders->kod << " dersine kaydedildi.\n";
            }
            okul::DersKaydi& kayit = defter.kayit(no, ders->kod);
            std::cout << "\n" << defter.ogrenci(no) << ", " << ders->kod << "\n";
            if (kayit.tamMi()) {
                std::cout << "Notları tamam. Değiştirmek için 10 ile silip yeniden girin.\n";
                continue;
            }
            for (const auto& kalem : kayit.eksikler()) kayit += notOku(kalem);
            while (!kayit.tamMi()) {
                kayit += notOku(kalemOku(100 - kayit.agirlikToplami()));
            }
            std::cout << "  Ortalama: " << okul::bicimle(kayit.ortalama(), 1)
                      << "\n  Harf: " << okul::harfNotu(kayit.ortalama()) << "\n";
            otomatikKaydet(defter);
        } catch (const okul::NotDefteriHatasi& hata) {
            hataYaz(hata.what());
        }
    }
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
    okul::Tablo tablo({"No", "Ad soyad", "Sınıf", "Kredi", "GANO (AGNO)"});
    const auto ekle = [&](const okul::Ogrenci& o) {
        const auto& karne = defter.karne(o.no());
        int gereken = 0;
        for (const auto& d : defter.donemler(o.no())) gereken += d.gereken;
        std::string gano = "-";
        if (karne.tamKredi() > 0) gano = okul::bicimle(karne.gano(), 2);
        tablo.satirEkle({o.no(), o.adSoyad(), std::to_string((o.yariyil() + 1) / 2),
                         std::to_string(karne.tamKredi()) + "/" + std::to_string(gereken),
                         gano});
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
    const auto& ogrenci = defter.ogrenci(no);
    std::cout << "\n--- Karne: " << ogrenci << " ---\n"
              << okul::yariyilAdi(ogrenci.yariyil()) << "\n";
    defter.karne(no).yazdir(std::cout, defter.donemler(no));
}

void onurListesi(const okul::NotDefteri& defter) {
    std::cout << "Tüm dersleri notlanmış öğrencilerden\n"
                 "  Onur       : GANO 3.00 - 3.50\n"
                 "  Yüksek onur: GANO 3.51 - 4.00\n\n";
    const auto liste = defter.onurListesi(sayiOku<int>("En çok kaç öğrenci gösterilsin: "));
    if (liste.empty()) {
        std::cout << "Bu şartları sağlayan öğrenci yok.\n";
        return;
    }
    okul::Tablo tablo({"Sıra", "Öğrenci", "GANO (AGNO)", "Derece"});
    int sira = 1;
    for (const auto& [gano, ad] : liste) {
        tablo.satirEkle({std::to_string(sira++), ad, okul::bicimle(gano, 2),
                         okul::onurUnvani(gano)});
    }
    std::cout << tablo;
}

void yariyilIlerlet(okul::NotDefteri& defter) {
    const auto no = ogrenciSec(defter);
    defter.yariyilIlerlet(no);
    std::cout << defter.ogrenci(no) << " artık "
              << okul::yariyilAdi(defter.ogrenci(no).yariyil()) << " öğrencisi.\n";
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
    const auto grup = [](const std::string& ad) {
        std::cout << "\n  " << kMavi << ad << kNormal << "\n";
    };
    baslikYaz("NotDefteri");
    std::cout << "  " << defter.ogrenciler().boyut() << " öğrenci, "
              << defter.dersler().size() << " ders\n";
    grup("Kayıt");
    std::cout << "     1) Öğrenci ekle\n"
                 "     2) Ders tanımla\n"
                 "     3) Derse kaydet\n"
                 "    13) Dönem ilerlet\n";
    grup("Notlar");
    std::cout << "     4) Not gir\n"
                 "    10) Not sil\n"
                 "    12) Hedef not\n";
    grup("Raporlar");
    std::cout << "     5) Karne göster\n"
                 "     6) Ders raporu\n"
                 "     8) Onur listesi\n"
                 "     9) Sınıf listesi\n";
    grup("Defter");
    std::cout << "     7) Örnek veri yükle\n"
                 "    11) Defteri sıfırla\n"
                 "     0) Çıkış\n\n";
    if (defter.ogrenciler().bosMu() && defter.dersler().empty()) {
        std::cout << "  Defter boş. Denemek için 7, kendi verileriniz için sırayla "
                     "1, 2 ve 4.\n\n";
    }
}

// Sonuç okunabilsin diye menüye dönmeden Enter beklenir
void bekle() { metinOku("\nMenüye dönmek için Enter'a basın..."); }

// Defter kopyalanamaz ve atanamaz; sıfırlamak için yenisi kurulur
void sifirla(std::unique_ptr<okul::NotDefteri>& defter) {
    if (metinOku("Tüm kayıtlar silinecek. Onay için SIL yazın: ") != "SIL") {
        throw Vazgecildi{};
    }
    defter = std::make_unique<okul::NotDefteri>();
    std::cout << "Defter sıfırlandı.\n";
}

// Örnek veri yalnız boş deftere eklenir; doluysa önce silmek için onay alınır
void ornekVeriYukle(std::unique_ptr<okul::NotDefteri>& defter) {
    if (!defter->ogrenciler().bosMu() || !defter->dersler().empty()) {
        std::cout << "Defterde kayıt var: " << defter->ogrenciler().boyut()
                  << " öğrenci, " << defter->dersler().size() << " ders.\n"
                  << "Örnek veri yüklenirse bunların HEPSİ silinir.\n";
        if (tamOku("Silip örnek veriyi yükle (1 evet, 0 hayır): ", 0, 1) == 0) {
            throw Vazgecildi{"Vazgeçildi, kayıtlarınız duruyor."};
        }
        defter = std::make_unique<okul::NotDefteri>();
    }
    defter->ornekVeriEkle();
    std::cout << "Örnek veri yüklendi: " << defter->ogrenciler().boyut() << " öğrenci, "
              << defter->dersler().size() << " ders.\n";
}

// Çıkış seçilince false döner
bool islet(std::unique_ptr<okul::NotDefteri>& defter, int secim) {
    static const std::vector<std::string> basliklar{
        "Çıkış",        "Öğrenci ekle", "Ders tanımla",       "Derse kaydet",
        "Not gir",      "Karne",        "Ders raporu",        "Örnek veri yükle",
        "Onur listesi", "Sınıf listesi", "Not sil",           "Defteri sıfırla",
        "Hedef not",    "Dönem ilerlet"};
    if (secim > 0 && secim < static_cast<int>(basliklar.size())) {
        baslikYaz(basliklar[static_cast<std::size_t>(secim)]);
    }
    switch (secim) {
        case 0: return false;
        case 1: ogrenciEkle(*defter); break;
        case 2: dersTanimla(*defter); break;
        case 3: derseKaydet(*defter); break;
        case 4: notGir(*defter); break;
        case 5: karneGoster(*defter); break;
        case 6: defter->dersRaporu(dersSec(*defter)->kod).yazdir(std::cout); break;
        case 7:
            ornekVeriYukle(defter);
            break;
        case 8: onurListesi(*defter); break;
        case 9: sinifListesi(*defter); break;
        case 10: notSil(*defter); break;
        case 11: sifirla(defter); break;
        case 12: hedefNot(*defter); break;
        case 13: yariyilIlerlet(*defter); break;
        default: std::cout << "Menüde böyle bir seçenek yok.\n";
    }
    return true;
}

// Bozuk dosyanın üstüne yazılmaz: adı değiştirilip boş defterle başlanır
std::unique_ptr<okul::NotDefteri> defteriAc() {
    try {
        return okul::yukle(kDosya);
    } catch (const okul::DosyaHatasi& hata) {
        hataYaz(hata.what());
        std::filesystem::rename(kDosya, "notdefteri-bozuk.txt");
        std::cout << "Dosya notdefteri-bozuk.txt adıyla saklandı.\n";
        bekle();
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
    } catch (const GirdiBitti&) {
        return 0;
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
            hataYaz(hata.what());
        } catch (const Vazgecildi& v) {
            std::cout << v.neden << "\n";
        } catch (const GirdiBitti&) {
            devam = false;
        }
        otomatikKaydet(*defter);
        try {
            if (devam) bekle();
        } catch (const GirdiBitti&) {
            devam = false;
        }
    }
    std::cout << "\nGüle güle.\n";
}
