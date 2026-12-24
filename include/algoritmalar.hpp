#pragma once

#include <cstddef>
#include <utility>
#include <vector>

namespace depo {

// Koşulu sağlayanları sırasını bozmadan yeni bir listeye kopyalar.
template <typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& liste, Kosul kosul) {
    std::vector<T> sonuc;
    for (const T& x : liste) {
        if (kosul(x)) sonuc.push_back(x);
    }
    return sonuc;
}

// baslangic + deger(x1) + deger(x2) + ...
template <typename T, typename Toplam, typename Deger>
Toplam topla(const std::vector<T>& liste, Toplam baslangic, Deger deger) {
    for (const T& x : liste) baslangic += deger(x);
    return baslangic;
}

// Araya sokmalı sıralama; eşitlerin sırası korunur.
// shortcut: O(n^2), birkaç binden çok kayıt sıralanacaksa birleştirmeli sıralamaya geç.
template <typename T, typename Once>
void sirala(std::vector<T>& liste, Once once) {
    for (std::size_t i = 1; i < liste.size(); ++i) {
        for (std::size_t j = i; j > 0 && once(liste[j], liste[j - 1]); --j) {
            std::swap(liste[j], liste[j - 1]);
        }
    }
}

}  // namespace depo
