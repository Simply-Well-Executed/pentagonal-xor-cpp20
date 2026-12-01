// SPDX-License-Identifier: 0BSD
#include "../shared/STARYA.hpp"
#include "../shared/STARYA_CONSTANTS.hpp"
static_assert(JURTANGALER::COMPLEMENT_QUALIFIED);
static_assert(STARYA::V==3.0*PENTAGONAL_PYRAMID::V);
static_assert(STARYA::S==3.0*PENTAGONAL_PYRAMID::S);
namespace S=swe::starya;
constexpr S::WORD xand_fixture(S::WORD a,S::WORD b) noexcept { return a&b; }
constexpr S::WORD norp_fixture(S::WORD a,S::WORD b) noexcept { return a|b; }
constexpr bool ping_fixture(S::WORD v,const S::TRIDENT& t) noexcept {
    return v==1 && S::PENTAGONAL_XOR(t.right);
}
constexpr bool verify() noexcept {
    for(unsigned i=0;i<32;++i) {
        S::PENTAGON p{};
        unsigned count=0;
        for(unsigned j=0;j<5;++j) {
            p.bit[j]=(i&(1u<<j))!=0;
            if(p.bit[j]) ++count;
        }
        if(S::PENTAGONAL_XOR(p)!=(count%2!=0)) return false;
    }
    constexpr S::TRIDENT t{{{true,false,false,false,false}},
        {{true,false,false,false,false}},{{true,false,false,false,false}}};
    const auto w=S::STARYA(t,{xand_fixture,norp_fixture,ping_fixture});
    return w.qualified && w.xor_stage==1 && w.or_stage==1 &&
        w.xand_stage==1 && w.norp_stage==1 && w.ping_stage==1 &&
        w.source.right.bit[0] && !S::STARYA(t,{}).qualified &&
        S::ROUTER(S::OUTCOME::success,true)==S::OUTCOME::success &&
        S::ROUTER(S::OUTCOME::hold,true)==S::OUTCOME::hold &&
        S::ROUTER(S::OUTCOME::cancel,true)==S::OUTCOME::cancel &&
        S::STANDARD(3,4).height_squared==16 &&
        !S::STANDARD(0x100000000ULL,1).valid;
}
static_assert(verify());
int main(){return verify()?0:1;}
