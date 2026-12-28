#include "not_defteri.hpp"

#include <cmath>
#include <cstddef>

#include "arama_agaci.hpp"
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
        throw GecersizKayit("numara 9 rakam olmalı, ad ve soyad boş olmamalı");
    }
    if (numarayaGore_.bul(ogrenci.no()) != nullptr) {
        throw GecersizKayit("bu numara zaten kayıtlı: " + ogrenci.no());
    }
    // Liste düğümleri yer değiştirmediği için adresleri saklamak güvenlidir
    Karne& karne = karneler_.ekleSona(Karne(ogrenci.no()));
    const Ogrenci& eklenen = ogrenciler_.ekleSona(std::move(ogrenci));
    numarayaGore_.ekle(eklenen.no(), Konum{&eklenen, &karne});
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod,
                                                       std::string ad,
                                                       int kredi,
                                                       std::vector<PlanKalemi> plan) {
    if (kod.empty() || ad.empty() || kredi <= 0) {
        throw GecersizKayit("ders kodu ve adı boş, kredi sıfır ya da negatif olamaz");
    }
    for (const auto& d : dersler_) {
        if (d->kod == kod) throw GecersizKayit("bu ders zaten tanımlı: " + kod);
    }
    planiDenetle(plan);
    dersler_.push_back(std::make_shared<const DersTanimi>(
        DersTanimi{std::move(kod), std::move(ad), kredi, std::move(plan)}));
    return dersler_.back();
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                   std::shared_ptr<const DersTanimi> ders) {
    return bul(no).karne->dersEkle(std::move(ders));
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
        const Karne& k = karne(o.no());
        if (k.tamKredi() > 0) obek.ekle({k.gano(), o.adSoyad()});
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
                              {"PROJE", "Dönem Projesi", 40}});
    const auto mat = dersEkle("MAT1001", "Matematik I", 4,
                              {{"SINAV", "Ara Sınav", 40}, {"SINAV", "Final", 60}});
    const auto fiz = dersEkle("FIZ1001", "Fizik I", 4,
                              {{"SINAV", "Ara Sınav", 40},
                               {"ODEV", "Deney Raporu", 20},
                               {"SINAV", "Final", 40}});
    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Demir"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Kaya"));
    ogrenciEkle(Ogrenci("202612348", "Can", "Şahin"));
    ogrenciEkle(Ogrenci("202612349", "Elif", "Çelik"));
    ogrenciEkle(Ogrenci("202612350", "Burak", "Öztürk"));
    ogrenciEkle(Ogrenci("202612351", "Selin", "Aydın"));
    ogrenciEkle(Ogrenci("202612352", "Emre", "Güneş"));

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

    // Ağırlığı bilerek eksik: karnedeki uyarıyı ve hedef not hesabını gösterir
    derseKaydet("202612348", yg) += std::make_unique<Sinav>("Ara Sınav", 40, 65);
}

}  // namespace okul
