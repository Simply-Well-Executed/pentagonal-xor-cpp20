/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/simplex_encoder.hpp"
using R=SWE::SIMPLEX::RAW_OF_INVERSE_VARIANT_SQUARES;
template<class V> bool regression() {
    constexpr unsigned radix=V::MASK+1u;
    for(unsigned raw=0;raw<R::CAPACITY;++raw) {
        const V v{raw};
        unsigned digits[V::DIMENSIONS]{},reference=raw;
        for(unsigned i=0;i<V::DIMENSIONS;++i) {
            if(!v.READ(i,digits[i])||digits[i]!=reference%radix)return false;
            reference/=radix;
        }
        unsigned out=~0u;
        if(reference!=0u||!V::ENCODE(digits,out)||out!=raw||!v.VERIFY())return false;
    }
    unsigned out=99u;
    if(V{R::CAPACITY}.READ(0u,out)||out!=99u)return false;
    if(V{~0u}.VERIFY()||V{0u}.READ(V::DIMENSIONS,out)||out!=99u)return false;
    for(unsigned i=0;i<V::DIMENSIONS;++i) {
        unsigned digits[V::DIMENSIONS]{};
        digits[i]=radix;
        if(V::ENCODE(digits,out)||out!=99u)return false;
    }
    return true;
}
int main() {
    if(!regression<R::TRIANGULAR_VARIANT_EXPRESSION>())return 1;
    if(!regression<R::QUADRATIC_VARIANT_EXPRESSION>())return 2;
    if(!regression<R::CUBIC_FACILE_CREATIVE_EXPRESSION>())return 3;
    for(unsigned offset=0;offset<=R::CAPACITY+1u;++offset)
        for(unsigned length=0;length<=R::CAPACITY+1u;++length)
            if(R::BOUNDED(offset,length)!=(offset+length<=R::CAPACITY))return 4;
    if(R::BOUNDED(~0u,1u)||R::BOUNDED(1u,~0u))return 5;
    return 0;
}
