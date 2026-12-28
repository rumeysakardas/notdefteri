#include "ders_raporu.hpp"

#include <ostream>
#include <utility>

#include "algoritma.hpp"
#include "harf_notu.hpp"
#include "tablo.hpp"

namespace okul {

DersRaporu::DersRaporu(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {}

void DersRaporu::ekle(RaporSatiri satir) { satirlar_.push_back(std::move(satir)); }

double DersRaporu::ortalama() const {
    if (satirlar_.empty()) return 0;
    double toplam = 0;
    for (const auto& s : satirlar_) toplam += s.ortalama;
    return toplam / static_cast<double>(satirlar_.size());
}

double DersRaporu::enYuksek() const {
    const auto sirali = basariSirasi();
    return sirali.empty() ? 0 : sirali.front().ortalama;
}

double DersRaporu::enDusuk() const {
    const auto sirali = basariSirasi();
    return sirali.empty() ? 0 : sirali.back().ortalama;
}

std::vector<RaporSatiri> DersRaporu::basariSirasi() const {
    auto sirali = satirlar_;
    sirala(sirali, [](const RaporSatiri& a, const RaporSatiri& b) {
        return a.ortalama > b.ortalama;
    });
    return sirali;
}

std::vector<RaporSatiri> DersRaporu::kalanlar() const {
    return filtrele(satirlar_, [](const RaporSatiri& s) {
        return yuvarla(s.ortalama) < kGecmeNotu;
    });
}

int DersRaporu::harfSayisi(const std::string& harf) const {
    int adet = 0;
    for (const auto& s : satirlar_) {
        if (harfNotu(s.ortalama) == harf) ++adet;
    }
    return adet;
}

void DersRaporu::yazdir(std::ostream& os) const {
    os << "\n--- Ders raporu: " << ders_->kod << " " << ders_->ad << " ---\n";
    if (eksikSayisi_ > 0) {
        os << "Notları tamamlanmamış " << eksikSayisi_
           << " öğrenci hesaba katılmadı.\n";
    }
    if (satirlar_.empty()) {
        os << "Notları tamamlanmış öğrenci yok.\n";
        return;
    }
    const auto kalan = kalanlar();
    Tablo ozet({"Öğrenci", "Ortalama", "En yüksek", "En düşük", "Geçen", "Kalan"});
    ozet.satirEkle({std::to_string(ogrenciSayisi()), bicimle(ortalama(), 1),
                    bicimle(enYuksek(), 1), bicimle(enDusuk(), 1),
                    std::to_string(ogrenciSayisi() - kalan.size()),
                    std::to_string(kalan.size())});
    os << ozet << "\nBaşarı sırası:\n";

    Tablo sira({"Sıra", "Öğrenci", "Ortalama", "Harf"});
    int no = 1;
    for (const auto& s : basariSirasi()) {
        sira.satirEkle({std::to_string(no++), s.ogrenci, bicimle(s.ortalama, 1),
                        harfNotu(s.ortalama)});
    }
    os << sira << "\nKalanlar:\n";
    if (kalan.empty()) os << "  yok\n";
    for (const auto& s : kalan) os << "  " << s.ogrenci << "\n";

    os << "\nHarf notu dağılımı:\n";
    for (const auto& e : harfTablosu()) {
        const int adet = harfSayisi(e.harf);
        os << "  " << e.harf << " │";
        for (int i = 0; i < adet; ++i) os << "███";
        if (adet > 0) os << " " << adet;
        os << "\n";
    }
}

}  // namespace okul
