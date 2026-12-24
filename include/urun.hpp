#pragma once

#include "para.hpp"
#include "tarih.hpp"

#include <iosfwd>
#include <optional>
#include <string>

namespace depo {

// Tüm ürün türlerinin soyut tabanı; tek başına nesnesi oluşturulamaz.
class Urun {
public:
    // Üst sınırlar, fiyat * stok toplamının long long'u taşırmasını önler.
    static constexpr long long enYuksekFiyatKurus = 100'000'000;  // 1.000.000 TL
    static constexpr int enCokStok = 1'000'000;

    Urun(std::string barkod, std::string ad, Para fiyat, int stok, int kritikEsik);
    virtual ~Urun() = default;

    virtual std::string kategori() const = 0;
    virtual int kdvYuzde() const = 0;
    virtual bool satilabilirMi(const Tarih& bugun) const;  // taban kural: stokta var mı?
    virtual std::optional<Tarih> skt() const { return std::nullopt; }  // yalnız SKT'li türler
    virtual std::string detay() const { return ""; }  // listede parantez içinde yazılır
    virtual bool gecerliMi() const;  // alanlar anlamlı mı? (ad dolu, stok negatif değil...)

    const std::string& barkod() const { return barkod_; }
    const std::string& ad() const { return ad_; }
    Para fiyat() const { return fiyat_; }
    int stok() const { return stok_; }
    int kritikEsik() const { return kritikEsik_; }
    Para stokDegeri() const { return fiyat_ * stok_; }  // KDV hariç

private:
    friend class Depo;  // stok yalnız Depo üzerinden değişir

    // Stoğu fark kadar değiştirir; sonuç negatif olacak ya da enCokStok'u aşacaksa reddeder.
    bool stokDegistir(int fark);

    std::string barkod_;
    std::string ad_;
    Para fiyat_;
    int stok_;
    int kritikEsik_;
};

std::ostream& operator<<(std::ostream& os, const Urun& u);  // tek satırlık liste görünümü

}  // namespace depo
