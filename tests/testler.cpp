#undef NDEBUG  // assert, Release derlemesinde de çalışsın; <cassert>'ten önce olmalı

#include "alfabe.hpp"
#include "algoritmalar.hpp"
#include "depo.hpp"
#include "elektronik_urun.hpp"
#include "gida_urunu.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "ikili_arama_agaci.hpp"
#include "kuyruk.hpp"
#include "obek.hpp"
#include "para.hpp"
#include "tarih.hpp"
#include "temizlik_urunu.hpp"
#include "yigin.hpp"

#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

using depo::Depo;
using depo::ElektronikUrun;
using depo::GidaUrunu;
using depo::GecersizMiktar;
using depo::HashTablosu;
using depo::IkiliAramaAgaci;
using depo::Kuyruk;
using depo::Obek;
using depo::Para;
using depo::Tarih;
using depo::TemizlikUrunu;
using depo::Urun;
using depo::UrunBulunamadi;
using depo::YetersizStok;
using depo::Yigin;

template <typename T>
std::string metin(const T& deger) {
    std::ostringstream os;
    os << deger;
    return os.str();
}

// islem, Hata türünden (ya da ondan türeyen) bir istisna fırlatıyor mu?
template <typename Hata, typename Islem>
bool firlatir(Islem islem) {
    try {
        islem();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

void testPara() {
    // Aritmetik
    assert(Para(1250) + Para(250) == Para(1500));
    assert(Para(1250) - Para(250) == Para(1000));
    assert(Para(1250) * 3 == Para(3750));
    assert(3 * Para(5) == Para(15));

    Para toplam;
    toplam += Para(100);
    toplam += Para(50);
    assert(toplam == Para(150));

    // Karşılaştırma
    assert(Para(100) < Para(250));
    assert(Para(250) >= Para(250));

    // Yazdırma: sıfır, tek haneli kuruş, negatif
    assert(metin(Para(1250)) == "12,50 TL");
    assert(metin(3 * Para(5)) == "0,15 TL");
    assert(metin(Para(0)) == "0,00 TL");
    assert(metin(Para(1205)) == "12,05 TL");
    assert(metin(Para(-5)) == "-0,05 TL");
    assert(metin(Para(-1250)) == "-12,50 TL");
}

void testTarih() {
    // Karşılaştırma: önce yıl, sonra ay, sonra gün
    assert((Tarih{2026, 11, 26} > Tarih{2026, 11, 23}));
    assert((Tarih{2025, 12, 1} > Tarih{2025, 1, 2}));
    assert((Tarih{2025, 12, 31} < Tarih{2026, 1, 1}));
    assert((Tarih{2026, 11, 23} == Tarih{2026, 11, 23}));

    // Yazdırma
    assert(metin(Tarih{2026, 11, 23}) == "2026-11-23");
    assert(metin(Tarih{2026, 1, 5}) == "2026-01-05");

    // Geçerlilik: ay sonu ve artık yıl sınırları
    assert((Tarih{2026, 2, 28}.gecerliMi()));
    assert(!(Tarih{2026, 2, 29}.gecerliMi()));
    assert((Tarih{2028, 2, 29}.gecerliMi()));
    assert(!(Tarih{2100, 2, 29}.gecerliMi()));
    assert(!(Tarih{2026, 4, 31}.gecerliMi()));
    assert(!(Tarih{2026, 13, 1}.gecerliMi()));
    assert(!(Tarih{2026, 0, 1}.gecerliMi()));
    assert(!(Tarih{2026, 1, 257}.gecerliMi()));

    // Gün farkı: ay, yıl ve artık gün geçişleri
    assert(gunFarki(Tarih{2026, 11, 23}, Tarih{2026, 11, 26}) == 3);
    assert(gunFarki(Tarih{2026, 11, 26}, Tarih{2026, 11, 23}) == -3);
    assert(gunFarki(Tarih{2026, 12, 31}, Tarih{2027, 1, 1}) == 1);
    assert(gunFarki(Tarih{2028, 2, 28}, Tarih{2028, 3, 1}) == 2);

    // Gün ekleme ve sistem tarihi
    assert((gunEkle(Tarih{2026, 11, 23}, 3) == Tarih{2026, 11, 26}));
    assert((gunEkle(Tarih{2026, 12, 30}, 3) == Tarih{2027, 1, 2}));
    assert((gunEkle(Tarih{2028, 2, 28}, 1) == Tarih{2028, 2, 29}));
    assert(depo::bugununTarihi().gecerliMi());
    assert((depo::bugununTarihi() > Tarih{2026, 1, 1}));

    // Okuma
    Tarih t;
    std::istringstream dogru("2026 11 23");
    assert(dogru >> t);
    assert((t == Tarih{2026, 11, 23}));

    // Hatalı girişte akış hata verir, eski değer korunur
    for (const char* giris : {"2026 2 30", "2026 abc 1", "2026 11", ""}) {
        std::istringstream hatali(giris);
        assert(!(hatali >> t));
        assert((t == Tarih{2026, 11, 23}));
    }
}

void testUrun() {
    static_assert(std::is_abstract_v<Urun>);
    static_assert(std::has_virtual_destructor_v<Urun>);

    const Tarih bugun{2026, 11, 23};

    // Üç tür, tek koleksiyon: doğru davranış taban işaretçisi üzerinden seçilir
    std::vector<std::unique_ptr<Urun>> urunler;
    urunler.push_back(std::make_unique<GidaUrunu>("8690001", "Süt 1 L", Para(3250), 12, 5,
                                                  Tarih{2026, 11, 26}));
    urunler.push_back(
        std::make_unique<ElektronikUrun>("8690042", "AA Pil (4'lü)", Para(8990), 3, 5, 24));
    urunler.push_back(
        std::make_unique<TemizlikUrunu>("8690077", "Bulaşık Det.", Para(7400), 20, 5));

    assert(urunler[0]->kategori() == "Gıda");
    assert(urunler[1]->kategori() == "Elektronik");
    assert(urunler[2]->kategori() == "Temizlik");
    assert(urunler[0]->kdvYuzde() == 10);
    assert(urunler[1]->kdvYuzde() == 20);
    assert(urunler[2]->kdvYuzde() == 20);
    for (const auto& u : urunler) {
        assert(u->satilabilirMi(bugun));
    }

    // Ortak alanlar
    assert(urunler[1]->barkod() == "8690042");
    assert(urunler[1]->ad() == "AA Pil (4'lü)");
    assert(urunler[1]->fiyat() == Para(8990));
    assert(urunler[1]->stok() == 3);
    assert(urunler[1]->kritikEsik() == 5);

    // SKT sınırı: dün bitti, bugün bitiyor
    const GidaUrunu bozuk("1", "Süt", Para(3250), 12, 5, Tarih{2026, 11, 22});
    const GidaUrunu sonGun("2", "Süt", Para(3250), 12, 5, bugun);
    const Urun& taban = bozuk;
    assert(!taban.satilabilirMi(bugun));
    assert(sonGun.satilabilirMi(bugun));
    assert(sonGun.skt() == bugun);

    // Stok sıfırsa hiçbir tür satılamaz
    assert(!GidaUrunu("3", "Süt", Para(3250), 0, 5, Tarih{2027, 1, 1}).satilabilirMi(bugun));
    const ElektronikUrun pil("4", "Pil", Para(8990), 0, 5, 24);
    assert(!pil.satilabilirMi(bugun));
    assert(pil.garantiAy() == 24);
    assert(!TemizlikUrunu("5", "Sabun", Para(2000), 0, 5).satilabilirMi(bugun));
}

// Bu türün stoğu Depo dışından değiştirilebiliyor mu?
template <typename U>
concept DisaridanStokDegisir = requires(U& u) { u.stokDegistir(1); };

void testDepoEkleVeBul() {
    static_assert(!DisaridanStokDegisir<Urun>);
    static_assert(!std::is_copy_constructible_v<Depo>);
    static_assert(!std::is_copy_assignable_v<Depo>);

    Depo depo;
    assert(depo.bul("1") == nullptr);
    assert(depo.toplamDeger() == Para(0));

    assert(depo.ekle(std::make_unique<TemizlikUrunu>("1", "Sabun", Para(2000), 0, 0)));
    assert(depo.bul("1")->ad() == "Sabun");
    const Depo& okunur = depo;
    static_assert(std::is_same_v<decltype(okunur.bul("1")), const Urun*>);
    assert(okunur.bul("1") == depo.bul("1"));
    assert(okunur.bul("yok") == nullptr);

    // Reddedilenler: boş işaretçi, kayıtlı barkod, anlamsız alanlar
    assert(!depo.ekle(nullptr));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("1", "Başka", Para(1), 1, 1)));
    assert(depo.bul("1")->ad() == "Sabun");
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("", "Sabun", Para(1), 1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("2", "", Para(1), 1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>(" \t", "Sabun", Para(1), 1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("2", "  ", Para(1), 1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("2", "Sabun", Para(-1), 1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("2", "Sabun", Para(1), -1, 1)));
    assert(!depo.ekle(std::make_unique<TemizlikUrunu>("2", "Sabun", Para(1), 1, -1)));
    assert(!depo.ekle(std::make_unique<ElektronikUrun>("2", "Pil", Para(1), 1, 1, -1)));
    assert(!depo.ekle(
        std::make_unique<GidaUrunu>("2", "Süt", Para(1), 1, 1, Tarih{2026, 2, 30})));
    assert(depo.bul("2") == nullptr);
}

void testDepoStok() {
    Depo depo;
    depo.ekle(std::make_unique<TemizlikUrunu>("1", "Sabun", Para(2000), 12, 5));
    const Urun* sabun = depo.bul("1");

    depo.stokGiris("1", 3);
    assert(sabun->stok() == 15);
    assert(firlatir<YetersizStok>([&] { depo.stokCikis("1", 16); }));  // yetersiz
    assert(sabun->stok() == 15);
    depo.stokCikis("1", 15);  // tam stok kadar
    assert(sabun->stok() == 0);
    assert(firlatir<YetersizStok>([&] { depo.stokCikis("1", 1); }));

    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("1", 0); }));
    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("1", -5); }));
    assert(firlatir<GecersizMiktar>([&] { depo.stokCikis("1", -5); }));
    assert(firlatir<UrunBulunamadi>([&] { depo.stokGiris("yok", 1); }));
    assert(firlatir<UrunBulunamadi>([&] { depo.stokCikis("yok", 1); }));
    assert(sabun->stok() == 0);

    // Üst sınır: tam sınıra kadar girilir, bir fazlası reddedilir
    depo.stokGiris("1", Urun::enCokStok);
    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("1", 1); }));
    assert(firlatir<GecersizMiktar>(
        [&] { depo.stokGiris("1", std::numeric_limits<int>::max()); }));  // int taşmaz
    assert(sabun->stok() == Urun::enCokStok);
}

