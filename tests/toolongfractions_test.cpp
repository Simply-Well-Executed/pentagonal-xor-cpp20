/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/TOOLONGFRACTIONS.hpp"
namespace T=TOOLONGFRACTIONS;
constexpr bool ranks() {
    for(unsigned n=1;n<=12;++n) {
        const auto first=T::OBSERVE(n,0),last=T::OBSERVE(n,T::COUNT(n)-1);
        if(!first.valid||!last.valid||T::OBSERVE(n,T::COUNT(n)).valid)return false;
        for(unsigned i=0;i<n;++i)for(unsigned j=i+1;j<n;++j)
            if(first.keys[i]==first.keys[j]||last.keys[i]==last.keys[j])return false;
    }
    return T::FRACTIONIZER(3,0).left==1 && T::FRACTIONIZER(3,1).left==2;
}
static_assert(ranks());
int main(){
    T::BINDINGS b{};
    if(T::REALIZATION(3,0,b).status!=T::STATUS::HOLD)return 1;
    for(unsigned i=0;i<12;++i){b.values[i]=T::NUMBER{swe::toolong{2}};b.known[i]=true;}
    const auto r=T::REALIZATION(3,0,b),l=T::REALIZATION(3,1,b);
    if(r.status!=T::STATUS::EXACT||l.status!=T::STATUS::EXACT||
       !(r.value==T::NUMBER{swe::toolong{2}})||
       !(l.value==T::NUMBER{swe::toolong{1},swe::toolong{2}}))return 2;
    b.values[1]=T::NUMBER{};
    if(T::REALIZATION(2,0,b).status!=T::STATUS::ZERO_DIVISOR)return 3;
    return 0;
}
