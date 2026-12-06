// SPDX-License-Identifier: 0BSD
#include "../shared/tsar.hpp"
using T=TOOLONGA::TSAR;
using P=TOOLONGA::POLARITY;
namespace M=PRISMSCRIBING::TOOLONG::PRODUCTS::COMMONLAW_MARRIAGE;
constexpr bool zero(T::RESULT r) {
    return r.status==T::STATUS::verified && r.magnitude==0 && !r.negative;
}
constexpr bool dekATANA(T::U64 x,T::U64 y) {
    const auto baseline=P::JOIN(x,y);
    auto w=baseline;
    for(unsigned i=0;i<10;++i) {
        if(!zero(T::CANCEL(w))) return false;
        auto bad=w;
        bad.negative=bad.positive;
        if(T::CANCEL(bad).status!=T::STATUS::hold) return false;
        bad=w;
        bad.positive.first.negative=!bad.positive.first.negative;
        if(T::CANCEL(bad).status!=T::STATUS::hold) return false;
        const auto p=M::SUNDER(w.positive);
        const auto n=M::SUNDER(w.negative);
        w={n,p};
        if(!zero(T::CANCEL(w))) return false;
    }
    return M::SAME(w.positive,baseline.positive) &&
        M::SAME(w.negative,baseline.negative);
}
constexpr bool verify() {
    for(T::U64 x=0;x<32;++x) for(T::U64 y=0;y<32;++y) {
        if(!zero(T::RUN(x,y)) || !dekATANA(x,y)) return false;
    }
    return T::CONTRACT::VERIFY() &&
        T::RUN(~T::U64{0},0).status==T::STATUS::hold;
}
// Keep the compile-time probe bounded; full matrix runs through CTest.
static_assert(dekATANA(10,8));
static_assert(dekATANA(0,1));
int main() { return verify()?0:1; }
