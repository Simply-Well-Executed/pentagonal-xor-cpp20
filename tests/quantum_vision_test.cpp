/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/QUANTUM_VISION.hpp"
namespace V=SWE::vision;
constexpr bool verify() noexcept {
    for(unsigned i=0;i<1024;++i) {
        const V::HUMAN h{bool(i&1),bool(i&2),bool(i&4)};
        const V::MACHINE m{bool(i&8),bool(i&16),bool(i&32)};
        const V::RADIATION r{bool(i&64),bool(i&128),bool(i&256)};
        const bool q=bool(i&512);
        const auto v=V::QUANTUM_VISION(h,m,r,q);
        const unsigned expected=unsigned((i&448u)==448u)
            |(unsigned((i&56u)==56u)<<1)
            |(unsigned((i&7u)==7u)<<2)|(unsigned(q)<<3);
        if(v.mask!=expected)return false;
        if(v.source.left.context!=h.context ||
           v.source.left.understanding!=h.understanding ||
           v.source.left.consent!=h.consent ||
           v.source.right.detected!=m.detected ||
           v.source.right.validated!=m.validated ||
           v.source.right.in_domain!=m.in_domain ||
           v.radiation.observed!=r.observed ||
           v.radiation.calibrated!=r.calibrated ||
           v.radiation.in_range!=r.in_range || v.reconciled!=q)return false;
        for(unsigned j=0;j<32;++j){
            const V::PENTAPI p{bool(j&1),bool(j&2),bool(j&4),bool(j&8),bool(j&16)};
            if(V::RECONCILLIATION_VISIONARI(v,p).qualified!=(i==1023u&&j==31u))return false;
        }
        auto tampered=v;tampered.mask=15u;
        if(V::RECONCILLIATION_VISIONARI(tampered,{true,true,true,true,true}).qualified!=(i==1023u))return false;
    }
    return true;
}
static_assert(V::CONTRACT::VERIFY());
int main(){return verify()?0:1;}
