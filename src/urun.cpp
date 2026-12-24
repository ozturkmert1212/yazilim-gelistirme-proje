#include "urun.hpp"

#include <utility>

namespace depo {

Urun::Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik)
    : barkod_(std::move(barkod)),
      ad_(std::move(ad)),
      fiyat_(fiyat),
      stok_(stok),
      kritikEsik_(kritikEsik) {}

bool Urun::satilabilirMi(const Tarih&) const { return stok_ > 0; }

}  // namespace depo
