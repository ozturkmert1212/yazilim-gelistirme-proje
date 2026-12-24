#pragma once

#include "urun.hpp"

namespace depo {

class ElektronikUrun : public Urun {
public:
    ElektronikUrun(std::string barkod, std::string ad, Para fiyat, int stok,
                   int kritikEsik, int garantiAy);

    std::string kategori() const override;
    int kdvYuzde() const override;
    std::string detay() const override;
    bool gecerliMi() const override;

    int garantiAy() const { return garantiAy_; }

private:
    int garantiAy_;
};

}  // namespace depo
