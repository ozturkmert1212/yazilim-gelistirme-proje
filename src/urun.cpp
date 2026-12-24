#include "urun.hpp"

#include <utility>

namespace depo {

namespace {

bool yaziVarMi(const std::string& s) {
    return s.find_first_not_of(" \t\r\n") != std::string::npos;
}

}  // namespace

Urun::Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik)
    : barkod_(std::move(barkod)),
      ad_(std::move(ad)),
      fiyat_(fiyat),
      stok_(stok),
      kritikEsik_(kritikEsik) {}

bool Urun::satilabilirMi(const Tarih&) const { return stok_ > 0; }

bool Urun::gecerliMi() const {
    return yaziVarMi(barkod_) && yaziVarMi(ad_) && fiyat_ >= Para(0) &&
           fiyat_ <= Para(enYuksekFiyatKurus) && stok_ >= 0 && stok_ <= enCokStok &&
           kritikEsik_ >= 0 && kritikEsik_ <= enCokStok;
}

bool Urun::stokDegistir(int fark) {
    const long long yeni = static_cast<long long>(stok_) + fark;  // int taşmasını önler
    if (yeni < 0 || yeni > enCokStok) return false;
    stok_ = static_cast<int>(yeni);
    return true;
}

}  // namespace depo
