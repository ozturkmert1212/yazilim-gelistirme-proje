#include "para.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

using depo::Para;

std::string metin(const Para& p) {
    std::ostringstream os;
    os << p;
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

int main() {
    testPara();
    std::cout << "Tüm testler geçti\n";
}
