// Release kipinde de assert çalışsın
#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>

#include "ders_kaydi.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"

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
}

int main() {
    testOgrenci();
    testDegerlendirmeler();
    testDersKaydi();
    testHarfNotu();
    std::cout << "Tüm testler geçti\n";
}
