#pragma once

#include <compare>
#include <iosfwd>

namespace depo {

struct Tarih {
    // Alan sırası önemli: varsayılan <=> önce yılı, sonra ayı, sonra günü karşılaştırır.
    int yil = 2026;
    int ay = 1;
    int gun = 1;

    auto operator<=>(const Tarih&) const = default;

    bool gecerliMi() const;  // takvimde böyle bir gün var mı?
};

std::ostream& operator<<(std::ostream& os, const Tarih& t);  // 2026-11-23

// "2026 11 23" biçimini okur. Geçersiz tarihte akış hata durumuna geçer, t değişmez.
std::istream& operator>>(std::istream& is, Tarih& t);

// a'dan b'ye kaç gün var? b daha önceyse negatif. İkisi de geçerli tarih olmalı.
int gunFarki(const Tarih& a, const Tarih& b);

Tarih gunEkle(const Tarih& t, int gun);
Tarih bugununTarihi();  // sistem saatinden, Türkiye saatiyle

}  // namespace depo
