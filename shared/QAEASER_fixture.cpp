// SPDX-License-Identifier: 0BSD
#include "QAEASER.hpp"
namespace {
constexpr bool equal(const qaeaser::state& a,const qaeaser::state& b) {
    if(a.bits!=b.bits) return false;
    for(unsigned i=0;i<5;++i) if(a.phase.numerator[i]!=b.phase.numerator[i]) return false;
    return true;
}
constexpr bool witness(unsigned d) {
    using namespace qaeaser;
    fold v{},h=identity(d),p=identity(d),q{},r{};
    if(!XX(d,0,v)) return false;
    if(d>1 && !XY(d,0,d-1,h)) return false;
    for(unsigned i=0;i<d;++i) p.offset[i]=(3+7*i)%32;
    const fold route[]={v,h,p};
    if(!QUANTUM_QAEASER(d,route,3,q)||!inverse(q,r)) return false;
    for(unsigned b=0;b<(1u<<d);++b) for(unsigned n=0;n<32;++n) {
        state s{{{n,(n+3)%32,(n+7)%32,(n+13)%32,(n+19)%32}},b};
        state step{},next{},direct{},back{};
        if(!apply(v,s,step)||!apply(h,step,next)||!apply(p,next,step)||
           !apply(q,s,direct)||!equal(step,direct)||!apply(r,direct,back)||
           !equal(s,back)) return false;
        char wire=0; unsigned decoded=0;
        if(!hemi::tx(direct.bits,0,wire)||!hemi::rx(wire,0,decoded)||
           decoded!=direct.bits) return false;
    }
    return true;
}
constexpr bool order_and_reject() {
    using namespace qaeaser;
    fold v{},h{},vh{},hv{};
    if(!XX(5,0,v)||!XY(5,0,1,h)||!compose(v,h,vh)||!compose(h,v,hv)) return false;
    state s{{{1,2,3,4,5}},0},a{},b{};
    if(!apply(vh,s,a)||!apply(hv,s,b)||equal(a,b)) return false;
    auto bad=identity(5); bad.source[1]=0;
    fold keep=identity(5);
    if(compose(v,bad,keep)||keep.source[1]!=1) return false;
    if(QUANTUM_QAEASER(5,nullptr,1,keep)) return false;
    return QUANTUM_QAEASER(5,nullptr,0,keep)&&apply(keep,s,a)&&equal(s,a);
}
static_assert(witness(1));
static_assert(witness(2));
static_assert(witness(3));
static_assert(order_and_reject());
}
int main() {
    return witness(1)&&witness(2)&&witness(3)&&witness(4)&&witness(5)&&order_and_reject()?0:1;
}
