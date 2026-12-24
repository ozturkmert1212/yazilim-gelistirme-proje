#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <utility>

namespace depo {

// Son giren ilk çıkar (LIFO). Tepeden başlayan, tek yönlü bağlı düğümler.
template <typename T>
class Yigin {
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

    Yigin() = default;
    Yigin(const Yigin&) = delete;
    Yigin& operator=(const Yigin&) = delete;
    // Düğümler tek tek bırakılır; varsayılan yıkıcı uzun zincirde özyineleyip
    // çağrı yığınını taşırırdı.
    ~Yigin() {
        while (!bosMu()) cikar();
    }

    void ekle(T deger) {
        tepe_ = std::unique_ptr<Dugum>(new Dugum{std::move(deger), std::move(tepe_)});
        ++boyut_;
    }

    // Boş yığında bir şey yapmaz.
    void cikar() {
        if (bosMu()) return;
        tepe_ = std::move(tepe_->sonraki);
        --boyut_;
    }

    // Yığın boş olmamalı.
    const T& tepe() const {
        assert(!bosMu());
        return tepe_->deger;
    }

    bool bosMu() const { return tepe_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    const_iterator begin() const { return const_iterator(tepe_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum> tepe_;
    std::size_t boyut_ = 0;
};

}  // namespace depo
