#pragma once

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace depo {

// Ayrık zincirleme: aynı kovaya düşen kayıtlar o kovanın listesinde durur.
// Kayıt sayısı kova sayısını geçmediği için arama ortalama O(1).
template <typename Anahtar, typename Deger>
class HashTablosu {
public:
    // Anahtar zaten varsa eklemez, false döner.
    bool ekle(const Anahtar& anahtar, const Deger& deger) {
        if (bul(anahtar) != nullptr) return false;
        if (boyut_ == kovalar_.size()) buyut();
        kovalar_[kovaNo(anahtar, kovalar_.size())].push_back({anahtar, deger});
        ++boyut_;
        return true;
    }

    // Bulamazsa nullptr döner. Sonraki ekle() işaretçiyi geçersiz kılabilir.
    const Deger* bul(const Anahtar& anahtar) const {
        for (const Kayit& k : kovalar_[kovaNo(anahtar, kovalar_.size())]) {
            if (k.anahtar == anahtar) return &k.deger;
        }
        return nullptr;
    }

    std::size_t boyut() const { return boyut_; }

private:
    struct Kayit {
        Anahtar anahtar;
        Deger deger;
    };
    using Kovalar = std::vector<std::vector<Kayit>>;

    static std::size_t kovaNo(const Anahtar& anahtar, std::size_t kovaSayisi) {
        return std::hash<Anahtar>{}(anahtar) % kovaSayisi;
    }

    // Kova sayısı değişince her kaydın yeri yeniden hesaplanır. Kayıtlar taşınmaz,
    // kopyalanır: yarıda bellek biterse eski tablo sağlam kalır.
    void buyut() {
        Kovalar yeni(kovalar_.size() * 2);
        for (const auto& kova : kovalar_) {
            for (const Kayit& k : kova) yeni[kovaNo(k.anahtar, yeni.size())].push_back(k);
        }
        kovalar_ = std::move(yeni);
    }

    Kovalar kovalar_ = Kovalar(8);
    std::size_t boyut_ = 0;
};

}  // namespace depo
