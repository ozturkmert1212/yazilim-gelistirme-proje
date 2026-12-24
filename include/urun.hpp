#pragma once

#include "para.hpp"
#include "tarih.hpp"

#include <string>

namespace depo {

// Tüm ürün türlerinin soyut tabanı; tek başına nesnesi oluşturulamaz.
class Urun {
public:
    Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik);
    virtual ~Urun() = default;

    virtual std::string kategori() const = 0;
    virtual int kdvYuzde() const = 0;
    virtual bool satilabilirMi(const Tarih& bugun) const;  // taban kural: stokta var mı?

    const std::string& barkod() const { return barkod_; }
    const std::string& ad() const { return ad_; }
    Para fiyat() const { return fiyat_; }
    int stok() const { return stok_; }
    int kritikEsik() const { return kritikEsik_; }

private:
    std::string barkod_;
    std::string ad_;
    Para fiyat_;
    int stok_;
    int kritikEsik_;
};

}  // namespace depo
