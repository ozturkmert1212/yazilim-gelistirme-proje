#pragma once

#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace depo {

// Düğümün solunda ondan önce gelenler, sağında diğerleri durur; iç sıra gezinme sıralı verir.
// shortcut: dengelenmez, sıralı eklemede O(n) derinleşir; birkaç binden çok ürün olursa dengeli ağaca geç.
template <typename T, typename Once = std::less<T>>
class IkiliAramaAgaci {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;
    };

public:
    explicit IkiliAramaAgaci(Once once = {}) : once_(std::move(once)) {}
    IkiliAramaAgaci(const IkiliAramaAgaci&) = delete;
    IkiliAramaAgaci& operator=(const IkiliAramaAgaci&) = delete;
    // Varsayılan yıkıcı derin ağaçta özyineleyip çağrı yığınını taşırırdı. Sol çocuk
    // yukarı döndürülür; solu kalmayan kök silinip sağına geçilir.
    ~IkiliAramaAgaci() {
        while (kok_ != nullptr) {
            if (kok_->sol != nullptr) {
                auto sol = std::move(kok_->sol);
                kok_->sol = std::move(sol->sag);
                sol->sag = std::move(kok_);
                kok_ = std::move(sol);
            } else {
                kok_ = std::move(kok_->sag);
            }
        }
    }

    // Eşitler sağa gider: ekleme sıraları korunur.
    void ekle(T deger) {
        std::unique_ptr<Dugum>* yer = &kok_;
        while (*yer != nullptr) {
            yer = once_(deger, (*yer)->deger) ? &(*yer)->sol : &(*yer)->sag;
        }
        *yer = std::unique_ptr<Dugum>(new Dugum{std::move(deger), nullptr, nullptr});
    }

    // Sol alt ağaç, düğüm, sağ alt ağaç: her değer için islem(deger) çağrılır.
    template <typename Islem>
    void icSiraGez(Islem islem) const {
        std::vector<const Dugum*> bekleyen;  // özyineleme yerine
        const Dugum* dugum = kok_.get();
        while (dugum != nullptr || !bekleyen.empty()) {
            for (; dugum != nullptr; dugum = dugum->sol.get()) bekleyen.push_back(dugum);
            dugum = bekleyen.back();
            bekleyen.pop_back();
            islem(dugum->deger);
            dugum = dugum->sag.get();
        }
    }

private:
    std::unique_ptr<Dugum> kok_;
    Once once_;
};

}  // namespace depo
