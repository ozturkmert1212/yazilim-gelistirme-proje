#include "elektronik_urun.hpp"

#include <utility>

namespace depo {

ElektronikUrun::ElektronikUrun(std::string barkod, std::string ad, Para fiyat, int stok,
                               int kritikEsik, int garantiAy)
    : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik),
      garantiAy_(garantiAy) {}

std::string ElektronikUrun::kategori() const { return "Elektronik"; }

int ElektronikUrun::kdvYuzde() const { return 20; }

std::string ElektronikUrun::detay() const {
    return "garanti " + std::to_string(garantiAy_) + " ay";
}

bool ElektronikUrun::gecerliMi() const { return Urun::gecerliMi() && garantiAy_ >= 0; }

}  // namespace depo
