#include "para.hpp"

#include <ostream>
#include <string>

namespace depo {

Para operator*(int adet, const Para& p) { return p * adet; }

std::ostream& operator<<(std::ostream& os, const Para& p) {
    // İşaret ayrı yazılır: -5 / 100 == 0 olduğundan eksi işareti kaybolurdu.
    const bool negatif = p.kurus_ < 0;
    const long long mutlak = negatif ? -p.kurus_ : p.kurus_;
    const long long kurus = mutlak % 100;
    return os << (negatif ? "-" : "") << mutlak / 100 << ','
              << (kurus < 10 ? "0" : "") << kurus << " TL";
}

std::optional<Para> paraOku(const std::string& metin) {
    const auto yalnizRakam = [](const std::string& s) {
        return s.find_first_not_of("0123456789") == std::string::npos;
    };
    const auto ayrac = metin.find_first_of(",.");
    const std::string lira = metin.substr(0, ayrac);
    std::string kurus;
    if (ayrac != std::string::npos) {
        kurus = metin.substr(ayrac + 1);
        // "1.250" gibi binlik ayracı da burada elenir: yanlış tutar okumaktansa reddet.
        if (kurus.empty() || kurus.size() > 2 || !yalnizRakam(kurus)) return std::nullopt;
    }
    // 15 hane long long'a rahat sığar.
    if (lira.empty() || lira.size() > 15 || !yalnizRakam(lira)) return std::nullopt;
    kurus.resize(2, '0');  // "12,5" -> 12,50
    return Para(std::stoll(lira + kurus));
}

}  // namespace depo
