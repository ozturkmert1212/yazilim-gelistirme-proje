#pragma once

#include <compare>
#include <iosfwd>
#include <optional>
#include <string>

namespace depo {

// Tutarı kuruş cinsinden tamsayı saklar; double'ın yuvarlama hatası oluşmaz.
class Para {
public:
    explicit Para(long long kurus = 0) : kurus_(kurus) {}

    long long kurus() const { return kurus_; }

    Para operator+(const Para& sag) const { return Para(kurus_ + sag.kurus_); }
    Para operator-(const Para& sag) const { return Para(kurus_ - sag.kurus_); }
    Para operator*(int adet) const { return Para(kurus_ * adet); }
    Para& operator+=(const Para& sag) {
        kurus_ += sag.kurus_;
        return *this;
    }

    bool operator==(const Para&) const = default;
    auto operator<=>(const Para&) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Para& p);

private:
    long long kurus_;
};

Para operator*(int adet, const Para& p);  // 3 * p için

// "12", "12,5" ve "12,50" (ya da noktalı) biçimlerini okur; başka her şeyde boş döner.
std::optional<Para> paraOku(const std::string& metin);

}  // namespace depo
