#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "ders_tanimi.hpp"

namespace okul {

struct RaporSatiri {
    std::string ogrenci;
    double ortalama = 0;
};

// Bir dersin notları tamamlanmış öğrencileri üzerinden istatistikler
class DersRaporu {
public:
    explicit DersRaporu(std::shared_ptr<const DersTanimi> ders);

    void ekle(RaporSatiri satir);
    void eksikEkle() { ++eksikSayisi_; }  // ağırlığı 100 olmayan kayıt

    std::size_t ogrenciSayisi() const { return satirlar_.size(); }
    int eksikSayisi() const { return eksikSayisi_; }
    // Üçü de satır yoksa 0 döner
    double ortalama() const;
    double enYuksek() const;
    double enDusuk() const;
    std::vector<RaporSatiri> basariSirasi() const;  // yüksekten düşüğe
    std::vector<RaporSatiri> kalanlar() const;
    int harfSayisi(const std::string& harf) const;
    void yazdir(std::ostream& os) const;

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<RaporSatiri> satirlar_;
    int eksikSayisi_ = 0;
};

}  // namespace okul
