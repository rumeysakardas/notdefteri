# NotDefteri: Öğrenci Not Yönetim Sistemi

YG I (BILB2001) dönem projesi, Proje 1. Dersleri, öğrencileri ve değerlendirmeleri tutan; ağırlıklı
ortalama, harf notu ve GANO hesaplayan C++20 konsol uygulaması.

**Ekip:** Rümeysa Kardaş (439221)

## Derleme ve çalıştırma

Gerekenler: CMake 3.20+ ve C++20 destekli bir derleyici (Windows'ta Visual Studio, "C++ ile
masaüstü geliştirme" bileşeniyle).

Windows (PowerShell):

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```

Linux, macOS:

```bash
cmake -S . -B build && cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

## Örnek veri

Menüden `7` seçilince 9 öğrenci ve 4 ders yüklenir (defter doluysa önce silmek için onay ister). Denemek için:

- `5`, sonra `202612345`: Ayşe'nin karnesi (ortalama 82.4, BB; 17 kredinin 5'i, GANO 3.00)
- `5`, sonra `202612351`: iki yarıyılı da tamamlanmış Selin'in karnesi (GANO 2.82)
- `13`, sonra `202612353`: Ece'yi 2. yarıyıla geçirir; Ayşe'de ise notları eksik olduğu için reddeder
- `5`, sonra `202612348`: ağırlığı tamamlanmamış ders için uyarı
- `6`, sonra `BILB2001`: ders raporu
- `8`, sonra `10`: onur listesi (Zeynep yüksek onur, Elif onur)
- `4`, sonra `BILB2001` ve `202612348`: Can'ın eksik ödev ve proje notları peş peşe sorulur
- `12`, sonra `202612348` ve `BILB2001`: Can'ın her harf notu için finalden alması gereken puan

## Yarıyıl ve kredi

Her öğrencinin ve her dersin bir yarıyılı vardır (1-8). Bir yarıyılda alınması gereken kredi, o
yarıyıla tanımlanmış derslerin kredi toplamıdır. Öğrenci 1. yarıyıldan bulunduğu yarıyıla kadarki
derslerden sorumludur. Bu kredilerin hepsi notlanmadan öğrenci onur listesine
girmez. GANO, KTÜ yönetmeliğindeki AGNO ile aynı ortalamadır: ilk yarıyıldan beri alınan dersler. Üst yarıyıldan ders alınamaz, alttan alınabilir.

## Not girişi

Dersin planı (kaç sınav, ödev, proje; adları ve ağırlıkları) ders tanımlanırken (menü 2) bir kez
girilir, ağırlıkların toplamı 100 olmalıdır. Menü 4'te ders bir kez seçilir; program her öğrencinin
eksik notlarını sırayla sorar ve menüye dönmeden sıradaki öğrenciye geçer. Silinen bir not (menü 10)
yeniden eksik sayılır.

## Tamamlanan ek puan maddeleri

- **E1, onur listesi:** `Obek<std::pair<double, std::string>>` (`include/obek.hpp`), menü 8.
  GANO 3.00-3.50 onur, 3.51-4.00 yüksek onurdur (KTÜ lisans yönetmeliğindeki sınırlar)
- **E2, alfabetik sınıf listesi:** `AramaAgaci` (`include/arama_agaci.hpp`), menü 9, sonra 2.
  Sıralama Türk alfabesine göredir ve `Ogrenci` sınıfını değiştirmez.
- **E3, numaraya göre O(1) arama:** `HashTablosu` (`include/hash_tablosu.hpp`); numarayla yapılan
  her arama bunu kullanır.
- **E4, hata sınıfları:** `NotDefteriHatasi` tabanı ve türevleri (`include/hatalar.hpp`). Denemek
  için menü 5'te olmayan bir numara, menü 4'te 100'den büyük puan girin.
- **E5, generic algoritmalar:** `filtrele` ve `sirala` (`include/algoritma.hpp`); ders raporundaki
  başarı sırası, kalanlar listesi ve harf notu dağılımı
- **E6, dosyaya kaydetme:** `kaydet` ve `yukle` (`include/dosya.hpp`). Her işlemden sonra
  çalışılan klasördeki `notdefteri.txt` dosyasına yazılır, program açılınca geri okunur. Baştan
  başlamak için menü 11.

## Kurallar

- Ödevde gecikme günü başına 10 puan kırılır; projede rapor %40, sunum %60'tır.
- Harf notu ve GANO yalnız ağırlık toplamı 100 olan dersler için hesaplanır.
- Hedef not: (hedef − şu ana kadarki katkı) × 100 / kalan ağırlık; yukarı yuvarlanır.
- Ortalaması 60'ın altında olan öğrenci dersten kalmış sayılır.

## Bilinen eksikler

- Girilmiş bir not değiştirilemez; silinip (menü 10) yeniden girilir.
- Öğrenci silinemez.
- Eski Windows konsollarında klavyeden Türkçe karakter girişi bozulabilir; örnek veri etkilenmez.

## Kaynaklar

- BILB2001 Yazılım Geliştirme I ders föyleri ve dönem projesi belgesi
- Yapay zekâ kullanım beyanı: `docs/rapor.pdf`, 9. bölüm
