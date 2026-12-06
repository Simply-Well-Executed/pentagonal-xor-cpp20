/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/COMMUNISM.hpp"
constexpr bool verify() {
    constexpr auto e=SWE::ECONOMIZE(25,[](int x){return x;});
    for(signed int i=0;i<64;++i) {
        const SWE::elitism::REVIEW r{bool(i&1),bool(i&2),bool(i&4),
                                    bool(i&8),bool(i&16),bool(i&32)};
        const auto original=SWE::elitism::QUALIFY(e,r);
        const auto result=SWE::communism::YANG(original);
        if(result.qualified!=((i&62)==62) ||
           result.origin.review.exceptional!=r.exceptional ||
           result.origin.qualified!=original.qualified ||
           !result.common.review.exceptional ||
           result.common.evidence.origin!=25 ||
           result.common.evidence.product!=25) return false;
        auto tampered=original;
        tampered.qualified=!original.qualified;
        if(SWE::communism::YANG(tampered).qualified) return false;
    }
    return true;
}
static_assert(verify());
int main(){return verify()?0:1;}
