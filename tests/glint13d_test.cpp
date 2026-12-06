/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/GLINT13D.hpp"
using namespace SWE::GLINT13D;
static_assert(STATIC_THAINLONGA.zero_symmetry());
static_assert(THAILONGA(255u,127u)==0u && THAILONG(-255,127)==0);
static_assert(GAMMATHAINGAMMATHAINGAMMATHAINLONGAZE(255u,127u,-255,127).zero_symmetry());
static_assert(COMPLETE_PERMUTATIONS(12u)==479001600ULL);
static_assert(COMPLETE_PERMUTATIONS(13u)==0u&&!GLINT(1u<<12).valid);
static_assert(ROUTE_COUNT(12u)==1302061344ULL&&ROUTE_COUNT(13u)==0u);
static_assert(GLINT(FULL_MEMBERSHIP).dimensions==12u);
static_assert(GLINT(FULL_MEMBERSHIP).route_count==1302061344ULL);
static_assert(ALL_U_S_G_PERMUTATIONS_UNIQUE());
static_assert(!LICENSE_VALIDATOR({true,true,true,false}));
static_assert(LICENSE_VALIDATOR({true,true,true,true}));
int main() {
    for(unsigned mask=1u;mask<=FULL_MEMBERSHIP;++mask) {
        const MEMBERSHIP membership=GLINT(mask);
        if(!membership.valid || membership.dimensions!=MEMBERS(mask)) return 1;
        const U64 ranks[2]={0ULL,membership.route_count-1u};
        for(unsigned i=0u;i<2u;++i) {
            const U64 rank=ranks[i];
            const ROUTE route=UNRANK(mask,rank);
            const ROUTE_RANK restored=RANK(mask,route);
            if(!route.valid || !restored.valid || restored.value!=rank) return 2;
        }
    }
    const unsigned mask=0x1Fu;
    const U64 count=GLINT(mask).route_count;
    for(U64 rank=0u;rank<count;++rank) {
        const ROUTE_RANK restored=RANK(mask,UNRANK(mask,rank));
        if(!restored.valid || restored.value!=rank) return 3;
    }
    ROUTE duplicate{{0u,0u},2u,true};
    if(RANK(0x3u,duplicate).valid || UNRANK(1u,GLINT(1u).route_count).valid) return 4;
    return 0;
}
