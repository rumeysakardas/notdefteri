#include "not_defteri.hpp"

#include <cmath>
#include <cstddef>

#include "arama_agaci.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "turkce.hpp"

namespace okul {

namespace {
// Ogrenci'nin kendi sıralaması numarayadır. Ağaca bu sarmalayıcı konur ve
// aşağıdaki serbest operator< ile soyada göre dizilir; Ogrenci değişmez.
struct SoyadSirasi {
    const Ogrenci* ogrenci;
};

bool operator<(const SoyadSirasi& a, const SoyadSirasi& b) {
    if (turkceOnce(a.ogrenci->soyad(), b.ogrenci->soyad())) return true;
    if (turkceOnce(b.ogrenci->soyad(), a.ogrenci->soyad())) return false;
    return turkceOnce(a.ogrenci->ad(), b.ogrenci->ad());
}

void planiDenetle(const std::vector<PlanKalemi>& plan) {
    if (plan.empty()) return;
    double toplam = 0;
    for (std::size_t i = 0; i < plan.size(); ++i) {
        const auto& k = plan[i];
        if (k.etiket != "SINAV" && k.etiket != "ODEV" && k.etiket != "PROJE") {
            throw GecersizKayit("bilinmeyen değerlendirme türü: " + k.etiket);
        }
        if (k.ad.empty()) throw GecersizKayit("değerlendirme adı boş olamaz");
        if (!(k.agirlik > 0)) throw AgirlikHatasi("ağırlık 0'dan büyük olmalı");
        for (std::size_t j = 0; j < i; ++j) {
            if (plan[j].ad == k.ad) throw GecersizKayit("aynı ad iki kez var: " + k.ad);
        }
        toplam += k.agirlik;
    }
    if (std::abs(toplam - 100) > 0.001) {
        throw AgirlikHatasi("plandaki ağırlıkların toplamı 100 olmalı");
    }
}
}  // namespace

void NotDefteri::ogrenciEkle(Ogrenci ogrenci) {
    if (!ogrenci.gecerliMi()) {
        throw GecersizKayit(
            "numara 9 rakam, yarıyıl 1-8 olmalı, ad ve soyad boş olmamalı");
    }
    if (numarayaGore_.bul(ogrenci.no()) != nullptr) {
        throw GecersizKayit("bu numara zaten kayıtlı: " + ogrenci.no());
    }
    // Liste düğümleri yer değiştirmediği için adresleri saklamak güvenlidir
    Karne& karne = karneler_.ekleSona(Karne(ogrenci.no()));
    Ogrenci& eklenen = ogrenciler_.ekleSona(std::move(ogrenci));
    numarayaGore_.ekle(eklenen.no(), Konum{&eklenen, &karne});
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod,
                                                       std::string ad,
                                                       int kredi,
                                                       std::vector<PlanKalemi> plan,
                                                       int yariyil) {
    if (kod.empty() || ad.empty() || kredi <= 0) {
        throw GecersizKayit("ders kodu ve adı boş, kredi sıfır ya da negatif olamaz");
    }
    for (const auto& d : dersler_) {
        if (d->kod == kod) throw GecersizKayit("bu ders zaten tanımlı: " + kod);
    }
    if (!yariyilGecerliMi(yariyil)) throw GecersizKayit("yarıyıl 1-8 olmalı");
    planiDenetle(plan);
    dersler_.push_back(std::make_shared<const DersTanimi>(
        DersTanimi{std::move(kod), std::move(ad), kredi, std::move(plan), yariyil}));
    return dersler_.back();
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                   std::shared_ptr<const DersTanimi> ders) {
    const Konum& konum = bul(no);
    if (ders && ders->yariyil > konum.ogrenci->yariyil()) {
        throw GecersizKayit("üst yarıyıldan ders alınamaz: " + ders->kod + ", " +
                            yariyilAdi(ders->yariyil));
    }
    return konum.karne->dersEkle(std::move(ders));
}

std::vector<std::string> NotDefteri::donemDerslerineKaydet(const std::string& no) {
    const Konum& konum = bul(no);
    std::vector<std::string> eklenen;
    for (const auto& d : dersler_) {
        if (d->yariyil != konum.ogrenci->yariyil()) continue;
        if (konum.karne->bul(d->kod) != nullptr) continue;  // zaten kayıtlı
        konum.karne->dersEkle(d);
        eklenen.push_back(d->kod);
    }
    return eklenen;
}

void NotDefteri::yariyilIlerlet(const std::string& no) {
    const Konum& konum = bul(no);
    const int simdiki = konum.ogrenci->yariyil();
    if (simdiki == kSonYariyil) throw GecersizKayit("öğrenci son yarıyılda");
    const int gereken = gerekenKredi(simdiki);
    const DonemOzeti ozet = konum.karne->donemOzeti(simdiki, gereken);
    if (gereken == 0 || ozet.notlanan < gereken) {
        throw GecersizKayit("yarıyılın notları tamamlanmadı: " +
                            std::to_string(ozet.notlanan) + " / " +
                            std::to_string(gereken) + " kredi");
    }
    konum.ogrenci->yariyilIlerlet();
}

int NotDefteri::gerekenKredi(int yariyil) const {
    int toplam = 0;
    for (const auto& d : dersler_) {
        if (d->yariyil == yariyil) toplam += d->kredi;
    }
    return toplam;
}

std::vector<DonemOzeti> NotDefteri::donemler(const std::string& no) const {
    const Konum& konum = bul(no);
    std::vector<DonemOzeti> sonuc;
    for (int y = 1; y <= konum.ogrenci->yariyil(); ++y) {
        const int gereken = gerekenKredi(y);
        if (gereken == 0) continue;  // müfredatta dersi olmayan yarıyıl
        sonuc.push_back(konum.karne->donemOzeti(y, gereken));
    }
    return sonuc;
}

bool NotDefteri::ganoKesinMi(const std::string& no) const {
    const auto liste = donemler(no);
    for (const auto& d : liste) {
        if (d.notlanan < d.gereken) return false;
    }
    return !liste.empty();
}

std::shared_ptr<const DersTanimi> NotDefteri::ders(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) return d;
    }
    throw DersBulunamadi(kod);
}

