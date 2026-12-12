// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_DYNASTIC_ORB9D.hpp"
// RULIEJEWELIE: the four exact equations of PRIMEJEWEL, grouped as JEWLA.
// M=J+L, E=J-L, J=(M+E)/2, L=(M-E)/2.
// Quartering uses two midpoint levels; mathematically equivalent to exact
// division by four, not a claim of greater accuracy than exact arithmetic.
namespace GLONASS::RULIEJEWELIE {
namespace D=::GLONASS::DYNASTIC_ORB;
namespace R=::DAVINCI::REACTOR;
using I=R::I;
struct JEWLA {
    R::ORB orb{};
    bool valid=false;
};
constexpr JEWLA make(const D::NODE& a,const D::NODE& b) noexcept {
    const auto p=D::pair(a,b);
    return {p.orb,D::verify(p)};
}
constexpr bool recover(const JEWLA& j,R::HALVES& out) noexcept {
    if(!j.valid||!R::VALID(j.orb))return false;
    const auto h=R::UNFOLD(j.orb.prime);
    if(!h.valid)return false;
    out=h;return true;
}
// All endpoints are numerators over the same positive denominator.
// Preserve the original integer endpoints at each new resolution.
// Depth d means 4^d cells; limit 14 keeps all products within signed 64 bits.
inline constexpr unsigned MAX_DEPTH=14;
struct CELL {
    I low{},high{},denominator{};
    bool valid=false;
};
constexpr CELL quarter(I a,I b,unsigned depth,unsigned index) noexcept {
    if(!R::BOUNDED(a)||!R::BOUNDED(b)||a>b||depth>MAX_DEPTH)return {};
    unsigned count=1;
    for(unsigned d=0;d<depth;++d)count*=4;
    if(index>=count)return {};
    I lo=a,hi=b,den=1;
    // Traverse base-four digits, without rounding at intermediate midpoints.
    unsigned stride=count;
    for(unsigned d=0;d<depth;++d) {
        stride/=4;
        const unsigned q=(index/stride)%4;
        const I mid=lo+hi;
        const I left=2*lo+mid, right=mid+2*hi;
        const I cuts[5]={4*lo,left,2*mid,right,4*hi};
        lo=cuts[q];hi=cuts[q+1];den*=4;
    }
    return {lo,hi,den,true};
}
// Display RGB only. A seven-band palette sampled with an exact rational
// interpolation; channels in [0,255] are not rounded until renderer admission.
// No color assignment encodes ethnicity, ancestry, authority or evidence.
struct RGB { unsigned r{},g{},b{}; };
inline constexpr RGB RAINBOW[7]={{255,0,0},{255,127,0},{255,255,0},
    {0,255,0},{0,127,255},{75,0,130},{148,0,211}};
struct COLOR { unsigned long long r{},g{},b{},denominator{}; bool valid=false; };
constexpr COLOR rainbow(unsigned index,unsigned count) noexcept {
    if(count<2||count>268435456u||index>=count)return {};
    const unsigned long long den=count-1ULL,pos=6ULL*index;
    unsigned band=static_cast<unsigned>(pos/den);
    if(band==6)return {148,0,211,1,true};
    const auto t=pos%den,u=den-t;
    const auto a=RAINBOW[band],b=RAINBOW[band+1];
    return {u*a.r+t*b.r,u*a.g+t*b.g,u*a.b+t*b.b,den,true};
}
constexpr COLOR station_color(unsigned slot) noexcept {
    if(D::region(slot)==D::REGION::UNKNOWN)return {};
    return rainbow(slot-1,10);
}
inline constexpr bool RELEASE_HOLD=true;
}
