#pragma once

#include <string>

namespace depo {

struct StokHareketi {
    std::string barkod;
    int miktar = 0;  // giriş pozitif, çıkış negatif
};

}  // namespace depo
