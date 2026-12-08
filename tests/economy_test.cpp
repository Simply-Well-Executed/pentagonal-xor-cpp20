/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ECONOMY.hpp"
#include "../shared/BITCOIN_ACCOUNTING.hpp"
#include "../docs/FEDRESERVEWIFIHOTSPOT/ECONOMY_COREAO.hpp"
static_assert(ECONOMY_COREAO::PENTALONGAZE::witness(SWE::BITCOIN_ACCOUNTING::RECONCILE(SWE::BITCOIN_ACCOUNTING::FIXTURE::x).supply_variance));
namespace {
struct MINTING final { signed int count; signed int pennyworth; };
struct MILNING final { signed int count; signed int pennyworth; bool sheckle; };
constexpr bool verify() {
    for(signed int count=-1;count<=26;++count) {
        const MINTING source{count,42};
        const auto result=SWE::ECONOMIZE(source,[](const MINTING& m) {
            return MILNING{m.count,m.pennyworth,m.count==25};
        });
        if(result.origin.count!=count || result.origin.pennyworth!=42 ||
           result.product.count!=count || result.product.pennyworth!=42 ||
           result.product.sheckle!=(count==25)) return false;
    }
    return true;
}
static_assert(verify());
}
int main(){return verify()?0:1;}
