#include "depo.hpp"
#include "elektronik_urun.hpp"
#include "gida_urunu.hpp"
#include "temizlik_urunu.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

using namespace depo;

namespace {

// Giriş kapanınca (Ctrl+D, dosya sonu) fırlatılır; yoksa soru döngüleri sonsuza dek sürerdi.
struct GirisBitti {};

// --- Girdi okuma: her soru tam bir satır okur, hatalı girişte yeniden sorar ---

std::string satirOku(const std::string& soru) {
    std::cout << soru << std::flush;
    std::string satir;
    if (!std::getline(std::cin, satir)) throw GirisBitti{};
    const auto bas = satir.find_first_not_of(" \t\r");
    if (bas == std::string::npos) return "";
    return satir.substr(bas, satir.find_last_not_of(" \t\r") - bas + 1);
}

std::string metinOku(const std::string& soru) {
    while (true) {
        const std::string metin = satirOku(soru);
        if (!metin.empty()) return metin;
        std::cout << "Boş bırakılamaz.\n";
    }
}

// Satırın tamamı T'ye çevrilebiliyorsa true ("12abc" reddedilir).
template <typename T>
bool cevir(const std::string& satir, T& deger) {
    std::istringstream akis(satir);
    return akis >> deger && (akis >> std::ws).eof();
}

int sayiOku(const std::string& soru, int enAz, int enCok) {
    while (true) {
        int sayi = 0;
        if (!cevir(satirOku(soru), sayi)) {
            std::cout << "Lütfen geçerli bir sayı girin.\n";
        } else if (sayi < enAz || sayi > enCok) {
            std::cout << enAz << " ile " << enCok << " arasında bir sayı girin.\n";
        } else {
            return sayi;
        }
    }
}

Tarih tarihOku(const std::string& soru) {
    while (true) {
        Tarih tarih;
        if (cevir(satirOku(soru), tarih)) return tarih;
        std::cout << "Geçerli bir tarih girin (örnek: 2026 11 23).\n";
    }
}

Para fiyatOku(const std::string& soru) {
    const Para enYuksek(Urun::enYuksekFiyatKurus);
    while (true) {
        const auto fiyat = paraOku(satirOku(soru));
        if (!fiyat) {
            std::cout << "Geçerli bir tutar girin (örnek: 32,50).\n";
        } else if (*fiyat > enYuksek) {
            std::cout << "En çok " << enYuksek << " girilebilir.\n";
        } else {
            return *fiyat;
        }
    }
}

// Barkod sorar; ürün yoksa bildirip nullptr döner.
const Urun* urunSor(const Depo& depo) {
    const Urun* urun = depo.bul(metinOku("Barkod: "));
    if (urun == nullptr) std::cout << "Bu barkodla kayıtlı ürün yok.\n";
    return urun;
}

// --- Menü seçenekleri ---

void urunEkle(Depo& depo) {
    const int tur = sayiOku("Tür (1 Gıda, 2 Elektronik, 3 Temizlik): ", 1, 3);
    const std::string barkod = metinOku("Barkod: ");
    if (depo.bul(barkod) != nullptr) {
        std::cout << "Bu barkod zaten kayıtlı.\n";
        return;
    }
    const std::string ad = metinOku("Ad: ");
    const Para fiyat = fiyatOku("Birim fiyat (TL): ");
    const int stok = sayiOku("Stok: ", 0, Urun::enCokStok);
    const int esik = sayiOku("Kritik stok eşiği: ", 0, Urun::enCokStok);

    std::unique_ptr<Urun> urun;
    if (tur == 1) {
        const Tarih skt = tarihOku("Son kullanma tarihi (yıl ay gün): ");
        urun = std::make_unique<GidaUrunu>(barkod, ad, fiyat, stok, esik, skt);
    } else if (tur == 2) {
        const int garanti = sayiOku("Garanti (ay): ", 0, 1200);
        urun = std::make_unique<ElektronikUrun>(barkod, ad, fiyat, stok, esik, garanti);
    } else {
        urun = std::make_unique<TemizlikUrunu>(barkod, ad, fiyat, stok, esik);
    }
    std::cout << (depo.ekle(std::move(urun)) ? "Ürün eklendi.\n" : "Ürün eklenemedi.\n");
}

void listele(const Depo& depo, const Tarih& bugun) {
    const auto urunler = depo.urunler();
    if (urunler.empty()) std::cout << "Depoda ürün yok (9 ile örnek veri yükleyebilirsiniz).\n";
    for (const Urun* u : urunler) {
        std::cout << *u << (u->satilabilirMi(bugun) ? "" : " - satılamaz") << '\n';
    }
}

void stokGiris(Depo& depo) {
    const Urun* urun = urunSor(depo);
    if (urun == nullptr) return;
    const int miktar = sayiOku("Miktar: ", 1, Urun::enCokStok);
    if (depo.stokGiris(urun->barkod(), miktar)) {
        std::cout << urun->ad() << " yeni stok: " << urun->stok() << '\n';
    } else {
        std::cout << "Stok sınırı aşılıyor: " << urun->ad() << " için en çok "
                  << Urun::enCokStok - urun->stok() << " adet girilebilir.\n";
    }
}

void stokCikis(Depo& depo) {
    const Urun* urun = urunSor(depo);
    if (urun == nullptr) return;
    const int miktar = sayiOku("Miktar: ", 1, Urun::enCokStok);
    if (depo.stokCikis(urun->barkod(), miktar)) {
        std::cout << urun->ad() << " yeni stok: " << urun->stok() << '\n';
    } else {
        std::cout << "Yetersiz stok: " << urun->ad() << " için en çok " << urun->stok()
                  << " adet çıkılabilir.\n";
    }
}

void hareketYaz(const Depo& depo, const StokHareketi& h) {
    std::cout << (h.miktar > 0 ? "giriş +" : "çıkış ") << h.miktar << "  "
              << depo.bul(h.barkod)->ad();
}

void geriAl(Depo& depo) {
    if (depo.gecmis().bosMu()) {
        std::cout << "Geri alınacak hareket yok.\n";
        return;
    }
    const StokHareketi son = depo.gecmis().tepe();  // kopya: geriAl() kaydı siler
    if (!depo.geriAl()) {
        std::cout << "Hareket geri alınamadı.\n";
        return;
    }
    std::cout << "Geri alındı: ";
    hareketYaz(depo, son);
    std::cout << " (stok " << depo.bul(son.barkod)->stok() << ")\n";
}

void siparisVer(Depo& depo) {
    const Urun* urun = urunSor(depo);
    if (urun == nullptr) return;
    const int miktar = sayiOku("Miktar: ", 1, Urun::enCokStok);
    if (depo.siparisVer(urun->barkod(), miktar)) {
        std::cout << "Sipariş verildi. Bekleyen sipariş: " << depo.bekleyenSiparisler().boyut()
                  << '\n';
    } else {
        std::cout << "Sipariş verilemedi.\n";
    }
}

void siparisTeslimAl(Depo& depo) {
    if (depo.bekleyenSiparisler().bosMu()) {
        std::cout << "Bekleyen sipariş yok.\n";
        return;
    }
    const Siparis siparis = depo.bekleyenSiparisler().on();  // kopya: teslim kaydı siler
    const Urun* urun = depo.bul(siparis.barkod);
    if (depo.siparisTeslimAl()) {
        std::cout << "Teslim alındı: " << urun->ad() << " +" << siparis.miktar << " (stok "
                  << urun->stok() << ")\n";
    } else {
        std::cout << "Teslim alınamadı: " << urun->ad() << " stok sınırı aşılıyor.\n";
    }
}

void raporlar(const Depo& depo, const Tarih& bugun) {
    std::cout << "Kritik stok (eşik altı):";
    const auto kritik = depo.kritikStok();
    if (kritik.empty()) std::cout << " yok";
    const char* ayrac = " ";
    for (const Urun* u : kritik) {
        std::cout << ayrac << u->ad() << ' ' << u->stok() << " < " << u->kritikEsik();
        ayrac = ", ";
    }

    if (!kritik.empty()) {
        std::cout << "\nAcil sipariş önceliği :";
        ayrac = " ";
        for (const Urun* u : depo.acilSiparisler()) {
            std::cout << ayrac << u->ad() << " (" << u->kritikEsik() - u->stok() << " eksik)";
            ayrac = ", ";
        }
    }

    std::cout << "\nSKT'ye 7 gün kalanlar :";
    const auto yaklasan = depo.sktYaklasanlar(bugun, 7);
    if (yaklasan.empty()) std::cout << " yok";
    ayrac = " ";
    for (const Urun* u : yaklasan) {
        std::cout << ayrac << u->ad() << " (" << gunFarki(bugun, *u->skt()) << " gün)";
        ayrac = ", ";
    }

    std::cout << "\nToplam envanter değeri: " << depo.toplamDeger() << '\n';

    std::cout << "Stok değerine göre (en yüksek üstte):\n";
    const auto degerli = depo.degereGore();
    if (degerli.empty()) std::cout << "  yok\n";
    for (const Urun* u : degerli) std::cout << "  " << u->ad() << ": " << u->stokDegeri() << '\n';

    std::cout << "Alfabetik katalog:\n";
    const auto katalog = depo.katalog();
    if (katalog.empty()) std::cout << "  yok\n";
    for (const Urun* u : katalog) std::cout << "  " << u->ad() << " (" << u->barkod() << ")\n";

    std::cout << "Hareket geçmişi (en yeni üstte):\n";
    if (depo.gecmis().bosMu()) std::cout << "  yok\n";
    for (const auto& h : depo.gecmis()) {
        std::cout << "  ";
        hareketYaz(depo, h);
        std::cout << '\n';
    }

    std::cout << "Bekleyen siparişler (sıradaki üstte):\n";
    if (depo.bekleyenSiparisler().bosMu()) std::cout << "  yok\n";
    for (const auto& s : depo.bekleyenSiparisler()) {
        std::cout << "  " << depo.bul(s.barkod)->ad() << " x " << s.miktar << '\n';
    }
}

void menuYaz(const Tarih& bugun) {
    std::cout << "====== DepoTakip ======  (bugün: " << bugun << ")\n"
              << "1) Ürün ekle   2) Listele   3) Stok giriş   4) Stok çıkış\n"
              << "5) Son hareketi geri al     6) Sipariş ver  7) Sipariş teslim al\n"
              << "8) Raporlar    9) Örnek veri yükle          0) Çıkış\n";
}

void calistir() {
    Depo depo;
    menuYaz(bugununTarihi());
    while (true) {
        const int secim = sayiOku("Seçiminiz: ", std::numeric_limits<int>::min(),
                                  std::numeric_limits<int>::max());
        const Tarih bugun = bugununTarihi();  // program gece yarısını geçerse güncel kalsın
        switch (secim) {
            case 1: urunEkle(depo); break;
            case 2: listele(depo, bugun); break;
            case 3: stokGiris(depo); break;
            case 4: stokCikis(depo); break;
            case 5: geriAl(depo); break;
            case 6: siparisVer(depo); break;
            case 7: siparisTeslimAl(depo); break;
            case 8: raporlar(depo, bugun); break;
            case 9:
                std::cout << depo.ornekVeriEkle(bugun) << " örnek ürün eklendi.\n";
                break;
            case 0: return;
            default:
                std::cout << "Böyle bir seçenek yok.\n";
                menuYaz(bugun);
        }
    }
}

}  // namespace

int main() {
    try {
        calistir();
    } catch (const GirisBitti&) {
        std::cout << '\n';
    }
    std::cout << "Güle güle!\n";
}
