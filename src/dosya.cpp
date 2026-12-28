#include "dosya.hpp"

#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include "hatalar.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

namespace okul {

namespace {
// Akıştan sıradaki alanı okur; eksik ya da yanlış türdeyse hata verir
template<typename T>
T alan(std::istream& is) {
    T deger{};
    if (!(is >> deger)) throw GecersizKayit("eksik ya da hatalı alan");
    return deger;
}

// Boşluk içerebilen alanlar dosyada tırnak içindedir
std::string metinAlani(std::istream& is) {
    std::string deger;
    if (!(is >> std::quoted(deger))) throw GecersizKayit("eksik metin alanı");
    return deger;
}

// Etiketten doğru türü kurar: kaydederken sanal çağrının yaptığının tersi
std::unique_ptr<Degerlendirme> notOku(const std::string& etiket, std::istream& is) {
    auto ad = metinAlani(is);
    const auto agirlik = alan<double>(is);
    const auto ilk = alan<double>(is);
    if (etiket == "SINAV") {
        return std::make_unique<Sinav>(std::move(ad), agirlik, ilk);
    }
    if (etiket == "ODEV") {
        return std::make_unique<Odev>(std::move(ad), agirlik, ilk, alan<int>(is));
    }
    return std::make_unique<Proje>(std::move(ad), agirlik, ilk, alan<double>(is));
}
}  // namespace

void yaz(const NotDefteri& defter, std::ostream& os) {
    // Ondalıklı sayılar okununca aynı değere dönsün
    os << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const auto& d : defter.dersler()) {
        os << "DERS " << std::quoted(d->kod) << ' ' << std::quoted(d->ad) << ' '
           << d->kredi << " YARIYIL " << d->yariyil;
        for (const auto& k : d->plan) {
            os << ' ' << k.etiket << ' ' << std::quoted(k.ad) << ' ' << k.agirlik;
        }
        os << '\n';
    }
    for (const auto& o : defter.ogrenciler()) {
        os << "OGRENCI " << std::quoted(o.no()) << ' ' << std::quoted(o.ad()) << ' '
           << std::quoted(o.soyad()) << " YARIYIL " << o.yariyil() << '\n';
        for (const auto& k : defter.karne(o.no()).kayitlar()) {
            os << "KAYIT " << std::quoted(o.no()) << ' ' << std::quoted(k.ders().kod)
               << '\n';
            for (const auto& d : k.bilesenler()) {
                d->yaz(os);  // sanal çağrı: her tür kendi satırını yazar
                os << '\n';
            }
        }
    }
}

std::unique_ptr<NotDefteri> oku(std::istream& is) {
    auto defter = std::make_unique<NotDefteri>();
    DersKaydi* kayit = nullptr;  // gözlemci: notların ekleneceği son KAYIT
    std::string satir;
    for (int no = 1; std::getline(is, satir); ++no) {
        std::istringstream alanlar(satir);
        std::string etiket;
        if (!(alanlar >> etiket)) continue;  // boş satır
        try {
            if (etiket == "DERS") {
                auto kod = metinAlani(alanlar);
                auto ad = metinAlani(alanlar);
                const int kredi = alan<int>(alanlar);
                std::vector<PlanKalemi> plan;
                std::string tur;
                int yariyil = 1;  // eski dosyalarda yazmaz
                while (alanlar >> tur) {
                    if (tur == "YARIYIL") {
                        yariyil = alan<int>(alanlar);
                        continue;
                    }
                    auto kalemAdi = metinAlani(alanlar);
                    plan.push_back({tur, std::move(kalemAdi), alan<double>(alanlar)});
                }
                defter->dersEkle(std::move(kod), std::move(ad), kredi, std::move(plan),
                                 yariyil);
            } else if (etiket == "OGRENCI") {
                auto numara = metinAlani(alanlar);
                auto ad = metinAlani(alanlar);
                auto soyad = metinAlani(alanlar);
                int yariyil = 1;  // eski dosyalarda yazmaz
                std::string ek;
                if (alanlar >> ek) {
                    if (ek != "YARIYIL") throw GecersizKayit("bilinmeyen alan " + ek);
                    yariyil = alan<int>(alanlar);
                }
                defter->ogrenciEkle(Ogrenci(std::move(numara), std::move(ad),
                                            std::move(soyad), yariyil));
            } else if (etiket == "KAYIT") {
                const auto numara = metinAlani(alanlar);
                const auto kod = metinAlani(alanlar);
                kayit = &defter->derseKaydet(numara, defter->ders(kod));
            } else if (etiket == "SINAV" || etiket == "ODEV" || etiket == "PROJE") {
                if (kayit == nullptr) throw GecersizKayit("not bir derse bağlı değil");
                *kayit += notOku(etiket, alanlar);
            } else {
                throw GecersizKayit("bilinmeyen etiket " + etiket);
            }
        } catch (const NotDefteriHatasi& hata) {
            throw DosyaHatasi(std::to_string(no) + ". satır: " + hata.what());
        }
    }
    return defter;
}

void kaydet(const NotDefteri& defter, const std::filesystem::path& yol) {
    // Önce geçici dosyaya: yazma yarıda kalırsa eski kayıt bozulmaz
    std::filesystem::path gecici = yol;
    gecici += ".tmp";
    {
        std::ofstream dosya(gecici);
        yaz(defter, dosya);
        dosya.flush();
        if (!dosya) throw DosyaHatasi("dosyaya yazılamadı");
    }
    std::error_code hata;
    std::filesystem::rename(gecici, yol, hata);
    if (hata) throw DosyaHatasi("kayıt dosyası değiştirilemedi");
}

std::unique_ptr<NotDefteri> yukle(const std::filesystem::path& yol) {
    if (!std::filesystem::exists(yol)) return std::make_unique<NotDefteri>();
    std::ifstream dosya(yol);
    if (!dosya) throw DosyaHatasi("kayıt dosyası açılamadı");
    return oku(dosya);
}

}  // namespace okul
