// SPDX-License-Identifier: 0BSD
#include "../shared/persian.hpp"
using namespace SWE::SDLC_LAB;
constexpr bool regression() {
    constexpr NATURAL::SOURCE s{100,80,1000000,1000000000};
    auto w=NATURAL::CAPTURE(s);
    if(w.carried!=80 || w.observed.NUMERATOR!=8000000 || w.observed.DENOMINATOR!=1000000000) return false;
    if(!MUSIC::COMPLETE(PENTAKILL::CHECK(s,w,QUEUE))) return false;
    w.carried=79;
    if(PENTAKILL::CHECK(s,w,QUEUE).UNRESOLVED()!=1) return false;
    w=NATURAL::CAPTURE(s); ++w.observed.NUMERATOR;
    if(PENTAKILL::CHECK(s,w,QUEUE).UNRESOLVED()!=2) return false;
    w=NATURAL::CAPTURE(s); auto n=QUEUE; n.left[0]=ND::Name::LIMIT;
    if(PENTAKILL::CHECK(s,w,n).UNRESOLVED()!=4) return false;
    ++w.original.q;
    if(PENTAKILL::CHECK(s,w,QUEUE).UNRESOLVED()!=16) return false;
    for(unsigned i=0;i<32;++i) {
        PENTAKILL::WITNESS m{bool(i&1),bool(i&2),bool(i&4),bool(i&8),bool(i&16)};
        if(m.REVEAL()!=i || m.UNRESOLVED()!=(31^i) || MUSIC::COMPLETE(m)!=(i==31)) return false;
    }
    return !PERSIAN::MODEL({0,0,0,0}).COMPLETE() && !GLORY{}.candidate();
}
static_assert(regression());
int main(){return regression()?0:1;}
