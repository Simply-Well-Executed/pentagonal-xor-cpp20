// SPDX-License-Identifier: 0BSD
#include "../shared/toolonga_negative.hpp"
namespace M=PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
constexpr bool verify() {
    for(M::U64 x=0;x<16;++x) for(M::U64 y=0;y<16;++y)
        if(!TOOLONGA::NEGATIVE::METRONOMIC(x,y)) return false;
    return true;
}
static_assert(verify());
int main() { return verify()?0:1; }
