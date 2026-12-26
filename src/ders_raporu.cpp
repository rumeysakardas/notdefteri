#include "ders_raporu.hpp"

#include <iomanip>
#include <ostream>
#include <utility>

#include "algoritma.hpp"
#include "harf_notu.hpp"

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
    os << "--- Ders raporu: " << ders_->kod << " " << ders_->ad << " ---\n"
       << std::fixed << std::setprecision(1);
    if (eksikSayisi_ > 0) {
        os << "Notları tamamlanmamış " << eksikSayisi_
           << " öğrenci hesaba katılmadı.\n";
    }
    if (satirlar_.empty()) {
        os << "Notları tamamlanmış öğrenci yok.\n";
        return;
    }
    os << "Ortalama: " << ortalama() << "  En yüksek: " << enYuksek()
       << "  En düşük: " << enDusuk() << "\n\nBaşarı sırası:\n";
    for (const auto& s : basariSirasi()) {
        os << "  " << s.ortalama << "  " << harfNotu(s.ortalama) << "  "
           << s.ogrenci << "\n";
    }
    os << "\nKalanlar:\n";
    const auto kalan = kalanlar();
    if (kalan.empty()) os << "  yok\n";
    for (const auto& s : kalan) os << "  " << s.ogrenci << "\n";

    os << "\nHarf notu dağılımı:\n";
    for (const char* harf :
         {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"}) {
        const int adet = harfSayisi(harf);
        os << "  " << harf << " " << std::string(static_cast<std::size_t>(adet), '#')
           << "\n";
    }
}

}  // namespace okul
