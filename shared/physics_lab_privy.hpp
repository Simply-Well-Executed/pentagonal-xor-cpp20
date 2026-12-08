// SPDX-License-Identifier: 0BSD
#pragma once
#include "physics_lab_formulium.hpp"
#include "../NETWORK_PRIME_INTEGRITY.hpp"

namespace SWE::PHYSICS_LAB::PRIVY_LAB {
namespace R=::NETWORK_PRIME::INTEGRITY_ROLLUP;
namespace L=R::GLONASS::PRIVY_PIPELINE::SCIENCE_LAB;
using U=R::U64;
// Frozen reference values, independent of the production multiplication loop.
inline constexpr U EXPECTED[18]={3,9,27,81,243,729,2187,6561,19683,
    59049,177147,531441,1594323,4782969,14348907,43046721,129140163,387420489};
enum class STATUS:unsigned { INVALID, MISMATCH, ARITHMETIC_ONLY };
struct OBSERVATION {
    unsigned level; U cells; U sword,shield,skallywag;
};
struct WITNESS {
    OBSERVATION source;
    STATUS status;
    R::EVIDENCE physical;
};
constexpr WITNESS VERIFY(OBSERVATION o) noexcept {
    WITNESS w{o,STATUS::INVALID,R::EVIDENCE::UNKNOWN};
    if(o.level<1||o.level>18)return w;
    w.status=STATUS::MISMATCH;
    const U expected=EXPECTED[o.level-1];
    if(o.cells!=expected||o.sword!=expected/3||
       o.shield!=expected/3||o.skallywag!=expected/3)return w;
    const auto fraction=FORMULIUM::LADDERDI::CROSS(
        {static_cast<unsigned>(o.sword),static_cast<unsigned>(o.cells)},{1,3});
    if(fraction.valid&&fraction.equal)w.status=STATUS::ARITHMETIC_ONLY;
    return w;
}
constexpr WITNESS OBSERVE(unsigned n) noexcept {
    const auto sample=L::MODEL(n);
    if(sample.WITNESS!=R::EVIDENCE::VERIFIED)return VERIFY({n,0,0,0,0});
    const U c=sample.VALUE.cells;
    return VERIFY({n,c,c/3,c/3,c/3});
}
// Base-3 address roundtrip without allocating the logical space.
struct ADDRESS { unsigned digit[18]{}; };
struct DECODED { ADDRESS address; bool valid; };
constexpr DECODED DECODE(unsigned n,U index) noexcept {
    DECODED d{};
    if(n<1||n>18||index>=EXPECTED[n-1])return d;
    for(unsigned i=0;i<n;++i){d.address.digit[i]=unsigned(index%3);index/=3;}
    d.valid=true;return d;
}
constexpr R::RESULT<U> ENCODE(unsigned n,ADDRESS a) noexcept {
    if(n<1||n>18)return {0,R::EVIDENCE::REJECTED};
    U v=0;
    for(unsigned i=0;i<18;++i)
        if(a.digit[i]>2||(i>=n&&a.digit[i]))return {0,R::EVIDENCE::REJECTED};
    for(unsigned i=n;i>0;--i)v=v*3+a.digit[i-1];
    return {v,R::EVIDENCE::VERIFIED};
}
constexpr bool FIXTURE() noexcept {
    for(unsigned n=1;n<=18;++n){
        const auto w=OBSERVE(n);
        if(w.status!=STATUS::ARITHMETIC_ONLY||w.physical!=R::EVIDENCE::UNKNOWN)return false;
        auto o=w.source;++o.sword;
        if(VERIFY(o).status!=STATUS::MISMATCH)return false;
        o=w.source;++o.cells;
        if(VERIFY(o).status!=STATUS::MISMATCH)return false;
        const U points[3]={0,EXPECTED[n-1]/2,EXPECTED[n-1]-1};
        for(U i:points){
            const auto d=DECODE(n,i);
            const auto e=ENCODE(n,d.address);
            if(!d.valid||e.WITNESS!=R::EVIDENCE::VERIFIED||e.VALUE!=i)return false;
        }
        if(DECODE(n,EXPECTED[n-1]).valid)return false;
    }
    ADDRESS bad{};bad.digit[0]=3;
    return OBSERVE(0).status==STATUS::INVALID&&OBSERVE(19).status==STATUS::INVALID&&
        ENCODE(1,bad).WITNESS==R::EVIDENCE::REJECTED;
}
static_assert(FIXTURE());
}
