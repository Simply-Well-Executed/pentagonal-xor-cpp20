/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/TOOLONGFRACTIONSEXPANSION.hpp"
namespace E=TOOLONGFRACTIONSEXPANSION;
namespace F=FOLDINGTOOLONG;
namespace T=TOOLONGFRACTIONS;
constexpr bool witness() {
    const auto n=E::EYESNORTH();
    if(!n.valid||n.length!=4||!n.contains_north)return false;
    auto bad=n.source;bad.folded.numerator^=1u;
    if(E::TOOLONGFRACTIONSEXPANDED(bad).valid)return false;
    bad=n.source;bad.source.keys[0]^=1u;
    if(E::TOOLONGFRACTIONSEXPANDED(bad).valid)return false;
    return !E::TOOLONGFRACTIONSEXPANDED(F::FOLDTOOLONGFRACTIONS(13,0)).valid;
}
static_assert(witness());
int main(){
    if(!witness())return 1;
    for(unsigned n=1;n<=4;++n)
        for(T::U64 r=0;r<T::COUNT(n);++r){
            const auto e=E::TOOLONGFRACTIONSEXPANDED(F::FOLDTOOLONGFRACTIONS(n,r));
            if(!e.valid||e.source.rank!=r||e.length!=7*n-3||e.text[e.length]!=0)return 2;
        }
    const auto last=E::TOOLONGFRACTIONSEXPANDED(F::FOLDTOOLONGFRACTIONS(12,T::COUNT(12)-1));
    return last.valid&&last.length==81&&last.contains_north?0:3;
}
