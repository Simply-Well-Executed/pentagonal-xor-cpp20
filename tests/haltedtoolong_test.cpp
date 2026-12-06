/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/HALTEDTOOLONG.hpp"
namespace H=HALTEDTOOLONG;
constexpr bool check() {
    const auto c=H::T::SOURCE();
    for(unsigned i=0;i<c.size;++i) {
        const auto m=H::HALT(c.keys[i]);
        if(!H::VERIFY(m))return false;
        unsigned bars=0;
        for(unsigned j=0;j<4;++j) {
            const auto s=H::LANE(m.source,j),d=H::LANE(m.display,j);
            if(s==U'='){++bars;if(d!=U'\u2261')return false;}
            else if(s!=d)return false;
        }
        if(bars!=1)return false;
        for(unsigned j=0;j<i;++j)if(m.display==H::HALT(c.keys[j]).display)return false;
    }
    return c.size==12;
}
static_assert(check());
int main() {
    if(!check())return 1;
    const auto c=H::T::SOURCE();
    for(unsigned i=0;i<c.size;++i) {
        const auto m=H::HALT(c.keys[i]);
        auto x=H::TO_TOOLONG(m);
        if(!H::VERIFY(H::FROM_TOOLONG(x)))return 2;
        x.display+=swe::toolong::from_unsigned(~0ULL)+swe::toolong{1};
        if(H::FROM_TOOLONG(x).valid)return 3;
        x=H::TO_TOOLONG(m);x.source=-x.source;
        if(H::FROM_TOOLONG(x).valid)return 4;
        x=H::TO_TOOLONG(m);x.key=256;
        if(H::FROM_TOOLONG(x).valid)return 5;
    }
    return 0;
}
