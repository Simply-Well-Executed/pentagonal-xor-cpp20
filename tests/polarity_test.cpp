// SPDX-License-Identifier: 0BSD
#include "../shared/polarity.hpp"
using P=TOOLONGA::POLARITY;
constexpr bool verify() {
    for(P::U64 x=0;x<16;++x) for(P::U64 y=0;y<16;++y) {
        auto w=P::JOIN(x,y);
        if(!P::VERIFY(w)||!TOOLONGA::POSITIVE::METRONOMIC(x,y)||
            !TOOLONGA::NEGATIVE::METRONOMIC(x,y)) return false;
        w.negative=w.positive;
        if(P::VERIFY(w)) return false;
    }
    return true;
}
static_assert(P::CONTRACT::VERIFY());
int main() { return verify()?0:1; }
