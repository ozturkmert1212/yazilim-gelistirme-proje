#pragma once

#include "para.hpp"
#include "stok_hareketi.hpp"
#include "tarih.hpp"
#include "urun.hpp"
#include "yigin.hpp"

#include <memory>
#include <string>
#include <vector>

namespace depo {

// Ürünlerin tek sahibi. Dışarı verilen Urun* yalnız gözlemcidir, silinmez.
class Depo {
public:
    Depo() = default;
    Depo(const Depo&) = delete;  // bir deponun kopyası olmaz
    Depo& operator=(const Depo&) = delete;

    // Geçersiz ürünü ve kayıtlı barkodu reddeder.
    bool ekle(std::unique_ptr<Urun> urun);

    // Bulamazsa nullptr döner.
    Urun* bul(const std::string& barkod);
    const Urun* bul(const std::string& barkod) const;

    // Ürün yoksa, miktar pozitif değilse, stok yetmiyorsa ya da Urun::enCokStok aşılacaksa
    // false döner; stok ve geçmiş değişmez.
    bool stokGiris(const std::string& barkod, int miktar);
    bool stokCikis(const std::string& barkod, int miktar);

    // Son hareketin tersini uygular ve onu geçmişten siler. Geçmiş boşsa false döner.
    bool geriAl();
    const Yigin<StokHareketi>& gecmis() const { return gecmis_; }  // en yeniden en eskiye

    std::vector<const Urun*> kritikStok() const;  // stoğu eşiğin altında olanlar
    // Stokta olup SKT'sine 0..gun gün kalanlar; tarihi geçmiş olanlar girmez.
    // bugun geçersiz bir tarihse liste boş döner.
    std::vector<const Urun*> sktYaklasanlar(const Tarih& bugun, int gun) const;
    Para toplamDeger() const;  // KDV hariç

private:
    bool hareketUygula(const std::string& barkod, int fark);

    std::vector<std::unique_ptr<Urun>> urunler_;
    Yigin<StokHareketi> gecmis_;
};

}  // namespace depo