void testDepoUstSinirlar() {
    const Para enYuksek(Urun::enYuksekFiyatKurus);
    Depo depo;
    assert(!depo.ekle(
        std::make_unique<TemizlikUrunu>("a", "Fiyat", enYuksek + Para(1), 1, 0)));
    assert(!depo.ekle(
        std::make_unique<TemizlikUrunu>("b", "Stok", Para(1), Urun::enCokStok + 1, 0)));
    assert(!depo.ekle(
        std::make_unique<TemizlikUrunu>("c", "Eşik", Para(1), 1, Urun::enCokStok + 1)));

    // Hepsi sınırda olan 1000 ürünün toplamı taşmaz
    for (int i = 0; i < 1000; ++i) {
        assert(depo.ekle(std::make_unique<TemizlikUrunu>(std::to_string(i), "Sınırda",
                                                         enYuksek, Urun::enCokStok, 0)));
    }
    assert(depo.toplamDeger() == Para(100'000'000'000'000'000LL));
}

void testDepoRaporlar() {
    const Tarih bugun{2026, 11, 23};
    Depo depo;
    assert(depo.kritikStok().empty());
    assert(depo.sktYaklasanlar(bugun, 7).empty());

    // Ödevdeki örnek oturumun ürünleri: 390,00 + 269,70 + 1480,00
    depo.ekle(std::make_unique<GidaUrunu>("8690001", "Süt 1 L", Para(3250), 12, 5,
                                          Tarih{2026, 11, 26}));
    depo.ekle(
        std::make_unique<ElektronikUrun>("8690042", "AA Pil (4'lü)", Para(8990), 3, 5, 24));
    depo.ekle(std::make_unique<TemizlikUrunu>("8690077", "Bulaşık Det.", Para(7400), 20, 5));
    assert(depo.toplamDeger() == Para(213970));

    auto kritik = depo.kritikStok();
    assert(kritik.size() == 1 && kritik[0]->barkod() == "8690042");
    depo.stokGiris("8690042", 2);  // eşiğe eşit: artık kritik değil
    assert(depo.kritikStok().empty());

    // 7 günlük pencerenin sınırları: dün, bugün, 7. gün, 8. gün
    depo.ekle(std::make_unique<GidaUrunu>("dun", "A", Para(1), 1, 0, Tarih{2026, 11, 22}));
    depo.ekle(std::make_unique<GidaUrunu>("bugun", "B", Para(1), 1, 0, bugun));
    depo.ekle(std::make_unique<GidaUrunu>("yedi", "C", Para(1), 1, 0, Tarih{2026, 11, 30}));
    depo.ekle(std::make_unique<GidaUrunu>("sekiz", "D", Para(1), 1, 0, Tarih{2026, 12, 1}));
    depo.ekle(std::make_unique<GidaUrunu>("bitti", "E", Para(1), 0, 0, bugun));  // stok yok
    auto yaklasan = depo.sktYaklasanlar(bugun, 7);
    assert(yaklasan.size() == 3);
    assert(yaklasan[0]->barkod() == "8690001");
    assert(yaklasan[1]->barkod() == "bugun");
    assert(yaklasan[2]->barkod() == "yedi");

    // Geçersiz "bugün" ile yanlış liste değil, boş liste döner
    depo.ekle(std::make_unique<GidaUrunu>("ocak", "F", Para(1), 1, 0, Tarih{2027, 1, 3}));
    assert(depo.sktYaklasanlar(Tarih{2026, 13, 1}, 7).empty());
}

void testYigin() {
    static_assert(!std::is_copy_constructible_v<Yigin<int>>);

    Yigin<int> y;
    assert(y.bosMu() && y.boyut() == 0);
    assert(!(y.begin() != y.end()));
    y.cikar();  // boşken zararsız
    assert(y.boyut() == 0);

    y.ekle(1);
    assert(y.tepe() == 1 && y.boyut() == 1);
    y.ekle(2);
    y.ekle(3);

    // const yığın, tepeden dibe gezilir ve bozulmaz
    const Yigin<int>& okunur = y;
    std::vector<int> gezilen;
    for (const auto& deger : okunur) gezilen.push_back(deger);
    assert((gezilen == std::vector<int>{3, 2, 1}));
    assert(y.boyut() == 3);

    y.cikar();
    assert(y.tepe() == 2 && y.boyut() == 2);
    y.cikar();
    y.cikar();
    assert(y.bosMu());
    y.ekle(4);  // boşaldıktan sonra yeniden kullanılabilir
    assert(y.tepe() == 4 && y.boyut() == 1);

    // Kopyalanamayan tür de saklanabilir
    Yigin<std::unique_ptr<int>> isaretciler;
    isaretciler.ekle(std::make_unique<int>(7));
    assert(*isaretciler.tepe() == 7);

    // Uzun zincirin yıkımı çağrı yığınını taşırmaz
    Yigin<int> uzun;
    for (int i = 0; i < 500'000; ++i) uzun.ekle(i);
    assert(uzun.boyut() == 500'000);
}

void testGecmisVeGeriAl() {
    Depo depo;
    assert(!depo.geriAl());
    depo.ekle(std::make_unique<TemizlikUrunu>("1", "Sabun", Para(2000), 10, 5));
    depo.ekle(std::make_unique<TemizlikUrunu>("2", "Deterjan", Para(7400), 20, 5));
    assert(depo.gecmis().bosMu());  // ürün eklemek hareket sayılmaz
    assert(!depo.geriAl());

    depo.stokGiris("1", 5);
    depo.stokCikis("2", 8);
    depo.stokCikis("1", 15);

    // Reddedilen işlemler geçmişe yazılmaz
    assert(firlatir<YetersizStok>([&] { depo.stokCikis("1", 1); }));
    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("1", Urun::enCokStok + 1); }));
    assert(firlatir<UrunBulunamadi>([&] { depo.stokGiris("yok", 1); }));
    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("1", 0); }));
    assert(depo.gecmis().boyut() == 3);

    // En yeniden en eskiye
    std::vector<std::string> kayitlar;
    for (const auto& h : depo.gecmis()) {
        kayitlar.push_back(h.barkod + ":" + std::to_string(h.miktar));
    }
    assert((kayitlar == std::vector<std::string>{"1:-15", "2:-8", "1:5"}));

    // Art arda geri alma başlangıç stoklarına döndürür
    assert(depo.geriAl());
    assert(depo.bul("1")->stok() == 15 && depo.gecmis().boyut() == 2);
    assert(depo.geriAl());
    assert(depo.bul("2")->stok() == 20);
    assert(depo.geriAl());
    assert(depo.bul("1")->stok() == 10);
    assert(!depo.geriAl());

    // Geri almadan sonra yeni hareket
    depo.stokCikis("1", 1);
    assert(depo.gecmis().tepe().miktar == -1 && depo.gecmis().boyut() == 1);
}

