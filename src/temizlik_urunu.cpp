#include "temizlik_urunu.hpp"

namespace depo {

std::string TemizlikUrunu::kategori() const { return "Temizlik"; }

int TemizlikUrunu::kdvYuzde() const { return 20; }

}  // namespace depo
