#pragma once
#include <filesystem>
#include <iosfwd>
#include <memory>

#include "not_defteri.hpp"

namespace okul {

// Metin biçimi: her satır bir tür etiketiyle başlar (OGRENCI, DERS, KAYIT,
// SINAV, ODEV, PROJE). OGRENCI ve DERS satırında YARIYIL bulunur. DERS satırının sonunda dersin planı yer alır. Not satırları kendilerinden önceki KAYIT'a aittir.
void yaz(const NotDefteri& defter, std::ostream& os);
std::unique_ptr<NotDefteri> oku(std::istream& is);  // bozuksa DosyaHatasi

void kaydet(const NotDefteri& defter, const std::filesystem::path& yol);
std::unique_ptr<NotDefteri> yukle(const std::filesystem::path& yol);  // dosya yoksa boş defter

}  // namespace okul