const NotDefteri::Konum& NotDefteri::bul(const std::string& no) const {
    const Konum* konum = numarayaGore_.bul(no);
    if (konum == nullptr) throw OgrenciBulunamadi(no);
    return *konum;
}

const Ogrenci& NotDefteri::ogrenci(const std::string& no) const {
    return *bul(no).ogrenci;
}

const Karne& NotDefteri::karne(const std::string& no) const {
    return *bul(no).karne;
}

DersKaydi& NotDefteri::kayit(const std::string& no, const std::string& kod) {
    DersKaydi* bulunan = bul(no).karne->bul(kod);
    if (bulunan == nullptr) {
        throw GecersizKayit("öğrenci bu derse kayıtlı değil: " + kod);
    }
    return *bulunan;
}

DersRaporu NotDefteri::dersRaporu(const std::string& kod) const {
    DersRaporu rapor(ders(kod));
    for (const auto& o : ogrenciler_) {
        const DersKaydi* k = karne(o.no()).bul(kod);
        if (k == nullptr) continue;
        if (k->tamMi()) {
            rapor.ekle({o.adSoyad(), k->ortalama()});
        } else {
            rapor.eksikEkle();
        }
    }
    return rapor;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(int n) const {
    Obek<std::pair<double, std::string>> obek;  // önce GANO'ya göre karşılaştırır
    for (const auto& o : ogrenciler_) {
        // Tek dersle hesaplanmış ortalama, tüm derslerini alanla yarışmasın
        if (!ganoKesinMi(o.no())) continue;
        const double gano = karne(o.no()).gano();
        if (!onurUnvani(gano).empty()) obek.ekle({gano, o.adSoyad()});
    }
    std::vector<std::pair<double, std::string>> sonuc;
    while (!obek.bosMu() && static_cast<int>(sonuc.size()) < n) {
        sonuc.push_back(obek.cikar());
    }
    return sonuc;
}

std::vector<Ogrenci> NotDefteri::alfabetikListe() const {
    AramaAgaci<SoyadSirasi> agac;
    for (const auto& o : ogrenciler_) agac.ekle(SoyadSirasi{&o});
    std::vector<Ogrenci> sonuc;
    agac.icSira([&sonuc](const SoyadSirasi& s) { sonuc.push_back(*s.ogrenci); });
    return sonuc;
}

void NotDefteri::ornekVeriEkle() {
    if (!ogrenciler_.bosMu() || !dersler_.empty()) {
        throw GecersizKayit("örnek veri yalnız boş deftere yüklenir");
    }
    const auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5,
                             {{"SINAV", "Ara Sınav", 40},
                              {"ODEV", "Lab Ödevleri", 20},
                              {"PROJE", "Dönem Projesi", 40}},
                             3);
    const auto ayrik = dersEkle("BILB2003", "Ayrık Matematik", 4,
                                {{"SINAV", "Ara Sınav", 40}, {"SINAV", "Final", 60}}, 3);
    const auto mat = dersEkle("MAT1001", "Matematik I", 4,
                              {{"SINAV", "Ara Sınav", 40}, {"SINAV", "Final", 60}});
    const auto fiz = dersEkle("FIZ1001", "Fizik I", 4,
                              {{"SINAV", "Ara Sınav", 40},
                               {"ODEV", "Deney Raporu", 20},
                               {"SINAV", "Final", 40}});
    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz", 3));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Demir", 3));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Kaya", 3));
    ogrenciEkle(Ogrenci("202612348", "Can", "Şahin", 3));
    ogrenciEkle(Ogrenci("202612349", "Elif", "Çelik", 3));
    ogrenciEkle(Ogrenci("202612350", "Burak", "Öztürk", 3));
    ogrenciEkle(Ogrenci("202612351", "Selin", "Aydın", 3));
    ogrenciEkle(Ogrenci("202612352", "Emre", "Güneş", 3));
    ogrenciEkle(Ogrenci("202612353", "Ece", "Arslan", 1));

    DersKaydi& ayse = derseKaydet("202612345", yg);
    ayse += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    ayse += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    ayse += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);

    DersKaydi& mehmet = derseKaydet("202612346", yg);
    mehmet += std::make_unique<Sinav>("Ara Sınav", 40, 45);
    mehmet += std::make_unique<Odev>("Lab Ödevleri", 20, 70, 3);
    mehmet += std::make_unique<Proje>("Dönem Projesi", 40, 60, 50);
    DersKaydi& mehmetMat = derseKaydet("202612346", mat);
    mehmetMat += std::make_unique<Sinav>("Ara Sınav", 40, 70);
    mehmetMat += std::make_unique<Sinav>("Final", 60, 80);

    DersKaydi& zeynep = derseKaydet("202612347", yg);
    zeynep += std::make_unique<Sinav>("Ara Sınav", 40, 95);
    zeynep += std::make_unique<Odev>("Lab Ödevleri", 20, 100, 0);
    zeynep += std::make_unique<Proje>("Dönem Projesi", 40, 90, 95);
    DersKaydi& zeynepMat = derseKaydet("202612347", mat);
    zeynepMat += std::make_unique<Sinav>("Ara Sınav", 40, 85);
    zeynepMat += std::make_unique<Sinav>("Final", 60, 88);

    DersKaydi& elif = derseKaydet("202612349", yg);
    elif += std::make_unique<Sinav>("Ara Sınav", 40, 88);
    elif += std::make_unique<Odev>("Lab Ödevleri", 20, 95, 0);
    elif += std::make_unique<Proje>("Dönem Projesi", 40, 80, 90);
    DersKaydi& elifMat = derseKaydet("202612349", mat);
    elifMat += std::make_unique<Sinav>("Ara Sınav", 40, 75);
    elifMat += std::make_unique<Sinav>("Final", 60, 82);

    DersKaydi& burak = derseKaydet("202612350", yg);
    burak += std::make_unique<Sinav>("Ara Sınav", 40, 62);
    burak += std::make_unique<Odev>("Lab Ödevleri", 20, 80, 2);
    burak += std::make_unique<Proje>("Dönem Projesi", 40, 70, 75);
    DersKaydi& burakFiz = derseKaydet("202612350", fiz);
    burakFiz += std::make_unique<Sinav>("Ara Sınav", 40, 55);
    burakFiz += std::make_unique<Odev>("Deney Raporu", 20, 75, 0);
    burakFiz += std::make_unique<Sinav>("Final", 40, 68);

    DersKaydi& selin = derseKaydet("202612351", yg);
    selin += std::make_unique<Sinav>("Ara Sınav", 40, 72);
    selin += std::make_unique<Odev>("Lab Ödevleri", 20, 85, 0);
    selin += std::make_unique<Proje>("Dönem Projesi", 40, 75, 70);
    DersKaydi& selinMat = derseKaydet("202612351", mat);
    selinMat += std::make_unique<Sinav>("Ara Sınav", 40, 90);
    selinMat += std::make_unique<Sinav>("Final", 60, 94);
    DersKaydi& selinFiz = derseKaydet("202612351", fiz);
    selinFiz += std::make_unique<Sinav>("Ara Sınav", 40, 80);
    selinFiz += std::make_unique<Odev>("Deney Raporu", 20, 90, 0);
    selinFiz += std::make_unique<Sinav>("Final", 40, 84);

    DersKaydi& emre = derseKaydet("202612352", yg);
    emre += std::make_unique<Sinav>("Ara Sınav", 40, 50);
    emre += std::make_unique<Odev>("Lab Ödevleri", 20, 60, 1);
    emre += std::make_unique<Proje>("Dönem Projesi", 40, 55, 60);
    DersKaydi& emreMat = derseKaydet("202612352", mat);
    emreMat += std::make_unique<Sinav>("Ara Sınav", 40, 58);
    emreMat += std::make_unique<Sinav>("Final", 60, 65);

    // 3. yarıyıldaki dört öğrencinin bütün dersleri tamam: GANO'ları kesin
    DersKaydi& zeynepFiz = derseKaydet("202612347", fiz);
    zeynepFiz += std::make_unique<Sinav>("Ara Sınav", 40, 90);
    zeynepFiz += std::make_unique<Odev>("Deney Raporu", 20, 95, 0);
    zeynepFiz += std::make_unique<Sinav>("Final", 40, 92);
    DersKaydi& zeynepAyrik = derseKaydet("202612347", ayrik);
    zeynepAyrik += std::make_unique<Sinav>("Ara Sınav", 40, 88);
    zeynepAyrik += std::make_unique<Sinav>("Final", 60, 94);
    DersKaydi& elifFiz = derseKaydet("202612349", fiz);
    elifFiz += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    elifFiz += std::make_unique<Odev>("Deney Raporu", 20, 85, 0);
    elifFiz += std::make_unique<Sinav>("Final", 40, 80);
    DersKaydi& elifAyrik = derseKaydet("202612349", ayrik);
    elifAyrik += std::make_unique<Sinav>("Ara Sınav", 40, 80);
    elifAyrik += std::make_unique<Sinav>("Final", 60, 88);
    DersKaydi& burakMat = derseKaydet("202612350", mat);
    burakMat += std::make_unique<Sinav>("Ara Sınav", 40, 60);
    burakMat += std::make_unique<Sinav>("Final", 60, 72);
    DersKaydi& burakAyrik = derseKaydet("202612350", ayrik);
    burakAyrik += std::make_unique<Sinav>("Ara Sınav", 40, 55);
    burakAyrik += std::make_unique<Sinav>("Final", 60, 70);
    DersKaydi& selinAyrik = derseKaydet("202612351", ayrik);
    selinAyrik += std::make_unique<Sinav>("Ara Sınav", 40, 70);
    selinAyrik += std::make_unique<Sinav>("Final", 60, 82);

    // 1. sınıf öğrencisi: yalnız 1. yarıyılın 8 kredisinden sorumlu
    DersKaydi& eceMat = derseKaydet("202612353", mat);
    eceMat += std::make_unique<Sinav>("Ara Sınav", 40, 82);
    eceMat += std::make_unique<Sinav>("Final", 60, 86);
    DersKaydi& eceFiz = derseKaydet("202612353", fiz);
    eceFiz += std::make_unique<Sinav>("Ara Sınav", 40, 76);
    eceFiz += std::make_unique<Odev>("Deney Raporu", 20, 80, 0);
    eceFiz += std::make_unique<Sinav>("Final", 40, 78);

    // Ağırlığı bilerek eksik: karnedeki uyarıyı ve hedef not hesabını gösterir
    derseKaydet("202612348", yg) += std::make_unique<Sinav>("Ara Sınav", 40, 65);
}

}  // namespace okul
