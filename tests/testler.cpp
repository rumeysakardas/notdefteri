// Release kipinde de assert çalışsın
#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "algoritma.hpp"
#include "arama_agaci.hpp"
#include "ders_kaydi.hpp"
#include "donem.hpp"
#include "dosya.hpp"
#include "harf_notu.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "tablo.hpp"
#include "turkce.hpp"

using namespace okul;

bool yakin(double a, double b) { return std::abs(a - b) < 1e-9; }

// Verilen işlem tam olarak Hata türünü fırlatıyor mu?
template<typename Hata, typename Islem>
bool firlatirMi(Islem islem) {
    try {
        islem();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

void testOgrenci() {
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!Ogrenci("20261234a", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("202612345", "  ", "Yılmaz").gecerliMi());

    const Ogrenci a("202612345", "Ayşe", "Yılmaz");
    assert(a == Ogrenci("202612345", "Başka", "Ad"));  // yalnız numara
    assert(a < Ogrenci("202612346", "Ayşe", "Yılmaz"));

    std::ostringstream cikti;
    cikti << a;
    assert(cikti.str() == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirmeler() {
    assert(yakin(Sinav("Ara", 40, 78).puan(), 78));
    assert(yakin(Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(Odev("Lab", 20, 30, 5).puan(), 0));  // sıfırın altına inmez
    assert(yakin(Proje("Dönem", 40, 85, 90).puan(), 88));

    assert(firlatirMi<GecersizNot>([] { Sinav("x", 10, 101); }));
    assert(firlatirMi<GecersizNot>([] { Sinav("x", 10, std::nan("")); }));
    assert(firlatirMi<GecersizNot>([] { Proje("x", 10, 50, -1); }));
    assert(firlatirMi<GecersizNot>([] { Odev("x", 10, 50, -1); }));
    assert(firlatirMi<AgirlikHatasi>([] { Sinav("x", 0, 50); }));
}

void testDersKaydi() {
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{"BILB2001", "YG I", 5});
    DersKaydi k(ders);
    const DersKaydi ikinci(ders);
    assert(&k.ders() == &ikinci.ders());  // tanım kopyalanmaz, paylaşılır
    assert(yakin(k.ortalama(), 0) && !k.tamMi());  // sınır durumu: boş

    k += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    k += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    assert(!k.tamMi());
    assert(firlatirMi<AgirlikHatasi>(
        [&] { k += std::make_unique<Sinav>("Fazla", 50, 100); }));
    assert(k.bilesenler().size() == 2);  // hata kaydı değiştirmedi
    k += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);
    assert(k.tamMi());
    assert(yakin(k.ortalama(), 82.4));  // 31.2 + 16 + 35.2
}

void testHarfNotu() {
    assert(harfNotu(82.4) == "BB");
    assert(harfNotu(49.9) == "FF");
    assert(harfNotu(50) == "FD" && harfNotu(100) == "AA" && harfNotu(0) == "FF");
    assert(harfNotu(89.99999999) == "AA");
    assert(harfNotu(89.99) == "BA");
    assert(yakin(katsayi(82.4), 3.0));
    assert(onurUnvani(2.99).empty() && onurUnvani(3.0) == "Onur");
    assert(onurUnvani(3.50) == "Onur" && onurUnvani(3.51) == "Yüksek onur");
}

int topla(const Liste<int>& liste) {  // const yineleyici
    int toplam = 0;
    for (const auto& x : liste) toplam += x;
    return toplam;
}

void testListe() {
    Liste<int> liste;
    assert(liste.bosMu() && liste.boyut() == 0 && topla(liste) == 0);
    int& ilk = liste.ekleSona(1);
    assert(liste.boyut() == 1 && topla(liste) == 1);  // tek eleman
    liste.ekleSona(2);
    liste.ekleSona(3);
    ilk = 10;  // eklemelerden sonra referans hâlâ geçerli
    std::string sira;
    for (const auto& x : liste) sira += std::to_string(x) + " ";
    assert(sira == "10 2 3 ");
    for (auto& x : liste) x *= 2;
    assert(topla(liste) == 30);

    Liste<int> yeni = std::move(liste);
    assert(liste.bosMu() && liste.boyut() == 0 && yeni.boyut() == 3);
    liste.ekleSona(7);  // taşınmış liste yeniden kullanılabilir
    assert(topla(liste) == 7 && topla(yeni) == 30);
    yeni = std::move(liste);
    assert(topla(yeni) == 7);

    Liste<int> uzun;  // yıkıcı çağrı yığınını taşırmamalı
    for (int i = 0; i < 500000; ++i) uzun.ekleSona(i);
    assert(uzun.boyut() == 500000);
}

void testObekVeAlgoritmalar() {
    Obek<int> obek;
    for (int x : {5, 1, 9, 3, 9, 7}) obek.ekle(x);
    std::vector<int> cikan;
    while (!obek.bosMu()) cikan.push_back(obek.cikar());
    assert((cikan == std::vector<int>{9, 9, 7, 5, 3, 1}));

    std::vector<int> v{4, 1, 3};
    sirala(v, [](int a, int b) { return a < b; });
    assert((v == std::vector<int>{1, 3, 4}));
    assert((filtrele(v, [](int x) { return x > 2; }) == std::vector<int>{3, 4}));
    std::vector<int> bos;
    sirala(bos, [](int a, int b) { return a < b; });
    assert(bos.empty());
}

void testHashTablosu() {
    HashTablosu<std::string, int> tablo;
    assert(tablo.boyut() == 0 && tablo.bul("yok") == nullptr);
    for (int i = 0; i < 100; ++i) tablo.ekle(std::to_string(i), i);
    assert(tablo.boyut() == 100 && tablo.kovaSayisi() == 128);  // 8'den büyüdü
    for (int i = 0; i < 100; ++i) assert(*tablo.bul(std::to_string(i)) == i);
    tablo.ekle("5", 50);  // aynı anahtar: değer değişir, boyut değişmez
    assert(*tablo.bul("5") == 50 && tablo.boyut() == 100);
}

void testAramaAgaci() {
    AramaAgaci<int> agac;
    std::vector<int> gezilen;
    auto topla = [&gezilen](int x) { gezilen.push_back(x); };
    agac.icSira(topla);
    assert(agac.bosMu() && gezilen.empty());
    for (int x : {50, 30, 70, 30, 60}) agac.ekle(x);
    agac.icSira(topla);
    assert((gezilen == std::vector<int>{30, 30, 50, 60, 70}));
}

void testTurkceSira() {
    assert(turkceOnce("Cem", "Çağ") && turkceOnce("Çağ", "Demir"));
    assert(turkceOnce("Işık", "İnce") && turkceOnce("Şahin", "Tan"));
    assert(turkceOnce("Kaya", "Kayak") && !turkceOnce("Kaya", "kaya"));
    assert(!turkceOnce("", "") && turkceOnce("", "A"));
}

void testNotDefteri() {
    NotDefteri defter;
    assert(defter.ogrenciler().bosMu() && defter.onurListesi(3).empty());
    assert(firlatirMi<OgrenciBulunamadi>([&] { defter.karne("202612345"); }));
    assert(firlatirMi<DersBulunamadi>([&] { defter.dersRaporu("YOK"); }));

    defter.ogrenciEkle(Ogrenci("202600001", "Ali", "Ak"));
    assert(firlatirMi<GecersizKayit>(
        [&] { defter.ogrenciEkle(Ogrenci("202600001", "Veli", "Kara")); }));
    assert(firlatirMi<GecersizKayit>(
        [&] { defter.ogrenciEkle(Ogrenci("12", "", "Kara")); }));
    assert(defter.ogrenciler().boyut() == 1);

    const auto ders = defter.dersEkle("X1", "Deneme", 3);
    assert(firlatirMi<GecersizKayit>([&] { defter.dersEkle("X1", "Baska", 2); }));
    assert(firlatirMi<GecersizKayit>([&] { defter.dersEkle("X2", "Ders", 0); }));
    assert(firlatirMi<GecersizKayit>([&] { defter.kayit("202600001", "X1"); }));
    defter.derseKaydet("202600001", ders);
    assert(firlatirMi<GecersizKayit>(
        [&] { defter.derseKaydet("202600001", ders); }));

    // Not girilmemiş ders ne GANO'ya ne rapora katılır
    assert(yakin(defter.karne("202600001").gano(), 0));
    const DersRaporu bos = defter.dersRaporu("X1");
    assert(bos.ogrenciSayisi() == 0 && bos.eksikSayisi() == 1);
    assert(yakin(bos.ortalama(), 0) && yakin(bos.enYuksek(), 0));
    assert(firlatirMi<GecersizKayit>([&] { defter.ornekVeriEkle(); }));

    // Tablo büyürken de her numara doğru öğrenciyi bulur
    for (int i = 100; i < 200; ++i) {
        defter.ogrenciEkle(Ogrenci("202600" + std::to_string(i), "Ad", "Soyad"));
    }
    assert(defter.ogrenci("202600001").adSoyad() == "Ali Ak");
    assert(defter.karne("202600157").ogrenciNo() == "202600157");
}

void testOrnekVeri() {
    NotDefteri defter;
    defter.ornekVeriEkle();
    assert(yakin(defter.karne("202612345").gano(), 3.0));
    // Mehmet: YG 18 + 8 + 21.6 = 47.6 -> FF (5 kredi), MAT 76 -> CB (4 kredi): 10 / 9
    assert(yakin(defter.karne("202612346").gano(), 10.0 / 9));
    // Zeynep: YG 95.2 -> AA (5), MAT 86.8 -> BA (4): 34 puan
    // FIZ 91.8 -> AA (4), AYR 91.6 -> AA (4): (34 + 32) / 17
    assert(yakin(defter.karne("202612347").gano(), 66.0 / 17));

    // Selin: YG 74.6 -> CC (5), MAT 92.4 -> AA (4), FIZ 83.6 -> BB (4),
    // AYR 77.2 -> CB (4): (10 + 16 + 12 + 10) / 17
    assert(yakin(defter.karne("202612351").gano(), 48.0 / 17));

    const auto onur = defter.onurListesi(2);
    assert(onur.size() == 2);
    assert(onur[0].second == "Zeynep Kaya" && onur[1].second == "Elif Çelik");
    // Selin 2.82, Ece 2.75 ve Burak 1.26 sınırın altında; Ayşe 3.00 ama dersleri eksik
    assert(defter.onurListesi(10).size() == 2);

    const DersRaporu rapor = defter.dersRaporu("BILB2001");
    assert(rapor.ogrenciSayisi() == 7 && rapor.eksikSayisi() == 1);
    assert(yakin(rapor.ortalama(), 507.6 / 7));
    assert(yakin(rapor.enYuksek(), 95.2) && yakin(rapor.enDusuk(), 47.6));
    assert(rapor.basariSirasi()[2].ogrenci == "Ayşe Yılmaz");
    assert(rapor.kalanlar().size() == 2);
    assert(rapor.kalanlar()[0].ogrenci == "Mehmet Demir");
    assert(rapor.harfSayisi("AA") == 1 && rapor.harfSayisi("CB") == 0);

    std::string soyadlar;
    for (const auto& o : defter.alfabetikListe()) soyadlar += o.soyad() + " ";
    assert(soyadlar == "Arslan Aydın Çelik Demir Güneş Kaya Öztürk Şahin Yılmaz ");
    assert(NotDefteri().alfabetikListe().empty());

    std::ostringstream cikti;
    defter.karne("202612345").yazdir(cikti, defter.donemler("202612345"));
    assert(cikti.str().find("(ham 90, 1 gün gecikme)") != std::string::npos);
    assert(cikti.str().find("Ortalama     : 82.4\n  Harf         : BB") != std::string::npos);
    assert(cikti.str().find("GANO (AGNO): 3.00\n") != std::string::npos);
    std::ostringstream eksik;
    defter.karne("202612348").yazdir(eksik, defter.donemler("202612348"));
    assert(eksik.str().find("UYARI") != std::string::npos);
}

void testDosya() {
    NotDefteri defter;
    defter.ornekVeriEkle();
    // Tırnak, ters bölü ve ondalık değerler de bozulmadan dönmeli
    defter.dersEkle("X 1", "Ad \"tırnak\" \\ bölü", 2);
    defter.derseKaydet("202612348", defter.ders("X 1")) +=
        std::make_unique<Sinav>("Kısa Sınav", 33.3, 0.1);
    std::stringstream ilk;
    yaz(defter, ilk);
    const auto okunan = oku(ilk);
    std::ostringstream ikinci;
    yaz(*okunan, ikinci);
    assert(ilk.str() == ikinci.str());
    assert(yakin(okunan->karne("202612345").gano(), 3.0));
    assert(okunan->ders("X 1")->ad == "Ad \"tırnak\" \\ bölü");
    // Tür korunur: ödevin gecikme kesintisi hâlâ uygulanır
    assert(yakin(okunan->kayit("202612345", "BILB2001").bilesenler()[1]->puan(), 80));

    std::istringstream bos("");
    assert(oku(bos)->ogrenciler().bosMu());
    for (const char* metin :
         {"SINAV \"Final\" 60 80", "BASKA 1", "DERS \"X\"", "OGRENCI \"12\" \"A\" \"B\"",
          "KAYIT \"202612345\" \"X\""}) {
        std::istringstream bozuk(metin);
        assert(firlatirMi<DosyaHatasi>([&] { oku(bozuk); }));
    }
}

void testNotSil() {
    NotDefteri defter;
    defter.ornekVeriEkle();
    DersKaydi& k = defter.kayit("202612345", "BILB2001");
    assert(firlatirMi<GecersizNot>([&] { k.sil(3); }));
    k.sil(1);
    assert(k.bilesenler().size() == 2 && yakin(k.agirlikToplami(), 80) && !k.tamMi());
    assert(k.bilesenler()[1]->tur() == "Proje");
}

void testHedefNot() {
    const auto ders = std::make_shared<const DersTanimi>(DersTanimi{"X", "Deneme", 3});
    DersKaydi k(ders);
    assert(yakin(k.gerekenPuan(60), 60));  // hiç not yoksa gereken, hedefin kendisi
    k += std::make_unique<Sinav>("Ara Sınav", 40, 65);  // katkısı 26
    assert(yakin(k.gerekenPuan(80), 90));               // (80 - 26) / 0.60
    assert(k.gerekenPuan(90) > 100);                    // olanaksız
    assert(k.gerekenPuan(20) < 0);                      // garanti
    // Hesaplanan puan gerçekten alınırsa hedefe tam ulaşılır
    k += std::make_unique<Sinav>("Final", 60, k.gerekenPuan(80));
    assert(harfNotu(k.ortalama()) == "BB");
    assert(firlatirMi<AgirlikHatasi>([&] { k.gerekenPuan(80); }));  // kalan yok
}

void testTablo() {
    assert(genislik("") == 0 && genislik("Ayşe") == 4 && genislik("Öğrenci") == 7);
    assert(doldur("ş", 3) == "ş  " && doldur("uzun", 2) == "uzun");
    assert(bicimle(82.44, 1) == "82.4" && bicimle(3, 2) == "3.00");

    Tablo tablo({"Ad", "Not"});
    tablo.satirEkle({"Ayşe", "82"});
    tablo.satirEkle({"Can"});  // eksik hücre boş kalır
    std::ostringstream cikti;
    cikti << tablo;
    assert(cikti.str() ==
           "  Ad    Not  \n"
           "  Ayşe  82   \n"
           "  Can        \n");
}

void testDersPlani() {
    NotDefteri defter;
    const std::vector<PlanKalemi> plan{
        {"SINAV", "Ara Sınav", 30}, {"SINAV", "Final", 50}, {"ODEV", "Ödev", 20}};
    const auto ders = defter.dersEkle("P1", "Planlı", 3, plan);
    assert(firlatirMi<AgirlikHatasi>(
        [&] { defter.dersEkle("P2", "Eksik", 3, {{"SINAV", "Final", 90}}); }));
    assert(firlatirMi<AgirlikHatasi>([&] {
        defter.dersEkle("P2", "Eksi", 3, {{"SINAV", "A", 110}, {"SINAV", "B", -10}});
    }));
    assert(firlatirMi<GecersizKayit>([&] {
        defter.dersEkle("P2", "Tekrar", 3, {{"SINAV", "A", 50}, {"ODEV", "A", 50}});
    }));
    assert(firlatirMi<GecersizKayit>(
        [&] { defter.dersEkle("P2", "Tür", 3, {{"QUIZ", "A", 100}}); }));
    assert(defter.dersler().size() == 1);  // hatalı dersler eklenmedi

    defter.ogrenciEkle(Ogrenci("202600001", "Ali", "Ak"));
    DersKaydi& k = defter.derseKaydet("202600001", ders);
    assert(k.eksikler().size() == 3);
    k += std::make_unique<Sinav>("Final", 50, 70);
    assert(k.eksikler().size() == 2 && k.eksikler()[1].ad == "Ödev");
    k.sil(0);  // silinen not yeniden eksik sayılır
    assert(k.eksikler().size() == 3);

    // Plan dosyadan da aynen döner; plansız eski dosyalar da okunur
    std::stringstream dosya;
    yaz(defter, dosya);
    const auto okunan = oku(dosya)->ders("P1");
    assert(okunan->plan.size() == 3 && okunan->plan[1].ad == "Final");
    assert(yakin(okunan->plan[1].agirlik, 50));
    std::istringstream eski("DERS \"E1\" \"Eski\" 4");
    assert(oku(eski)->ders("E1")->plan.empty());
}

void testDonem() {
    assert(yariyilAdi(1) == "1. sınıf Güz (1. yarıyıl)");
    assert(yariyilAdi(8) == "4. sınıf Bahar (8. yarıyıl)");
    assert(!Ogrenci("202600001", "Ali", "Ak", 0).gecerliMi());
    assert(!Ogrenci("202600001", "Ali", "Ak", 9).gecerliMi());

    NotDefteri defter;
    const auto a = defter.dersEkle("A1", "Bir", 6, {}, 1);
    const auto b = defter.dersEkle("B1", "İki", 4, {}, 1);
    const auto c = defter.dersEkle("C2", "Üç", 5, {}, 2);
    assert(firlatirMi<GecersizKayit>([&] { defter.dersEkle("D", "Dört", 3, {}, 9); }));
    assert(defter.gerekenKredi(1) == 10 && defter.gerekenKredi(3) == 0);

    const std::string no = "202600001";
    defter.ogrenciEkle(Ogrenci(no, "Ali", "Ak"));
    assert(firlatirMi<GecersizKayit>([&] { defter.derseKaydet(no, c); }));  // üstten
    assert(defter.donemDerslerineKaydet(no).size() == 2);
    assert(defter.donemDerslerineKaydet(no).empty());  // ikinci kez eklenmez

    // Tek ders notlu: GANO hesaplanır ama kesin değildir
    defter.kayit(no, "A1") += std::make_unique<Sinav>("Final", 100, 92);
    assert(yakin(defter.karne(no).gano(), 4.0) && !defter.ganoKesinMi(no));
    assert(defter.onurListesi(5).empty());
    assert(firlatirMi<GecersizKayit>([&] { defter.yariyilIlerlet(no); }));

    // İkinci dersten kalır: kredi notlanır ama kazanılmaz
    defter.kayit(no, "B1") += std::make_unique<Sinav>("Final", 100, 40);
    const DonemOzeti ilk = defter.donemler(no).at(0);
    assert(ilk.gereken == 10 && ilk.notlanan == 10 && ilk.kazanilan == 6);
    assert(yakin(ilk.ortalama, 2.4));  // (4 * 6 + 0 * 4) / 10
    assert(defter.ganoKesinMi(no) && defter.onurListesi(5).empty());

    // Yeni yarıyılda gereken kredi artar, GANO yeniden kesinliğini yitirir
    defter.yariyilIlerlet(no);
    assert(defter.ogrenci(no).yariyil() == 2 && !defter.ganoKesinMi(no));
    defter.derseKaydet(no, c) += std::make_unique<Sinav>("Final", 100, 80);
    assert(yakin(defter.donemler(no).at(1).ortalama, 3.0));
    assert(yakin(defter.karne(no).gano(), 39.0 / 15));  // (24 + 0 + 15) / 15

    // Yarıyıllar dosyadan geri gelir; eski dosyada yoksa 1 sayılır
    std::stringstream dosya;
    yaz(defter, dosya);
    const auto okunan = oku(dosya);
    assert(okunan->ogrenci(no).yariyil() == 2 && okunan->ders("C2")->yariyil == 2);
    std::istringstream eski("OGRENCI \"202600002\" \"Veli\" \"Kara\"");
    assert(oku(eski)->ogrenci("202600002").yariyil() == 1);
}

int main() {
    testOgrenci();
    testDegerlendirmeler();
    testDersKaydi();
    testHarfNotu();
    testListe();
    testObekVeAlgoritmalar();
    testHashTablosu();
    testAramaAgaci();
    testTurkceSira();
    testNotDefteri();
    testOrnekVeri();
    testDosya();
    testNotSil();
    testHedefNot();
    testTablo();
    testDersPlani();
    testDonem();
    std::cout << "Tüm testler geçti\n";
}
