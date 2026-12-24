#pragma once

#include "urun.hpp"

namespace depo {

class GidaUrunu : public Urun {
public:
    GidaUrunu(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik,
              Tarih skt);

    std::string kategori() const override;
    int kdvYuzde() const override;
    bool satilabilirMi(const Tarih& bugun) const override;

    const Tarih& skt() const { return skt_; }

private:
    Tarih skt_;  // son kullanma tarihi
};

}  // namespace depo
