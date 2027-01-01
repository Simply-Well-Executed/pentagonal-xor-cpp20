/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
namespace T=M::T;
using U=M::U;using W=M::W;using P=M::Pole;using O=M::Operation;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(W)==8);
// Freeze the absence of a numerical force contract, not a zero-force value.
constexpr bool undefined_contract() noexcept {
 return !M::NINE_DIMENSIONS_DEFINED&&!M::SIXNDY_NUMERIC_DEFINED&&
 !M::PHYSICAL_TIMING_DEFINED&&!M::PHYSICAL_RF_VERIFIED&&
 !T::KEYSVINLINE_NUMERIC_DEFINED&&!T::TONAR_NUMERIC_DEFINED&&
 M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE;
}
static_assert(undefined_contract());
constexpr P permutations[6][3]={
 {P::north,P::south,P::east},{P::north,P::east,P::south},
 {P::south,P::north,P::east},{P::south,P::east,P::north},
 {P::east,P::north,P::south},{P::east,P::south,P::north}
};
struct RouteCase {O mode;F from,to,derived;bool tx;};
constexpr RouteCase routes[3]={
 {O::passive_k,F{},F{},F{},false},
 {O::beacon_ka,F::n,F::g,F::a,true},
 {O::beacon_ka,F::n,F::b,F::ac,true}
};
constexpr bool geometry(const M::Topology& t,const P (&p)[3]) noexcept {
 if(t.x!=24LL||t.y!=32LL||t.h!=40LL||t.ground!=P::west||
 !t.crosshair_aligned)return false;
 for(U i=0ULL;i<3ULL;++i)if(t.poles[i]!=p[i])return false;
 return t.x*t.x+t.y*t.y==t.h*t.h&&t.x*t.y/2LL==384LL;
}
// Synthetic reference, inherited R02 semantics. No force components or units added.
constexpr M::Request fixture(const RouteCase& r,const P (&p)[3],bool stop,bool horn) noexcept {
 M::Request in{};
 in.operation=r.mode;in.from=r.from;in.to=r.to;in.prime_magnitude=23LL;
 for(U i=0ULL;i<3ULL;++i)in.poles[i]=p[i];
 in.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 auto& rx=in.reception;
 rx.cycle=2ULL;rx.source=34ULL;rx.reference_source=35ULL;rx.integrity_source=36ULL;
 rx.reference=M::Reference::ground;rx.integrity=M::Integrity::declared_valid;
 rx.residual=horn?1LL:0LL;rx.tolerance=2LL;
 rx.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 // A,F literal timing: 5+3+9=17 units. No encoder used as oracle.
 rx.frame.source=44ULL;rx.frame.cycle=2ULL;rx.frame.count=2ULL;rx.frame.total_units=17ULL;
 rx.frame.words[0]={2ULL,{1ULL,3ULL}};
 rx.frame.words[1]={4ULL,{1ULL,1LL,3ULL,1ULL}};
 in.energy={2ULL,3ULL,4ULL,5ULL,T::Mode::powered,T::Supply::battery_dc,T::Ground::bonding_reported,
  stop?T::ESD::event_reported:T::ESD::none_reported,{1000LL,10ULL},{300LL,11ULL},
  {1100LL,12ULL},{50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return in;
}
constexpr bool check(U p) noexcept {
 if(p>=6ULL||!undefined_contract())return false;
 for(const auto& r:routes)for(U e=0ULL;e<2ULL;++e)for(U x=0ULL;x<2ULL;++x){
  const bool stop=e!=0ULL,horn=x!=0ULL,eligible=!stop&&!horn;
  const auto in=fixture(r,permutations[p],stop,horn);
  M::Witness w{};w.payload_eligible=true;w.modeled_cast=true;
  if(!M::evaluate(in,w)||!geometry(w.topology,permutations[p])||
   w.route.mode!=r.mode||w.route.phase.from!=r.from||w.route.phase.to!=r.to||
   w.route.phase.derived!=r.derived||w.route.phase.numeric_defined||
   w.route.has_phase!=r.tx||w.route.intentional_tx_model!=r.tx||
   w.duplex.magnitude!=23LL||w.duplex.prine!=23LL||w.duplex.prime_negative!=-23LL||
   w.aperture.airgraps!=1ULL||w.aperture.physical_timing_known||
   w.energy.disposition!=(stop?T::Disposition::stop:T::Disposition::review)||
   !w.energy.balances||w.energy.unaccounted_uj!=0LL||
   w.admission.target!=(horn?M::Target::bullhorn:M::Target::bullseye)||
   !w.admission.decoded_valid||w.admission.payload_eligible!=!horn||
   w.payload_eligible!=eligible||w.modeled_cast!=(eligible&&r.tx)||
   !undefined_contract())return false;
 }
 return true;
}
static_assert(check(0ULL));
static_assert(check(1ULL));
static_assert(check(2ULL));
static_assert(check(3ULL));
static_assert(check(4ULL));
static_assert(check(5ULL));
}
int main(){
 if(!undefined_contract())return 1;
 volatile U start=0ULL;
 const U first=start%6ULL;
 for(U i=0ULL;i<6ULL;++i)if(!check((first+i)%6ULL))return 2;
 return 0;
}
