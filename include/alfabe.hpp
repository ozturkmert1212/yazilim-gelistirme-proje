#pragma once

#include <string>
#include <vector>

namespace depo {

// Türkçe alfabe sırasını veren anahtar, büyük/küçük harf ayırmadan: a, b'den önce gelirse
// siraAnahtari(a) < siraAnahtari(b). std::string'in < işleci bayta baktığı için "Çay"ı
// "Zeytin"den sonraya koyardı.
std::vector<int> siraAnahtari(const std::string& metin);

}  // namespace depo
