#pragma once

#include "hash_tablosu.hpp"
#include "kuyruk.hpp"
#include "para.hpp"
#include "siparis.hpp"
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

    // Üç örnek ürün ekler ve eklenen sayısını döner; barkodu zaten kayıtlı olanı atlar.
    // Sütün SKT'si bugun'e göre ayarlanır ki örnek her gün aynı raporu versin.
    int ornekVeriEkle(const Tarih& bugun);

    // Hash tablosundan, ortalama O(1). Bulamazsa nullptr döner.
    Urun* bul(const std::string& barkod);
    const Urun* bul(const std::string& barkod) const;

    // Olmazsa UrunBulunamadi, YetersizStok ya da GecersizMiktar fırlatır. Güçlü garanti:
    // hata olursa (bellek bitse bile) stok, geçmiş ve siparişler hiç değişmemiş olur.
    void stokGiris(const std::string& barkod, int miktar);
    void stokCikis(const std::string& barkod, int miktar);

    // Son hareketin tersini uygular ve onu geçmişten siler. Geçmiş boşsa false döner.
    bool geriAl();
    const Yigin<StokHareketi>& gecmis() const { return gecmis_; }  // en yeniden en eskiye

    // Siparişi bekletir. Ürün yoksa UrunBulunamadi, miktar 1..Urun::enCokStok değilse
    // GecersizMiktar fırlatır.
    void siparisVer(const std::string& barkod, int miktar);
    // Öndeki siparişi stoğa ekler; bu giriş geçmişe de yazılır. Bekleyen yoksa false döner.
    // Stok sınırı aşılacaksa GecersizMiktar fırlatır, sipariş kuyrukta kalır.
    bool siparisTeslimAl();
    const Kuyruk<Siparis>& bekleyenSiparisler() const { return siparisler_; }

    std::vector<const Urun*> urunler() const;     // ekleme sırasıyla
    std::vector<const Urun*> katalog() const;     // ada göre alfabetik
    std::vector<const Urun*> kritikStok() const;  // stoğu eşiğin altında olanlar
    // Kritik ürünler, stoğu eşiğin en çok altına düşen önce; eşitlikte barkod sırası.
    std::vector<const Urun*> acilSiparisler() const;
    // Stokta olup SKT'sine 0..gun gün kalanlar; tarihi geçmiş olanlar girmez.
    // bugun geçersiz bir tarihse liste boş döner.
    std::vector<const Urun*> sktYaklasanlar(const Tarih& bugun, int gun) const;
    std::vector<const Urun*> degereGore() const;  // stok değeri en yüksek olan önce
    Para toplamDeger() const;  // KDV hariç

private:
    void hareketUygula(const std::string& barkod, int fark);

    std::vector<std::unique_ptr<Urun>> urunler_;
    HashTablosu<std::string, Urun*> barkodTablosu_;  // gözlemci; sahip yine urunler_
    Yigin<StokHareketi> gecmis_;
    Kuyruk<Siparis> siparisler_;
};

}  // namespace depo
