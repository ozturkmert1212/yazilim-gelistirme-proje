# DepoTakip

Bir marketin ürünlerini, fiyatlarını ve stoklarını izleyen C++20 konsol uygulaması.
KTÜ Yazılım Geliştirme I (BILB2001) dönem projesi.

## Derleme ve test

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama
```
