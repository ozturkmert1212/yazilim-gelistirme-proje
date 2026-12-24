#pragma once

#include <stdexcept>
#include <string>

namespace depo {

// Depo işlemlerinin ortak hata tabanı; what() kullanıcıya gösterilecek metindir.
class DepoHatasi : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class UrunBulunamadi : public DepoHatasi {
public:
    explicit UrunBulunamadi(const std::string& barkod)
        : DepoHatasi("Bu barkodla kayıtlı ürün yok: " + barkod) {}
};

class YetersizStok : public DepoHatasi {
public:
    YetersizStok(const std::string& ad, int stok)
        : DepoHatasi("Yetersiz stok: " + ad + " için en çok " + std::to_string(stok) +
                     " adet çıkılabilir.") {}
};

// Miktar pozitif değil ya da Urun::enCokStok aşılıyor.
class GecersizMiktar : public DepoHatasi {
public:
    using DepoHatasi::DepoHatasi;
};

}  // namespace depo
