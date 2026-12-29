# DepoTakip sınıf diyagramı

Dolu baklava sahiplik (kompozisyon), boş üçgen kalıtım, kesikli ok bağımlılıktır.
`+` public, `-` private, italik üye saf sanaldır. `Urun*` sahip olmayan gözlemcidir.

PNG dosyaları buradaki Mermaid kodundan üretilir.

## Depo ve ürünler

```mermaid
---
config:
  theme: neutral
---
classDiagram
    direction TB

    class Depo {
        -urunler_ : vector~unique_ptr~Urun~~
        -barkodTablosu_ : HashTablosu~string, Urun*~
        -gecmis_ : Yigin~StokHareketi~
        -siparisler_ : Kuyruk~Siparis~
        +ekle(urun) bool
        +ornekVeriEkle(bugun) int
        +bul(barkod) Urun#42;
        +stokGiris(barkod, miktar)
        +stokCikis(barkod, miktar)
        +geriAl() bool
        +siparisVer(barkod, miktar)
        +siparisTeslimAl() bool
        +urunler() vector
        +katalog() vector
        +kritikStok() vector
        +acilSiparisler() vector
        +sktYaklasanlar(bugun, gun) vector
        +degereGore() vector
        +toplamDeger() Para
    }
    class Urun {
        <<soyut>>
        -barkod_ : string
        -ad_ : string
        -fiyat_ : Para
        -stok_ : int
        -kritikEsik_ : int
        +kategori()* string
        +kdvYuzde()* int
        +satilabilirMi(bugun) bool
        +skt() optional~Tarih~
        +detay() string
        +gecerliMi() bool
        +stokDegeri() Para
        -stokDegistir(fark) bool
    }
    class GidaUrunu {
        -skt_ : Tarih
        +kategori() string
        +kdvYuzde() int
        +satilabilirMi(bugun) bool
        +skt() optional~Tarih~
        +detay() string
        +gecerliMi() bool
    }
    class ElektronikUrun {
        -garantiAy_ : int
        +kategori() string
        +kdvYuzde() int
        +garantiAy() int
        +detay() string
        +gecerliMi() bool
    }
    class TemizlikUrunu {
        +kategori() string
        +kdvYuzde() int
    }
    class Para {
        <<değer tipi>>
        -kurus_ : long long
    }
    class Tarih {
        <<değer tipi>>
        +yil : int
        +ay : int
        +gun : int
        +gecerliMi() bool
    }

    Depo "1" *-- "0..*" Urun : sahip
    Urun <|-- GidaUrunu
    Urun <|-- ElektronikUrun
    Urun <|-- TemizlikUrunu
    Urun *-- Para : fiyat_
    GidaUrunu *-- Tarih : skt_
```

## Şablon kaplar ve hatalar

```mermaid
---
config:
  theme: neutral
---
classDiagram
    direction TB

    class Depo
    class Yigin~T~ {
        <<şablon>>
        -tepe_ : unique_ptr~Dugum~
        -boyut_ : size_t
        +ekle(deger)
        +cikar()
        +tepe() const T&
        +begin() const_iterator
        +end() const_iterator
    }
    class Kuyruk~T~ {
        <<şablon>>
        -bas_ : unique_ptr~Dugum~
        -son_ : Dugum* gözlemci
        -boyut_ : size_t
        +ekle(deger)
        +cikar()
        +on() const T&
        +begin() const_iterator
        +end() const_iterator
    }
    class HashTablosu["HashTablosu&lt;Anahtar, Deger&gt;"] {
        <<şablon>>
        -kovalar_ : vector~vector~Kayit~~
        -boyut_ : size_t
        +ekle(anahtar, deger) bool
        +bul(anahtar) const Deger#42;
    }
    class Obek["Obek&lt;T, Once&gt;"] {
        <<şablon>>
        -dizi_ : vector~T~
        +ekle(deger)
        +cikar()
        +tepe() const T&
    }
    class IkiliAramaAgaci["IkiliAramaAgaci&lt;T, Once&gt;"] {
        <<şablon>>
        -kok_ : unique_ptr~Dugum~
        +ekle(deger)
        +icSiraGez(islem)
    }
    class StokHareketi {
        +barkod : string
        +miktar : int
    }
    class Siparis {
        +barkod : string
        +miktar : int
    }
    class runtime_error["std::runtime_error"]
    class DepoHatasi {
        +what() const char#42;
    }

    Depo *-- Yigin : gecmis_
    Depo *-- Kuyruk : siparisler_
    Depo *-- HashTablosu : barkodTablosu_
    Depo ..> Obek : kullanır
    Depo ..> IkiliAramaAgaci : kullanır
    Depo ..> DepoHatasi : fırlatır
    Yigin ..> StokHareketi : T
    Kuyruk ..> Siparis : T
    runtime_error <|-- DepoHatasi
    DepoHatasi <|-- UrunBulunamadi
    DepoHatasi <|-- YetersizStok
    DepoHatasi <|-- GecersizMiktar
```
