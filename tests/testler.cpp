#include "para.hpp"
#include "tarih.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

using depo::Para;
using depo::Tarih;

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

int main() {
    testPara();
    testTarih();
    std::cout << "Tüm testler geçti\n";
}
