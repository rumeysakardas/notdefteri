#pragma once
#include <stdexcept>
#include <string>

namespace okul {

// Tüm hataların ortak tabanı: menü tek bir catch ile hepsini yakalar
class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& mesaj);
};

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& neden);
};

class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& neden);
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& no);
};

class DersBulunamadi : public NotDefteriHatasi {
public:
    explicit DersBulunamadi(const std::string& kod);
};

// Eksik bilgi ya da ikinci kez ekleme
class GecersizKayit : public NotDefteriHatasi {
public:
    explicit GecersizKayit(const std::string& neden);
};

// Kayıt dosyası okunamadı ya da yazılamadı
class DosyaHatasi : public NotDefteriHatasi {
public:
    explicit DosyaHatasi(const std::string& neden);
};

}  // namespace okul
