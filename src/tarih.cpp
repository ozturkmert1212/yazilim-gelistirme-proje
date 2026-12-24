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
