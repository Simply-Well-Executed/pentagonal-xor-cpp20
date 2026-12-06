/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/FOLDINGTOOLONG.hpp"
namespace F=FOLDINGTOOLONG;
namespace T=TOOLONGFRACTIONS;
constexpr bool coverage() {
    for(unsigned n=1;n<=4;++n)
        for(T::U64 r=0;r<T::COUNT(n);++r) {
            const auto w=F::FOLDTOOLONGFRACTIONS(n,r);
            if(!w.folded.valid || (w.folded.numerator&w.folded.denominator) ||
               (w.folded.denominator&~w.folded.nonzero) ||
               (w.folded.nonzero&~(w.folded.numerator|w.folded.denominator)))return false;
        }
    return true;
}
int main() {
    if(!coverage())return 1;
    T::BINDINGS b{};
    if(F::REALIZATION(3,0,b).status!=T::STATUS::HOLD)return 2;
    for(unsigned mode=0;mode<4;++mode) {
        for(unsigned i=0;i<T::LIMIT;++i) {
            b.known[i]=true;
            b.values[i]=T::NUMBER{swe::toolong{mode==0?static_cast<long long>(i+1):mode==1?-static_cast<long long>(i+1):mode==2?static_cast<long long>(i%3):2LL},swe::toolong{3}};
        }
        for(unsigned n=1;n<=3;++n)
            for(T::U64 r=0;r<T::COUNT(n);++r) {
                const auto x=T::REALIZATION(n,r,b),y=F::REALIZATION(n,r,b);
                if(x.status!=y.status || (x.status==T::STATUS::EXACT&&!(x.value==y.value)))return 3;
            }
    }
    return 0;
}
