// SPDX-License-Identifier: 0BSD
#pragma once
#include "NUTMEG_TALON_PRISM.hpp"

namespace pxor::nutmeg::talon_sapphire {
namespace L=talon_lace;
namespace P=talon_prism;
namespace T=talon32;
namespace A=anena;
namespace C=lrtrl4326;
using Status=T::Status;
enum class State:unsigned { REJECTED=0, HOLD=1, TOPAZ=2, SAPPHIRE=3 };
inline constexpr unsigned proof_positions=32;
struct Receipt { State state; unsigned checked; };

// Domain-specific adaptation of SODIUM_5D's candidate vs unique-completion
// distinction, and G_SHARP TOPAZ's reversible orientation. Not a Sudoku solver.
// Each of the 32 positions has exactly one inverse under the fixed permutation.
// Caller supplies independently trusted ALPINE gate, not a self-issued authority.
constexpr Receipt prove(const u8* expected,usize en,const u8* bus,usize n,
                        unsigned budget) noexcept {
    A::head::State h{},candidate{};
    if(!L::decode_gate(expected,en,h)||!L::decode_bus(bus,n,candidate))
        return {State::REJECTED,0};
    if(!budget) return {State::HOLD,0};
    unsigned checked=0;
    for(unsigned i=0;i<proof_positions&&checked<budget;++i) {
        const unsigned source=(i/8u)*8u+7u-(i%8u);
        ++checked;
        if(expected[i]!=bus[source]) return {State::REJECTED,checked};
    }
    if(checked!=proof_positions) return {State::TOPAZ,checked};
    if(!T::T::same_head(h,candidate)) return {State::REJECTED,checked};
    return {State::SAPPHIRE,checked};
}
constexpr Status admission(Receipt r) noexcept {
    if(r.state==State::SAPPHIRE&&r.checked==proof_positions) return Status::PASS;
    if(r.state==State::HOLD||r.state==State::TOPAZ) return Status::HOLD;
    return Status::REJECTED;
}
// No publication until ingress and egress each have a complete witness.
// Original five ALPINE gates remain authoritative for the actual tick.
constexpr Status step(const u8* expected,usize en,const u8* bus,usize n,
                      unsigned permit,u8* dst,usize cap) noexcept {
    if(!dst||(n!=32&&n!=48)||cap!=n) return Status::REJECTED;
    const auto ingress=admission(prove(expected,en,bus,32,proof_positions));
    if(ingress!=Status::PASS) return ingress;
    A::head::State h{};
    if(!L::decode_gate(expected,en,h)) return Status::REJECTED;
    L::Application staged{};
    const auto s=P::step(expected,en,bus,n,permit,staged.data(),n);
    if(s!=Status::PASS) return s;
    L::Gate tail{};
    if(h.tick==~0ULL||!L::encode_gate({h.region,h.tick+1u},tail))
        return Status::REJECTED;
    const auto egress=admission(prove(tail.data(),32,staged.data(),32,proof_positions));
    if(egress!=Status::PASS) return egress;
    for(usize i=0;i<n;++i) dst[i]=staged[i];
    return Status::PASS;
}
// WHY: Bound each constant evaluation separately; preserve all R06 cases.
// R06 exhausted the compiler's constexpr evaluator, not a runtime loop.
inline constexpr C::Region fixture_region{0x0123456789abcdefULL,7,5*T::O::BANK,T::O::BANK};
constexpr bool budget_fixtures() noexcept {
    L::Gate g{}; L::Bus b{};
    if(!L::encode_gate({fixture_region,0},g)||!L::encode_bus({fixture_region,0},b)) return false;
    for(unsigned limit=0;limit<=33;++limit) {
        const auto p=prove(g.data(),32,b.data(),32,limit);
        const auto want=limit==0?State::HOLD:limit<32?State::TOPAZ:State::SAPPHIRE;
        if(p.state!=want||p.checked!=(limit<32?limit:32)) return false;
        if(admission(p)!=(limit<32?Status::HOLD:Status::PASS)) return false;
    }
    return true;
}
template<unsigned I> constexpr bool corruption_fixture() noexcept {
    L::Gate g{}; L::Bus b{};
    if(!L::encode_gate({fixture_region,0},g)||!L::encode_bus({fixture_region,0},b)) return false;
    for(unsigned bit=0;bit<8;++bit) {
        auto bad=b; bad[I]^=static_cast<u8>(1u<<bit);
        if(prove(g.data(),32,bad.data(),32,32).state!=State::REJECTED) return false;
    }
    return true;
}
template<unsigned I> struct Corruption : Corruption<I-1> {
    static_assert(corruption_fixture<I>());
};
template<> struct Corruption<0> { static_assert(corruption_fixture<0>()); };
static_assert(sizeof(Corruption<31>)>0);
constexpr bool transition_fixtures() noexcept {
    L::Gate g{}; L::Bus b{},out{};
    if(!L::encode_gate({fixture_region,0},g)||!L::encode_bus({fixture_region,0},b)) return false;
    const auto before=out;
    if(step(g.data(),32,b.data(),32,0,out.data(),32)!=Status::HOLD||
       !C::equal(before,out)||step(g.data(),32,b.data(),32,1,out.data(),32)!=Status::PASS)
        return false;
    L::Gate next{};if(!L::encode_gate({fixture_region,1},next)) return false;
    return prove(next.data(),32,out.data(),32,32).state==State::SAPPHIRE &&
           prove(g.data(),32,out.data(),32,32).state==State::REJECTED;
}
static_assert(budget_fixtures(),"SAPPHIRE comparison budgets");
static_assert(transition_fixtures(),"SAPPHIRE transition closure");
} // namespace pxor::nutmeg::talon_sapphire
