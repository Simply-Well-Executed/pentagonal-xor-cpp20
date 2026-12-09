// SPDX-License-Identifier: 0BSD
#include "../include/BOOLEANSTAR_CALCI_P3_SYMBOLIC.hpp"
namespace C=BOOLEANSTAR::CALCI;
namespace P=C::P3Experiment;
namespace S=P::Symbolic;
constexpr bool qualify() noexcept {
    if(!S::equal(S::times(S::E,S::Pi),S::monomial(P::one,1,1)))return false;
    if(!S::equal(S::times(S::Pi,S::E),S::monomial(P::one,1,1)))return false;
    auto sum=S::plus(S::E,S::Pi);
    auto diff=S::plus(S::E,S::minus(S::Pi));
    if(!S::equal(S::times(sum,diff),
        S::plus(S::monomial(P::one,2,0),S::monomial({-1,1,true},0,2))))return false;
    if(!S::equal(S::times(sum,sum),S::plus(
        S::plus(S::monomial(P::one,2,0),S::monomial({2,1,true},1,1)),
        S::monomial(P::one,0,2))))return false;
    if(S::valid(S::times(S::monomial(P::one,8,0),S::Pi)))return false;
    if(S::valid(S::plus(S::constant({C::limit,1,true}),S::unit)))return false;
    S::Element x{S::unit,S::constant(P::v)};
    S::Inverse inv{};
    if(S::invert(x,S::k_e,inv)!=S::State::formal_exact||
       inv.real_nonzero_certified||
       !S::equal(inv.denominator,S::plus(S::unit,S::monomial({-1,16,true},2,0))))return false;
    if(S::invert(x,S::k_pi,inv)!=S::State::formal_exact||
       !S::equal(inv.denominator,S::plus(S::unit,S::monomial({-1,16,true},0,2))))return false;
    if(S::invert(x,S::k_3pi,inv)!=S::State::formal_exact||
       !S::equal(inv.denominator,S::plus(S::unit,S::monomial({-9,16,true},0,2))))return false;
    if(S::invert(x,S::k_i,inv)!=S::State::formal_exact||
       !inv.real_nonzero_certified||
       !S::equal(inv.denominator,S::constant({17,16,true})))return false;
    if(S::invert(x,S::k_p,inv)!=S::State::formal_exact||
       !inv.real_nonzero_certified||
       !S::equal(inv.denominator,S::constant({7,16,true})))return false;
    if(S::invert(x,S::k_v,inv)!=S::State::formal_exact||
       !inv.real_nonzero_certified||
       !S::equal(inv.denominator,S::constant({255,256,true})))return false;
    if(S::invert({S::E,S::unit},S::k_e,inv)!=S::State::singular)return false;
    if(S::invert({S::Pi,S::unit},S::k_pi,inv)!=S::State::singular)return false;
    if(S::invert({S::unit,S::nil},S::bad_poly(),inv)!=S::State::invalid)return false;
    if(S::invert({S::monomial(P::one,8,0),S::nil},S::k_i,inv)!=S::State::hold)return false;
    return S::certified_nonzero(S::plus(S::E,S::Pi)) &&
           !S::certified_nonzero(diff) && !S::certified_nonzero(S::nil);
}
// Runtime to avoid imposing a large constexpr step budget on native MSVC.
int main(){return qualify()?0:1;}
