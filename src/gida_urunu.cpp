#include "gida_urunu.hpp"

#include <sstream>
#include <utility>

namespace depo {

GidaUrunu::GidaUrunu(std::string barkod, std::string ad, Para fiyat, int stok,
                     int kritikEsik, Tarih skt)
    : Urun(std::move(barkod), std::move(ad), fiyat, stok, kritikEsik), skt_(skt) {}

std::string GidaUrunu::kategori() const { return "Gıda"; }

int GidaUrunu::kdvYuzde() const { return 10; }

bool GidaUrunu::satilabilirMi(const Tarih& bugun) const {
    return Urun::satilabilirMi(bugun) && bugun <= skt_;  // son gün hâlâ satılabilir
}

std::string GidaUrunu::detay() const {
    std::ostringstream os;
    os << "SKT " << skt_;
    return os.str();
}

bool GidaUrunu::gecerliMi() const { return Urun::gecerliMi() && skt_.gecerliMi(); }

}  // namespace depo
