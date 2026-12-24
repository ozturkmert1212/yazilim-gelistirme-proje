# DepoTakip

Bir marketin ürünlerini, fiyatlarını ve stoklarını izleyen C++20 konsol uygulaması.
KTÜ Yazılım Geliştirme I (BILB2001) dönem projesi.

- **Ekip:** Mert Öztürk, _[DOLDURUN: diğer üyeler]_
- **Rapor:** [docs/rapor.pdf](docs/rapor.pdf) (kaynağı `docs/rapor.html`)
- **Sınıf diyagramı:** [docs/sinif-diyagrami.png](docs/sinif-diyagrami.png)
- **Demo videosu:** _[DOLDURUN: bağlantı]_

## Derleme ve test

Gerekenler: C++20 derleyici (g++ 11+, clang++ 14+ ya da Visual Studio 2022) ve CMake 3.20+.

macOS / Linux:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama
```

Windows (Visual Studio 2022); `chcp 65001` Türkçe karakterler içindir:

```bat
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
chcp 65001
build\Debug\uygulama.exe
```

## Kullanım

Menüden numara seçilir. `9` üç örnek ürün (süt, pil, bulaşık deterjanı) yükler; ardından `2` ile
listelenir, `8` ile raporlar görülür. Hareket geçmişi, bekleyen siparişler, acil sipariş önceliği
ve alfabetik katalog da raporlardadır.
Tarih `2026 11 23`, fiyat `32,50` biçiminde girilir. Veriler yalnız program açıkken tutulur.

## Ek puan maddeleri

| Madde | Nerede |
|---|---|
| E1 Barkoda göre O(1) arama | `HashTablosu<Anahtar, Deger>`, `Depo::bul` |
| E2 Acil sipariş önceliği | `Obek<T>`, `Depo::acilSiparisler` |
| E3 Alfabetik katalog | `IkiliAramaAgaci<T>`, `Depo::katalog` |
| E4 İstisnalar ve güçlü garanti | `hatalar.hpp`, `Depo::stokGiris` / `stokCikis` / `siparisVer` |
| E5 Generic algoritmalar | `algoritmalar.hpp`, `Depo`'nun raporları |
