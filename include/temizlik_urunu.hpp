#pragma once

#include "urun.hpp"

namespace depo {

class TemizlikUrunu : public Urun {
public:
    using Urun::Urun;  // ek alanı yok, tabanın kurucusu yeterli

    std::string kategori() const override;
    int kdvYuzde() const override;
};

}  // namespace depo
