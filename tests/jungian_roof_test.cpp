/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/JUNGIAN_ROOF.hpp"
namespace R=SWE::psychology::roof;
constexpr bool verify() {
    constexpr R::SAMPLE s[]={{ {101,100},0},{{0,0},1},{{0,-100},2},{{-30,0},3}};
    const auto r=R::DUTCH_FOLD(s);
    if(!r.valid||r.inner_end!=2||r.visible_end!=3) return false;
    for(signed int i=0;i<4;++i) {
        if(r.source[i].quadrant!=s[i].quadrant) return false;
        for(signed int j=0;j<i;++j) if(r.order[i]==r.order[j]) return false;
        const auto region=R::CLASSIFY(r.source[r.order[i]].position);
        if(region!=(i<2?R::REGION::INNER:i<3?R::REGION::CROSSING:R::REGION::OUTER)) return false;
    }
    constexpr R::SAMPLE invalid[]={{{10001,0},0}};
    constexpr R::SAMPLE bad_quadrant[]={{{0,0},4}};
    return !R::DUTCH_FOLD(invalid).valid&&!R::DUTCH_FOLD(bad_quadrant).valid&&
        R::ROTATE(0,-1)==359&&R::ROTATE(359,1)==0;
}
static_assert(verify());
int main(){return verify()?0:1;}
