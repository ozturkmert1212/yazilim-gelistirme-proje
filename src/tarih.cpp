#include "tarih.hpp"

#include <chrono>
#include <istream>
#include <ostream>

namespace depo {

namespace {

std::chrono::year_month_day takvim(const Tarih& t) {
    return {std::chrono::year(t.yil), std::chrono::month(static_cast<unsigned>(t.ay)),
            std::chrono::day(static_cast<unsigned>(t.gun))};
}

Tarih tariheCevir(std::chrono::sys_days gun) {
    const std::chrono::year_month_day ymd(gun);
    return {static_cast<int>(ymd.year()), static_cast<int>(static_cast<unsigned>(ymd.month())),
            static_cast<int>(static_cast<unsigned>(ymd.day()))};
}

}  // namespace

bool Tarih::gecerliMi() const {
    // chrono tipleri dar aralıklıdır; dönüştürmeden önce sınırları denetle.
    if (yil < 1 || yil > 9999 || ay < 1 || ay > 12 || gun < 1 || gun > 31) {
        return false;
    }
    // ok() ayın gün sayısını ve artık yılı bilir.
    return takvim(*this).ok();
}

int gunFarki(const Tarih& a, const Tarih& b) {
    const auto fark = std::chrono::sys_days(takvim(b)) - std::chrono::sys_days(takvim(a));
    return static_cast<int>(fark.count());
}

Tarih gunEkle(const Tarih& t, int gun) {
    return tariheCevir(std::chrono::sys_days(takvim(t)) + std::chrono::days(gun));
}

Tarih bugununTarihi() {
    // shortcut: saat dilimi sabit UTC+3, Türkiye dışında kullanılacaksa değiştir.
    const auto simdi = std::chrono::system_clock::now() + std::chrono::hours(3);
    return tariheCevir(std::chrono::floor<std::chrono::days>(simdi));
}

std::ostream& operator<<(std::ostream& os, const Tarih& t) {
    return os << t.yil << (t.ay < 10 ? "-0" : "-") << t.ay
              << (t.gun < 10 ? "-0" : "-") << t.gun;
}

std::istream& operator>>(std::istream& is, Tarih& t) {
    Tarih okunan;
    if (is >> okunan.yil >> okunan.ay >> okunan.gun) {
        if (okunan.gecerliMi()) {
            t = okunan;
        } else {
            is.setstate(std::ios::failbit);
        }
    }
    return is;
}

}  // namespace depo
