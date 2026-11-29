// SPDX-License-Identifier: 0BSD
#include "../shared/reforging.hpp"
using namespace PRISMSCRIBING::TOOLONG::PRODUCTS::REFORGING;
constexpr bool verify_small() {
    for (U64 x=0;x<32;++x) for (U64 y=0;y<32;++y) {
        const auto w=KITE(x,y);
        const long long a=static_cast<long long>(x);
        const long long b=static_cast<long long>(y);
        const long long k=a*a-a-b*b+b;
        if (w.status!=STATUS::verified || w.negative!=(k<0) ||
            w.reforged!=static_cast<U64>(k<0?-k:k) ||
            w.original!=w.reforged || w.triangular!=w.reforged ||
            (w.reforged&1)) return false;
    }
    return true;
}
static_assert(verify_small());
static_assert(SEAL[16]=='S' && SEAL[19]=='C');
int main() { return verify_small()?0:1; }
