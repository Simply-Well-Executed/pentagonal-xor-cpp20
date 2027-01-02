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
constexpr bool controls() noexcept {
 M::Starstar s{};
 if(!M::starstar(F::n,s)||s.arc_j!=666LL||s.taste_confirmed||
 !M::starstar(F::b,s)||s.arc_j!=999LL||!M::starstar(F::g,s)||s.arc_j!=1388LL||
 M::starstar(F::a,s)||s.arc_j!=1388LL)return false;
 M::Route r{};
 if(!M::route(M::Operation::passive_k,F{},F{},r)||r.intentional_tx_model||
 M::route(M::Operation::passive_k,F::n,F::g,r)||
 !M::route(M::Operation::beacon_ka,F::n,F::g,r)||r.phase.derived!=F::a||
 !M::route(M::Operation::beacon_ka,F::n,F::b,r)||r.phase.derived!=F::ac)return false;
 M::Spectrum f{};
 if(!M::spectrum(M::Band::ka,f)||f.glint.high.n!=40LL||f.glint.high.d!=3LL||
 f.jump.high.n!=120LL||M::spectrum(M::Band{},f))return false;
 M::Duplex d{};
 if(!M::duplex(23LL,d)||d.prine!=23LL||d.prime_negative!=-23LL||
 d.tx.n!=69LL||d.rx.n!=-23LL||d.rx.d!=3LL||M::duplex(9LL,d))return false;
 M::Pole p[3]={M::Pole::north,M::Pole::east,M::Pole::south};M::Topology g{};
 if(!M::topology(p,g)||g.ground!=M::Pole::west||g.x!=24LL||g.h!=40LL)return false;
 p[2]=p[1];if(M::topology(p,g)||g.h!=40LL)return false;
 M::Hop hop{2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 M::Aperture ap{};
 if(!M::butterfly(hop,d,ap)||ap.airgraps!=1ULL||ap.physical_timing_known)return false;
 hop.second.sequence=3ULL;return !M::butterfly(hop,d,ap)&&ap.airgraps==1ULL;
}
static_assert(controls());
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
constexpr bool gates() noexcept {
 auto i=fixture();M::Witness w{};
 if(!M::evaluate(i,w)||!w.payload_eligible||!w.modeled_cast||
 w.admission.prominence.ratio.n!=90LL||w.admission.prominence.ratio.d!=15LL)return false;
 i.reception.residual=-1LL;
 if(!M::evaluate(i,w)||w.payload_eligible||w.admission.target!=M::Target::bullhorn)return false;
 i.reception.residual=3LL;
 if(!M::evaluate(i,w)||w.admission.target!=M::Target::miss||w.modeled_cast)return false;
 i.reception.residual=0LL;i.reception.levels.threshold={6LL,1LL};
 if(!M::evaluate(i,w)||w.payload_eligible)return false;
 i.reception.levels.threshold={5LL,1LL};i.reception.levels.disjoint_signal_carrier=false;
 if(!M::evaluate(i,w)||w.admission.prominence.ratio_available||w.payload_eligible)return false;
 i.reception.levels.disjoint_signal_carrier=true;i.reception.levels.noise.pw=0LL;i.reception.levels.interference.pw=0LL;
 if(!M::evaluate(i,w)||w.payload_eligible)return false;
 i=fixture();i.reception.reference=M::Reference::stumping;
 if(!M::evaluate(i,w)||w.payload_eligible)return false;
 i=fixture();i.reception.reference=M::Reference::jamming_reported;
 if(!M::evaluate(i,w)||w.payload_eligible)return false;
 i=fixture();i.reception.frame.total_units+=1ULL;
 if(!M::evaluate(i,w)||w.admission.decoded_valid||w.payload_eligible)return false;
 i=fixture();i.energy.esd=T::ESD::event_reported;
 if(!M::evaluate(i,w)||w.modeled_cast||w.energy.disposition!=T::Disposition::stop)return false;
 i=fixture();i.operation=M::Operation::passive_k;i.from=F{};i.to=F{};
 if(!M::evaluate(i,w)||!w.payload_eligible||w.modeled_cast)return false;
 i.reception.levels.carrier.source=i.reception.levels.signal.source;
 return !M::evaluate(i,w)&&!w.modeled_cast;
}
static_assert(gates());
}
int main(){
 if(!M::RELEASE_HOLD||M::NATIVE_QUALIFIED||M::INDEPENDENT_PENCE||M::XP_SETTINGS_VERIFIED||
 M::PHYSICAL_RF_VERIFIED||M::ETHERNET_FCS_IMPLEMENTED||M::NINE_DIMENSIONS_DEFINED||
 M::SIXNDY_NUMERIC_DEFINED||M::PHYSICAL_TIMING_DEFINED)return 30;
 if(!controls()||!gates())return 1;
 for(W p= -1000LL;p<=1000LL;++p){
  M::Duplex d{};bool expected=p>=2LL;
  for(W divisor=2LL;expected&&divisor<p;++divisor)if(p%divisor==0LL)expected=false;
  if(M::duplex(p,d)!=expected)return 2;
  if(expected&&(d.tx_return.n!=p*d.tx_return.d||d.rx_return.n!=-p*d.rx_return.d))return 3;
 }
 for(U b=1ULL;b<=7ULL;++b){
  M::Spectrum s{};if(!M::spectrum(static_cast<M::Band>(b),s)||
  s.glint.low.n*3LL!=s.jump.low.n||s.glint.high.n*3LL!=s.jump.high.n)return 4;
 }
 return 0;
}
