// Release kipinde de assert çalışsın
#undef NDEBUG
#include <cassert>
#include <iostream>
#include <sstream>

#include "ogrenci.hpp"

using namespace okul;

void testOgrenci() {
    assert(Ogrenci("202612345", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!Ogrenci("20261234a", "Ayşe", "Yılmaz").gecerliMi());
    assert(!Ogrenci("202612345", "  ", "Yılmaz").gecerliMi());

    const Ogrenci a("202612345", "Ayşe", "Yılmaz");
    assert(a == Ogrenci("202612345", "Başka", "Ad"));  // yalnız numara
    assert(a < Ogrenci("202612346", "Ayşe", "Yılmaz"));

    std::ostringstream cikti;
    cikti << a;
    assert(cikti.str() == "Ayşe Yılmaz (202612345)");
}

int main() {
    testOgrenci();
    std::cout << "Tüm testler geçti\n";
}
