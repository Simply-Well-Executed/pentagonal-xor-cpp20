// SPDX-License-Identifier: 0BSD
#include "../shared/tsar.hpp"
using T=TOOLONGA::TSAR;
constexpr bool verify() {
    for(T::U64 x=0;x<32;++x) for(T::U64 y=0;y<32;++y) {
        const auto a=T::RUN(x,y);
        if(a.status!=T::STATUS::verified || a.magnitude || a.negative) return false;
        auto w=TOOLONGA::POLARITY::JOIN(x,y);
        w.negative=w.positive;
        if(T::CANCEL(w).status!=T::STATUS::hold) return false;
    }
    return T::CONTRACT::VERIFY();
}
static_assert(verify());
int main() { return verify()?0:1; }
