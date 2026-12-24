#include "urun.hpp"

#include <algorithm>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

namespace depo {

namespace {

bool yaziVarMi(const std::string& s) {
    return s.find_first_not_of(" \t\r\n") != std::string::npos;
}

// Metni boşlukla genişliğe tamamlar; sığmasa da sonraki sütuna yapışmasın diye en az bir
// boşluk bırakır. std::setw bayt saydığı için "ı", "ş" gibi iki baytlık
// harflerde sütunlar kayardı; burada UTF-8 devam baytları sayılmaz.
std::string doldur(std::string s, std::ptrdiff_t genislik) {
    const auto harf = std::count_if(s.begin(), s.end(), [](char c) {
        return (static_cast<unsigned char>(c) & 0xC0) != 0x80;
    });
    s.append(static_cast<std::size_t>(std::max<std::ptrdiff_t>(genislik - harf, 1)), ' ');
    return s;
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

std::ostream& operator<<(std::ostream& os, const Urun& u) {
    std::ostringstream fiyat;
    fiyat << u.fiyat();
    os << doldur("[" + u.kategori() + "]", 13) << doldur(u.barkod(), 14) << doldur(u.ad(), 20)
       << std::setw(13) << fiyat.str() << "  stok " << std::setw(4) << u.stok() << "  KDV %"
       << u.kdvYuzde();
    const std::string detay = u.detay();
    if (!detay.empty()) os << " (" << detay << ")";
    return os;
}

}  // namespace depo
