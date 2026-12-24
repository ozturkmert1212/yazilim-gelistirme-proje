#include "elektronik_urun.hpp"
#include "gida_urunu.hpp"
#include "para.hpp"
#include "tarih.hpp"
#include "temizlik_urunu.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

using depo::ElektronikUrun;
using depo::GidaUrunu;
using depo::Para;
using depo::Tarih;
using depo::TemizlikUrunu;
using depo::Urun;

template <typename T>
std::string metin(const T& deger) {
    std::ostringstream os;
    os << deger;
    return os.str();
}

void testPara() {
    // Aritmetik
    assert(Para(1250) + Para(250) == Para(1500));
    assert(Para(1250) - Para(250) == Para(1000));
    assert(Para(1250) * 3 == Para(3750));
    assert(3 * Para(5) == Para(15));

    Para toplam;
    toplam += Para(100);
    toplam += Para(50);
    assert(toplam == Para(150));

    // Karşılaştırma
    assert(Para(100) < Para(250));
    assert(Para(250) >= Para(250));

    // Yazdırma: sıfır, tek haneli kuruş, negatif
    assert(metin(Para(1250)) == "12,50 TL");
    assert(metin(3 * Para(5)) == "0,15 TL");
    assert(metin(Para(0)) == "0,00 TL");
    assert(metin(Para(1205)) == "12,05 TL");
    assert(metin(Para(-5)) == "-0,05 TL");
    assert(metin(Para(-1250)) == "-12,50 TL");
}

void testTarih() {
    // Karşılaştırma: önce yıl, sonra ay, sonra gün
    assert((Tarih{2026, 11, 26} > Tarih{2026, 11, 23}));
    assert((Tarih{2025, 12, 1} > Tarih{2025, 1, 2}));
    assert((Tarih{2025, 12, 31} < Tarih{2026, 1, 1}));
    assert((Tarih{2026, 11, 23} == Tarih{2026, 11, 23}));

    // Yazdırma
    assert(metin(Tarih{2026, 11, 23}) == "2026-11-23");
    assert(metin(Tarih{2026, 1, 5}) == "2026-01-05");

    // Geçerlilik: ay sonu ve artık yıl sınırları
    assert((Tarih{2026, 2, 28}.gecerliMi()));
    assert(!(Tarih{2026, 2, 29}.gecerliMi()));
    assert((Tarih{2028, 2, 29}.gecerliMi()));
    assert(!(Tarih{2100, 2, 29}.gecerliMi()));
    assert(!(Tarih{2026, 4, 31}.gecerliMi()));
    assert(!(Tarih{2026, 13, 1}.gecerliMi()));
    assert(!(Tarih{2026, 0, 1}.gecerliMi()));
    assert(!(Tarih{2026, 1, 257}.gecerliMi()));

    // Okuma
    Tarih t;
    std::istringstream dogru("2026 11 23");
    assert(dogru >> t);
    assert((t == Tarih{2026, 11, 23}));

    // Hatalı girişte akış hata verir, eski değer korunur
    for (const char* giris : {"2026 2 30", "2026 abc 1", "2026 11", ""}) {
        std::istringstream hatali(giris);
        assert(!(hatali >> t));
        assert((t == Tarih{2026, 11, 23}));
    }
}

void testUrun() {
    static_assert(std::is_abstract_v<Urun>);
    static_assert(std::has_virtual_destructor_v<Urun>);

    const Tarih bugun{2026, 11, 23};

    // Üç tür, tek koleksiyon: doğru davranış taban işaretçisi üzerinden seçilir
    std::vector<std::unique_ptr<Urun>> urunler;
    urunler.push_back(std::make_unique<GidaUrunu>("8690001", "Süt 1 L", Para(3250), 12, 5,
                                                  Tarih{2026, 11, 26}));
    urunler.push_back(
        std::make_unique<ElektronikUrun>("8690042", "AA Pil (4'lü)", Para(8990), 3, 5, 24));
    urunler.push_back(
        std::make_unique<TemizlikUrunu>("8690077", "Bulaşık Det.", Para(7400), 20, 5));

    assert(urunler[0]->kategori() == "Gıda");
    assert(urunler[1]->kategori() == "Elektronik");
    assert(urunler[2]->kategori() == "Temizlik");
    assert(urunler[0]->kdvYuzde() == 10);
    assert(urunler[1]->kdvYuzde() == 20);
    assert(urunler[2]->kdvYuzde() == 20);
    for (const auto& u : urunler) {
        assert(u->satilabilirMi(bugun));
    }

    // Ortak alanlar
    assert(urunler[1]->barkod() == "8690042");
    assert(urunler[1]->ad() == "AA Pil (4'lü)");
    assert(urunler[1]->fiyat() == Para(8990));
    assert(urunler[1]->stok() == 3);
    assert(urunler[1]->kritikEsik() == 5);

    // SKT sınırı: dün bitti, bugün bitiyor
    const GidaUrunu bozuk("1", "Süt", Para(3250), 12, 5, Tarih{2026, 11, 22});
    const GidaUrunu sonGun("2", "Süt", Para(3250), 12, 5, bugun);
    const Urun& taban = bozuk;
    assert(!taban.satilabilirMi(bugun));
    assert(sonGun.satilabilirMi(bugun));
    assert(sonGun.skt() == bugun);

    // Stok sıfırsa hiçbir tür satılamaz
    assert(!GidaUrunu("3", "Süt", Para(3250), 0, 5, Tarih{2027, 1, 1}).satilabilirMi(bugun));
    const ElektronikUrun pil("4", "Pil", Para(8990), 0, 5, 24);
    assert(!pil.satilabilirMi(bugun));
    assert(pil.garantiAy() == 24);
    assert(!TemizlikUrunu("5", "Sabun", Para(2000), 0, 5).satilabilirMi(bugun));
}

int main() {
    testPara();
    testTarih();
    testUrun();
    std::cout << "Tüm testler geçti\n";
}
