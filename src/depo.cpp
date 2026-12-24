#include "depo.hpp"

#include <utility>

namespace depo {

bool Depo::ekle(std::unique_ptr<Urun> urun) {
    if (urun == nullptr || !urun->gecerliMi() || bul(urun->barkod()) != nullptr) {
        return false;
    }
    urunler_.push_back(std::move(urun));
    return true;
}

Urun* Depo::bul(const std::string& barkod) {
    for (const auto& u : urunler_) {
        if (u->barkod() == barkod) return u.get();
    }
    return nullptr;
}

const Urun* Depo::bul(const std::string& barkod) const {
    for (const auto& u : urunler_) {
        if (u->barkod() == barkod) return u.get();
    }
    return nullptr;
}

bool Depo::stokGiris(const std::string& barkod, int miktar) {
    Urun* urun = bul(barkod);
    return urun != nullptr && miktar > 0 && urun->stokDegistir(miktar);
}

bool Depo::stokCikis(const std::string& barkod, int miktar) {
    Urun* urun = bul(barkod);
    return urun != nullptr && miktar > 0 && urun->stokDegistir(-miktar);
}

std::vector<const Urun*> Depo::kritikStok() const {
    std::vector<const Urun*> sonuc;
    for (const auto& u : urunler_) {
        if (u->stok() < u->kritikEsik()) sonuc.push_back(u.get());
    }
    return sonuc;
}

std::vector<const Urun*> Depo::sktYaklasanlar(const Tarih& bugun, int gun) const {
    std::vector<const Urun*> sonuc;
    if (!bugun.gecerliMi()) return sonuc;
    for (const auto& u : urunler_) {
        const auto skt = u->skt();
        if (!skt || u->stok() == 0) continue;  // SKT'si olmayan tür ya da rafta yok
        const int kalan = gunFarki(bugun, *skt);
        if (kalan >= 0 && kalan <= gun) sonuc.push_back(u.get());
    }
    return sonuc;
}

Para Depo::toplamDeger() const {
    Para toplam;
    for (const auto& u : urunler_) {
        toplam += u->fiyat() * u->stok();
    }
    return toplam;
}

}  // namespace depo
