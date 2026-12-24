#include "para.hpp"

#include <ostream>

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

}  // namespace depo
