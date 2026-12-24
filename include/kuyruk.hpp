#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <utility>

namespace depo {

// İlk giren ilk çıkar (FIFO). Arkaya ekleme ve önden çıkarma O(1).
template <typename T>
class Kuyruk {
    // const_iterator bildirimi kullandığı için önce gelmeli.
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum) : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }
        const_iterator& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }
        bool operator!=(const const_iterator& diger) const { return dugum_ != diger.dugum_; }

    private:
        const Dugum* dugum_;  // gözlemci, sahiplik almaz
    };

    Kuyruk() = default;
    Kuyruk(const Kuyruk&) = delete;
    Kuyruk& operator=(const Kuyruk&) = delete;
    // Düğümler tek tek bırakılır; varsayılan yıkıcı uzun zincirde özyineleyip
    // çağrı yığınını taşırırdı.
    ~Kuyruk() {
        while (!bosMu()) cikar();
    }

    void ekle(T deger) {
        auto yeni = std::unique_ptr<Dugum>(new Dugum{std::move(deger), nullptr});
        Dugum* ham = yeni.get();  // taşımadan önce al: taşınan unique_ptr boşalır
        if (bosMu()) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    // Öndekini çıkarır; boş kuyrukta bir şey yapmaz.
    void cikar() {
        if (bosMu()) return;
        bas_ = std::move(bas_->sonraki);
        if (bosMu()) son_ = nullptr;  // silinen düğümü göstermesin
        --boyut_;
    }

    // Kuyruk boş olmamalı.
    const T& on() const {
        assert(!bosMu());
        return bas_->deger;
    }

    bool bosMu() const { return bas_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;  // gözlemci; sahibi bir önceki düğüm ya da bas_
    std::size_t boyut_ = 0;
};

}  // namespace depo
