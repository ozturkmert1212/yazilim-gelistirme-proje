#include "depo.hpp"

#include "alfabe.hpp"
#include "algoritmalar.hpp"
#include "elektronik_urun.hpp"
#include "gida_urunu.hpp"
#include "hatalar.hpp"
#include "ikili_arama_agaci.hpp"
#include "obek.hpp"
#include "temizlik_urunu.hpp"

#include <utility>

namespace depo {

bool Depo::ekle(std::unique_ptr<Urun> urun) {
    if (urun == nullptr || !urun->gecerliMi() || bul(urun->barkod()) != nullptr) {
        return false;
    }
    Urun* ham = urun.get();
    urunler_.push_back(std::move(urun));
    try {
        barkodTablosu_.ekle(ham->barkod(), ham);
    } catch (...) {  // bellek bitti: ürün listede olup tabloda olmasın
        urunler_.pop_back();
        throw;
    }
    return true;
}

int Depo::ornekVeriEkle(const Tarih& bugun) {
    int eklenen = 0;
    eklenen += ekle(std::make_unique<GidaUrunu>("8690001", "Süt 1 L", Para(3250), 12, 5,
                                                gunEkle(bugun, 3)));
    eklenen += ekle(std::make_unique<ElektronikUrun>("8690042", "AA Pil (4'lü)", Para(8990), 3,
                                                     5, 24));
    eklenen += ekle(std::make_unique<TemizlikUrunu>("8690077", "Bulaşık Det.", Para(7400), 20,
                                                    5));
    return eklenen;
}

Urun* Depo::bul(const std::string& barkod) {
    Urun* const* kayit = barkodTablosu_.bul(barkod);
    return kayit == nullptr ? nullptr : *kayit;
}

const Urun* Depo::bul(const std::string& barkod) const {
    Urun* const* kayit = barkodTablosu_.bul(barkod);
    return kayit == nullptr ? nullptr : *kayit;
}

namespace {

void miktariDenetle(int miktar) {
    if (miktar <= 0) throw GecersizMiktar("Miktar pozitif olmalı.");
}

}  // namespace

void Depo::stokGiris(const std::string& barkod, int miktar) {
    miktariDenetle(miktar);
    hareketUygula(barkod, miktar);
}

void Depo::stokCikis(const std::string& barkod, int miktar) {
    miktariDenetle(miktar);
    hareketUygula(barkod, -miktar);
}

void Depo::hareketUygula(const std::string& barkod, int fark) {
    Urun* urun = bul(barkod);
    if (urun == nullptr) throw UrunBulunamadi(barkod);
    // Önce geçmişe yaz: kayıt için bellek ayrılamazsa stok değişmemiş olur.
    gecmis_.ekle({barkod, fark});
    if (urun->stokDegistir(fark)) return;

    gecmis_.cikar();
    if (fark < 0) throw YetersizStok(urun->ad(), urun->stok());
    throw GecersizMiktar("Stok sınırı aşılıyor: " + urun->ad() + " için en çok " +
                         std::to_string(Urun::enCokStok - urun->stok()) +
                         " adet girilebilir.");
}

bool Depo::geriAl() {
    if (gecmis_.bosMu()) return false;
    const StokHareketi& son = gecmis_.tepe();
    Urun* urun = bul(son.barkod);
    if (urun == nullptr || !urun->stokDegistir(-son.miktar)) return false;
    gecmis_.cikar();
    return true;
}

void Depo::siparisVer(const std::string& barkod, int miktar) {
    miktariDenetle(miktar);
    if (miktar > Urun::enCokStok) {
        throw GecersizMiktar("En çok " + std::to_string(Urun::enCokStok) +
                             " adet sipariş verilebilir.");
    }
    if (bul(barkod) == nullptr) throw UrunBulunamadi(barkod);
    siparisler_.ekle({barkod, miktar});
}

bool Depo::siparisTeslimAl() {
    if (siparisler_.bosMu()) return false;
    const Siparis& siparis = siparisler_.on();
    stokGiris(siparis.barkod, siparis.miktar);  // fırlatırsa sipariş kuyrukta kalır
    siparisler_.cikar();
    return true;
}

std::vector<const Urun*> Depo::urunler() const {
    std::vector<const Urun*> sonuc;
    for (const auto& u : urunler_) {
        sonuc.push_back(u.get());
    }
    return sonuc;
}

std::vector<const Urun*> Depo::katalog() const {
    struct Kayit {
        std::vector<int> anahtar;  // her karşılaştırmada değil, ürün başına bir kez hesaplanır
        const Urun* urun;
    };
    const auto adaGore = [](const Kayit& a, const Kayit& b) { return a.anahtar < b.anahtar; };
    IkiliAramaAgaci<Kayit, decltype(adaGore)> agac(adaGore);
    for (const auto& u : urunler_) agac.ekle({siraAnahtari(u->ad()), u.get()});

    std::vector<const Urun*> sonuc;
    agac.icSiraGez([&sonuc](const Kayit& k) { sonuc.push_back(k.urun); });
    return sonuc;
}

std::vector<const Urun*> Depo::kritikStok() const {
    return filtrele(urunler(), [](const Urun* u) { return u->stok() < u->kritikEsik(); });
}

std::vector<const Urun*> Depo::acilSiparisler() const {
    const auto dahaAcil = [](const Urun* a, const Urun* b) {
        const int eksikA = a->kritikEsik() - a->stok();
        const int eksikB = b->kritikEsik() - b->stok();
        return eksikA != eksikB ? eksikA > eksikB : a->barkod() < b->barkod();
    };
    Obek<const Urun*, decltype(dahaAcil)> obek(dahaAcil);
    for (const Urun* u : kritikStok()) obek.ekle(u);

    std::vector<const Urun*> sonuc;
    for (; !obek.bosMu(); obek.cikar()) sonuc.push_back(obek.tepe());
    return sonuc;
}

std::vector<const Urun*> Depo::sktYaklasanlar(const Tarih& bugun, int gun) const {
    if (!bugun.gecerliMi()) return {};
    return filtrele(urunler(), [&bugun, gun](const Urun* u) {
        const auto skt = u->skt();
        if (!skt || u->stok() == 0) return false;  // SKT'si olmayan tür ya da rafta yok
        const int kalan = gunFarki(bugun, *skt);
        return kalan >= 0 && kalan <= gun;
    });
}

std::vector<const Urun*> Depo::degereGore() const {
    auto sonuc = urunler();
    sirala(sonuc, [](const Urun* a, const Urun* b) { return a->stokDegeri() > b->stokDegeri(); });
    return sonuc;
}

Para Depo::toplamDeger() const {
    return topla(urunler(), Para(0), [](const Urun* u) { return u->stokDegeri(); });
}

}  // namespace depo
