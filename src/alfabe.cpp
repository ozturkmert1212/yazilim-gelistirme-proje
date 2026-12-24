#include "alfabe.hpp"

#include <cstddef>

namespace depo {

namespace {

// Harfin sırası: ASCII harfler ikişer aralıklı, Türkçe harfler aralarda.
// Şapkalı harfler şapkasızıyla aynı sırada.
struct TurkceHarf {
    const char* utf8;
    int sira;
};

constexpr TurkceHarf turkceHarfler[] = {
    {"ç", 2 * 'c' + 1}, {"Ç", 2 * 'c' + 1}, {"ğ", 2 * 'g' + 1}, {"Ğ", 2 * 'g' + 1},
    {"ı", 2 * 'i' - 1}, {"I", 2 * 'i' - 1}, {"İ", 2 * 'i'},     {"ö", 2 * 'o' + 1},
    {"Ö", 2 * 'o' + 1}, {"ş", 2 * 's' + 1}, {"Ş", 2 * 's' + 1}, {"ü", 2 * 'u' + 1},
    {"Ü", 2 * 'u' + 1}, {"â", 2 * 'a'},     {"Â", 2 * 'a'},     {"î", 2 * 'i'},
    {"Î", 2 * 'i'},     {"û", 2 * 'u'},     {"Û", 2 * 'u'},
};

}  // namespace

std::vector<int> siraAnahtari(const std::string& metin) {
    std::vector<int> anahtar;
    std::size_t i = 0;
    while (i < metin.size()) {
        const TurkceHarf* bulunan = nullptr;
        for (const TurkceHarf& h : turkceHarfler) {
            if (metin.compare(i, std::string(h.utf8).size(), h.utf8) == 0) bulunan = &h;
        }
        if (bulunan != nullptr) {
            anahtar.push_back(bulunan->sira);
            i += std::string(bulunan->utf8).size();
        } else {
            int c = static_cast<unsigned char>(metin[i]);
            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
            anahtar.push_back(2 * c);
            ++i;
        }
    }
    return anahtar;
}

}  // namespace depo
