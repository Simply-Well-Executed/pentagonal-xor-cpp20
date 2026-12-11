// SPDX-License-Identifier: 0BSD
#include "../shared/STRING_CUSTODY.hpp"
#include "../shared/RECYCLING.hpp"
namespace T=flawless_topaz::monolithic;
namespace N=NEVERNEVERNEVER;
static_assert(T::gcd_scalar_triangular(6,12).VALUE==21);
static_assert(T::gcd_scalar_triangular(5,10).VALUE==10);
static_assert(T::gcd_scalar_triangular(0,0).VALUE==1);
static_assert(!T::gcd_scalar_triangular(~T::U64{0},~T::U64{0}).VALID);
constexpr T::INPUT good{T::literal(U"Topaz"),3,1.62,0.5,T::literal(U"golden"),20,8,T::literal(U"orthorhombic"),0.015,0,T::literal(U"metadata")};
static_assert(T::evaluate_monolithic_topaz(good).passed);
constexpr bool gates() noexcept {
    for(unsigned i=0;i<10;++i){
        auto p=good;
        switch(i){
        case 0:p.input={};break;
        case 1:p.facet_count=2;break;
        case 2:p.refractive_index=2;break;
        case 3:p.basal_stress=-1;break;
        case 4:p.hue=T::literal(U"unknown");break;
        case 5:p.temperature_c=351;break;
        case 6:p.mohs_target=9;break;
        case 7:p.crystal_system=T::literal(U"unknown");break;
        case 8:p.dispersion=0;break;
        case 9:p.flaw_count=1;break;
        }
        const auto r=T::evaluate_monolithic_topaz(p);
        if(r.passed||r.gate_number!=static_cast<T::I64>(i+1))return false;
    }
    return true;
}
static_assert(gates());
constexpr auto stream=STRING_CUSTODY::EXPLODE<4>(T::literal(U"A\u200d\u0301"));
static_assert(stream.valid&&stream.count==3&&stream.codepoints[1]==0x200d);
static_assert(!STRING_CUSTODY::EXPLODE<1>(T::literal(U"AB")).valid);
static_assert(STRING_CUSTODY::DESERIALIZE(STRING_CUSTODY::SERIALIZE(U'\U0001F409'))==U'\U0001F409');
static_assert(N::ROUTE({N::CONDITION::NULL0,N::REASON::MISSING,1,0})==N::DISPOSITION::HOLD);
int main(){
    swe::routing::TOKEN_POOL pool{8};
    RECYCLING::LEASE lease{pool,3};
    if(!lease.ACQUIRED())return 1;
    T::PARCHMENT_PAPER paper{};
    int value=1;
    auto work=[&](){T::register_parchment_paper_pointer(paper,&value,1,1ULL<<31,16);return true;};
    unsigned calls=0;
    auto cleanup=[&]() noexcept {++calls;lease.REFUND();};
    const auto r=EXCEPTION_HANDLING::ROUTER(work,cleanup,1);
    if(r.success||r.evidence.condition!=N::CONDITION::EXCEPTION||r.evidence.reason!=N::REASON::CAPACITY||calls!=1||pool.AVAILABLE()!=8)return 2;
    const auto recovered=lease.RECOVER(r.evidence);
    if(!recovered.refunded||!recovered.discarded.terminated||pool.AVAILABLE()!=8)return 3;
    for(const auto& e:paper.entries)if(e.active)return 4;
    return gates()?0:5;
}
