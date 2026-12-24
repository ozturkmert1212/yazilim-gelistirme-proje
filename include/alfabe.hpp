#pragma once

#include <string>

namespace depo {

// Türkçe alfabe sırası, büyük/küçük harf ayırmadan. std::string'in < işleci bayta baktığı
// için "Çay"ı "Zeytin"den sonraya koyardı.
bool alfabetikOnce(const std::string& a, const std::string& b);

}  // namespace depo