void testKuyruk() {
    static_assert(!std::is_copy_constructible_v<Kuyruk<int>>);

    Kuyruk<int> k;
    assert(k.bosMu() && k.boyut() == 0);
    assert(!(k.begin() != k.end()));
    k.cikar();  // boşken zararsız
    assert(k.boyut() == 0);

    k.ekle(1);
    assert(k.on() == 1 && k.boyut() == 1);
    k.ekle(2);
    k.ekle(3);

    // const kuyruk, önden arkaya gezilir ve bozulmaz
    const Kuyruk<int>& okunur = k;
    std::vector<int> gezilen;
    for (const auto& deger : okunur) gezilen.push_back(deger);
    assert((gezilen == std::vector<int>{1, 2, 3}));
    assert(k.boyut() == 3);

    k.cikar();
    assert(k.on() == 2 && k.boyut() == 2);
    k.cikar();
    k.cikar();
    assert(k.bosMu());

    // Boşaldıktan sonra yeniden kullanılabilir (son_ sarkmamalı)
    k.ekle(4);
    k.ekle(5);
    assert(k.on() == 4 && k.boyut() == 2);
    k.cikar();
    assert(k.on() == 5);

    // Kopyalanamayan tür de saklanabilir
    Kuyruk<std::unique_ptr<int>> isaretciler;
    isaretciler.ekle(std::make_unique<int>(7));
    assert(*isaretciler.on() == 7);

    // Uzun zincirin yıkımı çağrı yığınını taşırmaz
    Kuyruk<int> uzun;
    for (int i = 0; i < 500'000; ++i) uzun.ekle(i);
    assert(uzun.boyut() == 500'000);
}

void testSiparisler() {
    Depo depo;
    assert(!depo.siparisTeslimAl());
    depo.ekle(std::make_unique<TemizlikUrunu>("1", "Sabun", Para(2000), 10, 5));
    depo.ekle(std::make_unique<TemizlikUrunu>("2", "Deterjan", Para(7400), 20, 5));

    // Reddedilen siparişler kuyruğa girmez
    assert(firlatir<UrunBulunamadi>([&] { depo.siparisVer("yok", 1); }));
    assert(firlatir<GecersizMiktar>([&] { depo.siparisVer("1", 0); }));
    assert(firlatir<GecersizMiktar>([&] { depo.siparisVer("1", -1); }));
    assert(firlatir<GecersizMiktar>([&] { depo.siparisVer("1", Urun::enCokStok + 1); }));
    assert(depo.bekleyenSiparisler().bosMu());

    // Sipariş vermek stoğu ve geçmişi değiştirmez
    depo.siparisVer("1", 5);
    depo.siparisVer("2", 7);
    depo.siparisVer("1", 9);
    assert(depo.bul("1")->stok() == 10);
    assert(depo.gecmis().bosMu());

    // İlk verilen ilk teslim alınır, kalanlar veriliş sırasıyla durur
    assert(depo.siparisTeslimAl());
    assert(depo.bul("1")->stok() == 15 && depo.bul("2")->stok() == 20);
    std::vector<std::string> kalan;
    for (const auto& s : depo.bekleyenSiparisler()) {
        kalan.push_back(s.barkod + ":" + std::to_string(s.miktar));
    }
    assert((kalan == std::vector<std::string>{"2:7", "1:9"}));

    // Teslimat geçmişe yazılır; geri alınınca stok düşer, sipariş kuyruğa dönmez
    assert(depo.gecmis().tepe().miktar == 5);
    assert(depo.geriAl());
    assert(depo.bul("1")->stok() == 10);
    assert(depo.bekleyenSiparisler().boyut() == 2);

    assert(depo.siparisTeslimAl());
    assert(depo.siparisTeslimAl());
    assert(depo.bul("2")->stok() == 27 && depo.bul("1")->stok() == 19);
    assert(!depo.siparisTeslimAl());

    // Stok sınırı aşılacaksa sipariş bekler, yer açılınca teslim alınır
    depo.siparisVer("1", Urun::enCokStok);
    assert(firlatir<GecersizMiktar>([&] { depo.siparisTeslimAl(); }));
    assert(depo.bul("1")->stok() == 19 && depo.bekleyenSiparisler().boyut() == 1);
    depo.stokCikis("1", 19);
    assert(depo.siparisTeslimAl());
    assert(depo.bul("1")->stok() == Urun::enCokStok);
}

void testParaOku() {
    using depo::paraOku;
    assert(paraOku("12") == Para(1200));
    assert(paraOku("12,5") == Para(1250));
    assert(paraOku("12,05") == Para(1205));
    assert(paraOku("32.50") == Para(3250));
    assert(paraOku("0") == Para(0));
    for (const char* hatali : {"", ",", "12,", ",50", "abc", "12a", "12,5a", "-5", "1.250", "1.250,00",
                               "12,345", "1 2", "9999999999999999"}) {
        assert(!paraOku(hatali));
    }
}

void testOrnekVeriVeListe() {
    const Tarih bugun{2026, 11, 23};
    Depo depo;
    assert(depo.urunler().empty());
    assert(depo.ornekVeriEkle(bugun) == 3);
    assert(depo.ornekVeriEkle(bugun) == 0);  // ikinci kez çoğaltmaz

    const auto urunler = depo.urunler();
    assert(urunler.size() == 3);
    assert(metin(*urunler[0]) ==
           "[Gıda]       8690001       Süt 1 L                  32,50 TL  stok   12  KDV %10"
           " (SKT 2026-11-26)");
    assert(metin(*urunler[1]) ==
           "[Elektronik] 8690042       AA Pil (4'lü)            89,90 TL  stok    3  KDV %20"
           " (garanti 24 ay)");
    assert(metin(*urunler[2]) ==
           "[Temizlik]   8690077       Bulaşık Det.             74,00 TL  stok   20  KDV %20");

    // Sütunu dolduran barkod ve ad yanındakine yapışmaz
    assert(metin(TemizlikUrunu("12345678901234", "Yirmi harflik ürün a", Para(100'000'000), 1,
                               0)) ==
           "[Temizlik]   12345678901234 Yirmi harflik ürün a 1000000,00 TL  stok    1  KDV %20");

    // Ödevdeki örnek oturumun raporları
    assert(depo.toplamDeger() == Para(213970));
    assert(depo.kritikStok().size() == 1 && depo.kritikStok()[0] == urunler[1]);
    assert(depo.sktYaklasanlar(bugun, 7).size() == 1);
}

void testHashTablosu() {
    HashTablosu<std::string, int> t;
    assert(t.bul("a") == nullptr && t.boyut() == 0);

    assert(t.ekle("a", 1));
    assert(!t.ekle("a", 2));  // var olanın üstüne yazmaz
    assert(*t.bul("a") == 1 && t.boyut() == 1);
    assert(t.bul("") == nullptr);

    // Büyüyünce hiçbir kayıt kaybolmaz
    for (int i = 0; i < 1000; ++i) assert(t.ekle(std::to_string(i), i));
    assert(t.boyut() == 1001);
    for (int i = 0; i < 1000; ++i) assert(*t.bul(std::to_string(i)) == i);
    assert(*t.bul("a") == 1);
    assert(t.bul("1000") == nullptr);

    // Aynı kovaya düşen anahtarlar karışmaz
    HashTablosu<int, int> kat;
    for (int i = 0; i < 5; ++i) assert(kat.ekle(i * 1024, i));
    for (int i = 0; i < 5; ++i) assert(*kat.bul(i * 1024) == i);
}

void testObek() {
    Obek<int> o;
    assert(o.bosMu());
    o.cikar();  // boşken zararsız
    o.ekle(5);
    assert(o.tepe() == 5 && o.boyut() == 1);
    o.cikar();
    assert(o.bosMu());

    for (int x : {4, 9, 1, 7, 1, 8, 3}) o.ekle(x);
    std::vector<int> cikan;
    for (; !o.bosMu(); o.cikar()) cikan.push_back(o.tepe());
    assert((cikan == std::vector<int>{1, 1, 3, 4, 7, 8, 9}));

    // Her yeni en küçük, dipten tepeye kadar çıkar
    for (int x = 100; x > 0; --x) {
        o.ekle(x);
        assert(o.tepe() == x);
    }

    // Ters karşılaştırıcıyla en büyük üstte
    Obek<int, std::greater<int>> buyukOnce;
    for (int x : {4, 9, 1}) buyukOnce.ekle(x);
    assert(buyukOnce.tepe() == 9);
}

void testAcilSiparisler() {
    Depo depo;
    assert(depo.acilSiparisler().empty());
    depo.ekle(std::make_unique<TemizlikUrunu>("1", "Bol", Para(100), 50, 5));
    depo.ekle(std::make_unique<TemizlikUrunu>("2", "Esikte", Para(100), 5, 5));
    depo.ekle(std::make_unique<TemizlikUrunu>("4", "Az eksik", Para(100), 3, 5));
    depo.ekle(std::make_unique<TemizlikUrunu>("5", "Cok eksik", Para(100), 10, 40));
    depo.ekle(std::make_unique<TemizlikUrunu>("3", "Az eksik 2", Para(100), 0, 2));

    std::string sira;
    for (const Urun* u : depo.acilSiparisler()) sira += u->barkod();
    assert(sira == "534");  // 30 eksik, sonra 2'şer eksik olanlar barkod sırasıyla
}

void testIkiliAramaAgaci() {
    const auto gez = [](const IkiliAramaAgaci<int>& agac) {
        std::vector<int> sonuc;
        agac.icSiraGez([&](int x) { sonuc.push_back(x); });
        return sonuc;
    };
    IkiliAramaAgaci<int> a;
    assert(gez(a).empty());
    a.ekle(5);
    assert((gez(a) == std::vector<int>{5}));
    for (int x : {2, 8, 1, 3, 9, 7, 2}) a.ekle(x);
    assert((gez(a) == std::vector<int>{1, 2, 2, 3, 5, 7, 8, 9}));

    // Sıralı eklemede tek yana uzayan ağaç
    IkiliAramaAgaci<int> derin;
    for (int i = 0; i < 10'000; ++i) derin.ekle(-i);
    assert(gez(derin).size() == 10'000 && gez(derin).front() == -9'999);
}

void testAgacYikimi() {
    // Sağa uzayan ağaçta kök ilk silinmeli. Özyinelemeli varsayılan yıkıcı en dipten başlardı
    // ve uzun ağaçta çağrı yığınını taşırırdı.
    struct Kaydeden {
        std::string* iz;
        void operator()(const int* p) const {
            *iz += std::to_string(*p);
        }
    };
    using Isaretci = std::unique_ptr<const int, Kaydeden>;
    const auto once = [](const Isaretci& a, const Isaretci& b) { return *a < *b; };
    const int sayilar[] = {1, 2, 3};
    std::string iz;
    {
        IkiliAramaAgaci<Isaretci, decltype(once)> agac(once);
        for (const int& x : sayilar) agac.ekle(Isaretci(&x, Kaydeden{&iz}));
    }
    assert(iz == "123");
}

void testAlfabeVeKatalog() {
    const auto alfabetikOnce = [](const std::string& a, const std::string& b) {
        return depo::siraAnahtari(a) < depo::siraAnahtari(b);
    };
    const std::vector<std::string> sirali = {"",     "Armut", "Cam",  "çay",   "Dal",  "Gaz",
                                             "Ğ",    "Halı",  "ılık", "Isı",   "İncir", "jel",
                                             "Orman", "Ördek", "Pil", "Sabun", "Şeker", "Tuz",
                                             "Un",   "Üzüm",  "Vazo", "Zeytin"};
    for (std::size_t i = 0; i < sirali.size(); ++i) {
        for (std::size_t j = 0; j < sirali.size(); ++j) {
            assert(alfabetikOnce(sirali[i], sirali[j]) == (i < j));
        }
    }
    // Şapkalı harfler şapkasızı gibi sıralanır
    assert(alfabetikOnce("Kâğıt", "Kuzu") && alfabetikOnce("Lâle", "Limon"));
    assert(!alfabetikOnce("ÂÎÛ", "aiu") && !alfabetikOnce("aiu", "âîû"));
    assert(!alfabetikOnce("ŞEKER", "şeker") && !alfabetikOnce("şeker", "ŞEKER"));

    Depo depo;
    assert(depo.katalog().empty());
    for (const char* ad : {"Zeytin", "Çay", "Bal", "Şeker", "Sabun", "Çay"}) {
        depo.ekle(std::make_unique<TemizlikUrunu>(std::to_string(depo.urunler().size()), ad,
                                                  Para(100), 1, 0));
    }
    std::string sira;
    for (const Urun* u : depo.katalog()) sira += u->barkod();
    assert(sira == "215430");  // Bal, Çay, Çay (ekleme sırasıyla), Sabun, Şeker, Zeytin
}

void testAlgoritmalar() {
    using depo::filtrele;
    using depo::sirala;
    using depo::topla;
    const auto cift = [](int x) { return x % 2 == 0; };
    const auto kendisi = [](int x) { return x; };
    const std::vector<int> bos;
    const std::vector<int> sayilar{4, 1, 3, 2, 4};

    assert(filtrele(bos, cift).empty());
    assert((filtrele(sayilar, cift) == std::vector<int>{4, 2, 4}));
    assert(topla(bos, 7, kendisi) == 7);  // boşta başlangıç değeri
    assert(topla(sayilar, 0, kendisi) == 14);
    assert(topla(sayilar, Para(0), [](int x) { return Para(x); }) == Para(14));

    std::vector<int> v;
    sirala(v, std::less<int>());
    assert(v.empty());
    v = sayilar;
    sirala(v, std::less<int>());
    assert((v == std::vector<int>{1, 2, 3, 4, 4}));
    sirala(v, std::greater<int>());
    assert((v == std::vector<int>{4, 4, 3, 2, 1}));

    // Eşitlerin sırası korunur
    std::vector<std::string> s{"ba", "a", "bb", "c"};
    sirala(s, [](const std::string& a, const std::string& b) { return a.size() < b.size(); });
    assert((s == std::vector<std::string>{"a", "c", "ba", "bb"}));

    // Değer = fiyat * stok: deterjan 1480,00; süt 390,00; pil 269,70
    Depo depo;
    depo.ornekVeriEkle(Tarih{2026, 11, 23});
    std::string sira;
    for (const Urun* u : depo.degereGore()) sira += u->barkod() + " ";
    assert(sira == "8690077 8690001 8690042 ");
}

void testHatalarVeGucluGaranti() {
    static_assert(std::is_base_of_v<depo::DepoHatasi, YetersizStok>);
    static_assert(std::is_base_of_v<depo::DepoHatasi, UrunBulunamadi>);
    static_assert(std::is_base_of_v<depo::DepoHatasi, GecersizMiktar>);

    Depo depo;
    depo.ornekVeriEkle(Tarih{2026, 11, 23});
    depo.stokGiris("8690001", 2);
    depo.siparisVer("8690001", Urun::enCokStok);  // teslim alınamayacak kadar çok

    const auto durum = [&depo] {
        std::ostringstream os;
        for (const Urun* u : depo.urunler()) os << u->stok() << ' ';
        for (const auto& h : depo.gecmis()) os << h.barkod << h.miktar << ' ';
        for (const auto& s : depo.bekleyenSiparisler()) os << s.barkod << s.miktar << ' ';
        return os.str();
    };
    const std::string once = durum();

    try {
        depo.stokCikis("8690001", 15);
        assert(false);
    } catch (const YetersizStok& hata) {  // ödevdeki örnek oturumun iletisi
        assert(std::string(hata.what()) ==
               "Yetersiz stok: Süt 1 L için en çok 14 adet çıkılabilir.");
    }
    assert(firlatir<UrunBulunamadi>([&] { depo.stokGiris("yok", 1); }));
    assert(firlatir<UrunBulunamadi>([&] { depo.siparisVer("yok", 1); }));
    assert(firlatir<GecersizMiktar>([&] { depo.stokGiris("8690001", Urun::enCokStok); }));
    assert(firlatir<GecersizMiktar>(
        [&] { depo.stokCikis("8690001", std::numeric_limits<int>::min()); }));
    assert(firlatir<GecersizMiktar>([&] { depo.siparisTeslimAl(); }));
    assert(durum() == once);  // hiçbir hata iz bırakmadı

    assert(depo.geriAl());  // hatalardan sonra geri alma hâlâ doğru hareketi bulur
    assert(depo.bul("8690001")->stok() == 12);
}

int main() {
    testPara();
    testTarih();
    testUrun();
    testDepoEkleVeBul();
    testDepoStok();
    testDepoUstSinirlar();
    testDepoRaporlar();
    testYigin();
    testGecmisVeGeriAl();
    testKuyruk();
    testSiparisler();
    testParaOku();
    testOrnekVeriVeListe();
    testHashTablosu();
    testObek();
    testAcilSiparisler();
    testIkiliAramaAgaci();
    testAgacYikimi();
    testAlfabeVeKatalog();
    testAlgoritmalar();
    testHatalarVeGucluGaranti();
    std::cout << "Tüm testler geçti\n";
}
