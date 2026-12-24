#pragma once

#include <cassert>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace depo {

// İkili öbek (öncelik kuyruğu). Tepede, once(a, b)'ye göre herkesten önce gelen durur.
// Ağaç dizide saklanır: i'nin çocukları 2i+1 ve 2i+2, ebeveyni (i-1)/2.
template <typename T, typename Once = std::less<T>>
class Obek {
public:
    explicit Obek(Once once = {}) : once_(std::move(once)) {}

    void ekle(T deger) {
        dizi_.push_back(std::move(deger));
        std::size_t i = dizi_.size() - 1;
        while (i > 0 && once_(dizi_[i], dizi_[(i - 1) / 2])) {  // yukarı çıkar
            std::swap(dizi_[i], dizi_[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    // Tepedekini çıkarır; boş öbekte bir şey yapmaz.
    void cikar() {
        if (bosMu()) return;
        std::swap(dizi_.front(), dizi_.back());
        dizi_.pop_back();
        std::size_t i = 0;
        while (true) {  // yeni tepeyi yerine indir
            std::size_t ilk = i;
            for (std::size_t cocuk = 2 * i + 1; cocuk <= 2 * i + 2; ++cocuk) {
                if (cocuk < dizi_.size() && once_(dizi_[cocuk], dizi_[ilk])) ilk = cocuk;
            }
            if (ilk == i) return;
            std::swap(dizi_[i], dizi_[ilk]);
            i = ilk;
        }
    }

    // Öbek boş olmamalı.
    const T& tepe() const {
        assert(!bosMu());
        return dizi_.front();
    }

    bool bosMu() const { return dizi_.empty(); }
    std::size_t boyut() const { return dizi_.size(); }

private:
    std::vector<T> dizi_;
    Once once_;
};

}  // namespace depo
