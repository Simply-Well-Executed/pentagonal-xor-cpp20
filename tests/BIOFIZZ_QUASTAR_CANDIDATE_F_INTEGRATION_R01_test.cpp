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
namespace T=M::T;using U=M::U;using W=M::W;using F=M::Wireless;
static_assert(sizeof(U)==8&&sizeof(W)==8);
constexpr U domain[9]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,1ULL<<63ULL,~0ULL};
constexpr U oracle[9][9]={{},{0ULL,0ULL,4ULL,5ULL},{},{},{},{},{},{},{}};
constexpr M::Request fixture() noexcept {
 M::Request i{};
 i.operation=M::Operation::beacon_ka;i.from=F::n;i.to=F::b;i.prime_magnitude=23LL;
 i.poles[0]=M::Pole::north;i.poles[1]=M::Pole::east;i.poles[2]=M::Pole::south;
 i.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 i.reception.cycle=2ULL;i.reception.source=34ULL;i.reception.reference_source=35ULL;i.reception.integrity_source=36ULL;
 i.reception.reference=M::Reference::ground;i.reception.integrity=M::Integrity::declared_valid;
 i.reception.tolerance=2LL;
 i.reception.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 T::Payload p{44ULL,2ULL,2ULL,{10ULL,15ULL}};
 T::encode(p,i.reception.frame);
 i.energy={2ULL,3ULL,4ULL,5ULL,T::Mode::powered,T::Supply::battery_dc,T::Ground::bonding_reported,
 T::ESD::none_reported,{1000LL,10ULL},{300LL,11ULL},{1100LL,12ULL},{50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return i;
}

// Selected field comparison, not a full object/padding comparison.
constexpr bool same(const M::Witness& a,const M::Witness& b) noexcept {
 return a.source.from==b.source.from&&a.source.to==b.source.to&&
 a.source.reception.residual==b.source.reception.residual&&
 a.route.mode==b.route.mode&&a.route.phase.from==b.route.phase.from&&
 a.route.phase.to==b.route.phase.to&&a.route.phase.derived==b.route.phase.derived&&
 a.route.phase.numeric_defined==b.route.phase.numeric_defined&&
 a.route.has_phase==b.route.has_phase&&a.route.intentional_tx_model==b.route.intentional_tx_model&&
 a.admission.target==b.admission.target&&a.admission.decoded_valid==b.admission.decoded_valid&&
 a.admission.payload_eligible==b.admission.payload_eligible&&
 a.admission.prominence.ratio.n==b.admission.prominence.ratio.n&&
 a.admission.prominence.ratio.d==b.admission.prominence.ratio.d&&
 a.energy.disposition==b.energy.disposition&&a.payload_eligible==b.payload_eligible&&
 a.modeled_cast==b.modeled_cast;
}
constexpr bool corpus(U first) noexcept {
 if(first>=9ULL)return false;
 M::Witness seed{};
 if(!M::evaluate(fixture(),seed)||!seed.modeled_cast)return false;
 U accepted=0ULL,rejected=0ULL,casts=0ULL,a_count=0ULL,ac_count=0ULL;
 for(U k=0ULL;k<9ULL;++k)for(U j=0ULL;j<9ULL;++j)for(U s=0ULL;s<2ULL;++s){
  const U i=(first+k)%9ULL;
  auto in=fixture();in.from=static_cast<F>(domain[i]);in.to=static_cast<F>(domain[j]);
  in.reception.residual=s==0ULL?0LL:-1LL;
  auto out=seed;
  const U expected=oracle[i][j];
  const bool ok=M::evaluate(in,out);
  if(ok!=(expected!=0ULL))return false;
  if(!ok){++rejected;if(!same(out,seed))return false;continue;}
  ++accepted;
  if(expected==4ULL)++a_count;else if(expected==5ULL)++ac_count;else return false;
  const bool eligible=s==0ULL;
  if(out.modeled_cast)++casts;
  if(out.source.from!=in.from||out.source.to!=in.to||
     out.source.reception.residual!=in.reception.residual||
     out.route.mode!=M::Operation::beacon_ka||out.route.phase.from!=in.from||
     out.route.phase.to!=in.to||U(out.route.phase.derived)!=expected||
     out.route.phase.numeric_defined||!out.route.has_phase||!out.route.intentional_tx_model||
     out.admission.target!=(eligible?M::Target::bullseye:M::Target::bullhorn)||
     !out.admission.decoded_valid||out.admission.payload_eligible!=eligible||
     out.admission.prominence.ratio.n!=90LL||out.admission.prominence.ratio.d!=15LL||
     out.energy.disposition!=T::Disposition::review||out.payload_eligible!=eligible||
     out.modeled_cast!=eligible)return false;
 }
 return accepted==4ULL&&rejected==158ULL&&casts==2ULL&&a_count==2ULL&&ac_count==2ULL;
}
static_assert(!T::KEYSVINLINE_NUMERIC_DEFINED&&M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED);
static_assert(corpus(0ULL));
}
int main(){
 volatile U start=0ULL;
 return corpus(start%9ULL)?0:1;
}
