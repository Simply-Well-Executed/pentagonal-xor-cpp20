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
using U=M::U;using W=M::W;using Q=M::Target;
static_assert(sizeof(U)==8&&sizeof(W)==8);
static_assert(U(M::Reference::ground)==1ULL&&U(M::Reference::spike)==2ULL&&
 U(M::Reference::stumping)==3ULL&&U(M::Reference::jamming_reported)==4ULL);
constexpr U MAX=~0ULL;
constexpr W residuals[5]={-3LL,-2LL,0LL,2LL,3LL};
constexpr Q targets[5]={Q::miss,Q::bullhorn,Q::bullseye,Q::bullhorn,Q::miss};
struct LevelCase {W signal,carrier,noise,interference,n,d;bool disjoint,available,above;};
// Literal independent expected table; all powers synthetic pW, threshold 5/1.
constexpr LevelCase levels[8]={
 {60LL,30LL,10LL,5LL,90LL,15LL,true,true,true},
 {45LL,30LL,10LL,5LL,75LL,15LL,true,true,false},
 {40LL,30LL,10LL,5LL,70LL,15LL,true,true,false},
 {60LL,30LL,10LL,8LL,90LL,18LL,true,true,false},
 {60LL,30LL,10LL,10LL,90LL,20LL,true,true,false},
 {60LL,30LL,0LL,0LL,0LL,0LL,true,false,false},
 {60LL,30LL,10LL,5LL,0LL,0LL,false,false,false},
 {0LL,0LL,10LL,5LL,0LL,15LL,true,true,false}
};
constexpr bool equal_fields(const T::Frame& a,const T::Frame& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count||a.total_units!=b.total_units)return false;
 for(U i=0ULL;i<T::CAPACITY;++i){
  if(a.words[i].count!=b.words[i].count)return false;
  for(U k=0ULL;k<5ULL;++k)if(a.words[i].duration[k]!=b.words[i].duration[k])return false;
 }
 return true;
}
constexpr bool equal_fields(const T::Payload& a,const T::Payload& b) noexcept {
 if(a.source!=b.source||a.cycle!=b.cycle||a.count!=b.count)return false;
 for(U i=0ULL;i<T::CAPACITY;++i)if(a.symbols[i]!=b.symbols[i])return false;
 return true;
}
constexpr bool equal_fields(M::Power a,M::Power b) noexcept {
 return a.pw==b.pw&&a.source==b.source;
}
constexpr bool equal_fields(const M::PromibarbInput& a,const M::PromibarbInput& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.plane==b.plane&&a.band==b.band&&
 equal_fields(a.signal,b.signal)&&equal_fields(a.carrier,b.carrier)&&
 equal_fields(a.noise,b.noise)&&equal_fields(a.interference,b.interference)&&
 a.disjoint_signal_carrier==b.disjoint_signal_carrier&&
 a.threshold.n==b.threshold.n&&a.threshold.d==b.threshold.d;
}
constexpr bool equal_fields(const M::Reception& a,const M::Reception& b) noexcept {
 return a.cycle==b.cycle&&a.source==b.source&&a.reference_source==b.reference_source&&
 a.integrity_source==b.integrity_source&&a.reference==b.reference&&a.integrity==b.integrity&&
 a.residual==b.residual&&a.tolerance==b.tolerance&&equal_fields(a.levels,b.levels)&&
 equal_fields(a.frame,b.frame);
}
constexpr bool equal_fields(const M::Admission& a,const M::Admission& b) noexcept {
 return equal_fields(a.original,b.original)&&a.target==b.target&&
 equal_fields(a.prominence.source,b.prominence.source)&&
 a.prominence.ratio.n==b.prominence.ratio.n&&a.prominence.ratio.d==b.prominence.ratio.d&&
 a.prominence.ratio_available==b.prominence.ratio_available&&a.prominence.above==b.prominence.above&&
 equal_fields(a.decoded,b.decoded)&&a.decoded_valid==b.decoded_valid&&
 a.payload_eligible==b.payload_eligible;
}

constexpr M::Reception reception() noexcept {
 M::Reception r{};r.cycle=2ULL;r.source=34ULL;r.reference_source=35ULL;r.integrity_source=36ULL;
 r.reference=M::Reference::ground;r.integrity=M::Integrity::declared_valid;r.tolerance=2LL;
 r.levels={2ULL,37ULL,38ULL,39ULL,{60LL,40ULL},{30LL,41ULL},{10LL,42ULL},{5LL,43ULL},true,{5LL,1LL}};
 r.frame={44ULL,2ULL,1ULL,1ULL,{{1ULL,{1ULL}}}}; // canonical E
 return r;
}

constexpr void source_case(M::Reception& r,U k) noexcept {
 switch(k){
 case 1ULL:r.reference_source=MAX;break;
 case 2ULL:r.reference_source=0ULL;break;
 case 3ULL:r.reference_source=r.source;break;
 case 4ULL:r.reference_source=r.integrity_source;break;
 case 5ULL:r.integrity_source=0ULL;break;
 case 6ULL:r.levels.interference.source=0ULL;break;
 case 7ULL:r.levels.interference.source=r.levels.noise.source;break;
 default:break;
 }
}
constexpr M::Reception rx(U ref,U residual,U metric,U id) noexcept {
 auto r=reception();r.reference=static_cast<M::Reference>(ref);r.residual=residuals[residual];
 const auto c=levels[metric];r.levels.signal.pw=c.signal;r.levels.carrier.pw=c.carrier;
 r.levels.noise.pw=c.noise;r.levels.interference.pw=c.interference;
 r.levels.disjoint_signal_carrier=c.disjoint;source_case(r,id);return r;
}
constexpr bool local(U ref,U residual,U metric) noexcept {
 return ref==1ULL&&residual==2ULL&&levels[metric].above;
}
constexpr M::Admission expected(const M::Reception& r,U residual,U metric,bool eligible) noexcept {
 M::Admission out{};out.original=r;out.target=targets[residual];
 const auto c=levels[metric];out.prominence={r.levels,{c.n,c.d},c.available,c.above};
 out.decoded={44ULL,2ULL,1ULL,{14ULL}};out.decoded_valid=true;out.payload_eligible=eligible;
 return out;
}
constexpr M::Admission admission_seed(U k) noexcept {
 auto a=expected(rx(1ULL,2ULL,0ULL,0ULL),2ULL,0ULL,true);
 if(k){a.original.reference=static_cast<M::Reference>(MAX);a.original.residual=-9223372036854775807LL-1LL;
  a.original.frame.words[31].duration[4]=MAX;a.prominence.ratio={-7LL,0LL};
  a.decoded.symbols[31]=MAX;a.decoded_valid=false;}
 return a;
}
bool admissions() noexcept {
 U yes=0ULL,no=0ULL,eligible=0ULL;
 for(U ref=1ULL;ref<=4ULL;++ref)for(U r=0ULL;r<5ULL;++r)for(U m=0ULL;m<8ULL;++m)
 for(U id=0ULL;id<8ULL;++id)for(U s=0ULL;s<2ULL;++s){
  const auto in=rx(ref,r,m,id);const auto original=in;const auto prior=admission_seed(s);auto out=prior;
  const bool valid=id<2ULL,allow=valid&&local(ref,r,m);
  if(M::admit(in,out)!=valid||!equal_fields(in,original)||
   !equal_fields(out,valid?expected(in,r,m,allow):prior))return false;
  if(valid)++yes;else ++no;if(allow)++eligible;
 }
 return yes==640ULL&&no==1920ULL&&eligible==4ULL;
}
constexpr bool item15_equal(M::Ratio a,M::Ratio b) noexcept{return a.n==b.n&&a.d==b.d;}
constexpr bool item15_equal(M::R::Energy a,M::R::Energy b) noexcept{return a.microjoules==b.microjoules&&a.source==b.source;}
constexpr bool item15_equal(const T::RFInput& a,const T::RFInput& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.ground_source==b.ground_source&&a.esd_source==b.esd_source&&
 a.mode==b.mode&&a.supply==b.supply&&a.ground==b.ground&&a.esd==b.esd&&item15_equal(a.incident,b.incident)&&
 item15_equal(a.auxiliary,b.auxiliary)&&item15_equal(a.output,b.output)&&item15_equal(a.other_outgoing,b.other_outgoing)&&
 item15_equal(a.heat,b.heat)&&item15_equal(a.stored_increase,b.stored_increase);
}
constexpr bool item15_equal(const T::RFReport& a,const T::RFReport& b) noexcept {
 return item15_equal(a.source,b.source)&&a.total_input_uj==b.total_input_uj&&a.unaccounted_uj==b.unaccounted_uj&&
 item15_equal(a.output_over_signal,b.output_over_signal)&&a.ratio_available==b.ratio_available&&
 a.balances==b.balances&&a.ac_declared==b.ac_declared&&a.disposition==b.disposition;
}
constexpr bool item15_equal(M::PulseEvent a,M::PulseEvent b) noexcept {
 return a.source==b.source&&a.sequence==b.sequence&&a.pulse==b.pulse&&a.signed_value==b.signed_value;
}
constexpr bool item15_equal(const M::Hop& a,const M::Hop& b) noexcept {
 return a.cycle==b.cycle&&a.source==b.source&&item15_equal(a.first,b.first)&&item15_equal(a.second,b.second);
}
constexpr bool item15_equal(const M::Request& a,const M::Request& b) noexcept {
 return a.operation==b.operation&&a.from==b.from&&a.to==b.to&&a.prime_magnitude==b.prime_magnitude&&
 a.poles[0]==b.poles[0]&&a.poles[1]==b.poles[1]&&a.poles[2]==b.poles[2]&&
 item15_equal(a.hop,b.hop)&&equal_fields(a.reception,b.reception)&&item15_equal(a.energy,b.energy);
}
constexpr bool item15_equal(const M::Witness& a,const M::Witness& b) noexcept {
 const auto& x=a.duplex;const auto& y=b.duplex;
 const auto& p=a.topology;const auto& q=b.topology;
 return item15_equal(a.source,b.source)&&a.route.mode==b.route.mode&&a.route.has_phase==b.route.has_phase&&
 a.route.intentional_tx_model==b.route.intentional_tx_model&&a.route.phase.from==b.route.phase.from&&
 a.route.phase.to==b.route.phase.to&&a.route.phase.derived==b.route.phase.derived&&
 a.route.phase.numeric_defined==b.route.phase.numeric_defined&&x.magnitude==y.magnitude&&x.prine==y.prine&&
 x.prime_negative==y.prime_negative&&item15_equal(x.tx,y.tx)&&item15_equal(x.rx,y.rx)&&item15_equal(x.tx_return,y.tx_return)&&
 item15_equal(x.rx_return,y.rx_return)&&p.poles[0]==q.poles[0]&&p.poles[1]==q.poles[1]&&p.poles[2]==q.poles[2]&&
 p.ground==q.ground&&p.x==q.x&&p.y==q.y&&p.h==q.h&&p.crosshair_aligned==q.crosshair_aligned&&
 item15_equal(a.aperture.original,b.aperture.original)&&a.aperture.airgraps==b.aperture.airgraps&&
 a.aperture.physical_timing_known==b.aperture.physical_timing_known&&equal_fields(a.admission,b.admission)&&
 item15_equal(a.energy,b.energy)&&a.modeled_cast==b.modeled_cast&&a.payload_eligible==b.payload_eligible;
}
constexpr W remainder[6]={0LL,0LL,1LL,-1LL,0LL,-1LL};
constexpr T::Disposition dispositions[6]={T::Disposition::review,T::Disposition::hold,T::Disposition::hold,
 T::Disposition::hold,T::Disposition::stop,T::Disposition::stop};
constexpr M::Request request(U ref,U r,U m,U e,U route,bool powered) noexcept {
 M::Request in{};in.operation=route?M::Operation::beacon_ka:M::Operation::passive_k;
 if(route){in.from=M::Wireless::n;in.to=route==1ULL?M::Wireless::g:M::Wireless::b;}
 in.prime_magnitude=23LL;in.poles[0]=M::Pole::north;in.poles[1]=M::Pole::south;in.poles[2]=M::Pole::east;
 in.hop={2ULL,31ULL,{32ULL,1ULL,M::Pulse::m_prine,23LL},{33ULL,2ULL,M::Pulse::n_prime,-23LL}};
 in.reception=rx(ref,r,m,0ULL);
 in.energy={2ULL,3ULL,4ULL,5ULL,powered?T::Mode::powered:T::Mode::passive,
  powered?T::Supply::battery_dc:T::Supply::none,
  e==1ULL||e==5ULL?T::Ground::isolation_reported:T::Ground::bonding_reported,
  e>=4ULL?T::ESD::event_reported:T::ESD::none_reported,
  {1000LL,10ULL},{powered?300LL:0LL,11ULL},{(powered?1100LL:800LL)-remainder[e],12ULL},
  {50LL,13ULL},{100LL,14ULL},{50LL,15ULL}};
 return in;
}
constexpr M::Witness witness(const M::Request& in,U r,U m,U e,U route,bool powered) noexcept {
 M::Witness w{};w.source=in;w.route.mode=in.operation;w.route.has_phase=route!=0ULL;
 w.route.intentional_tx_model=route!=0ULL;
 if(route)w.route.phase={in.from,in.to,route==1ULL?M::Wireless::a:M::Wireless::ac,false};
 w.duplex={23LL,23LL,-23LL,{69LL,1LL},{-23LL,3LL},{69LL,3LL},{-69LL,3LL}};
 w.topology={{M::Pole::north,M::Pole::south,M::Pole::east},M::Pole::west,24LL,32LL,40LL,true};
 w.aperture={in.hop,1ULL,false};
 const bool allow=local(U(in.reception.reference),r,m);
 w.admission=expected(in.reception,r,m,allow);
 w.energy={in.energy,powered?1300LL:1000LL,remainder[e],{in.energy.output.microjoules,1000LL},
  true,remainder[e]==0LL,false,dispositions[e]};
 w.payload_eligible=allow&&e==0ULL;w.modeled_cast=w.payload_eligible&&route!=0ULL;return w;
}
constexpr M::Witness witness_seed(U k) noexcept {
 auto a=witness(request(1ULL,2ULL,0ULL,0ULL,2ULL,true),2ULL,0ULL,0ULL,2ULL,true);
 if(k){a.source.reception.frame.words[31].duration[4]=MAX;a.duplex.rx.d=0LL;
  a.admission=admission_seed(1ULL);a.energy.unaccounted_uj=-7LL;a.topology.x=-1LL;
  a.aperture.original.second.source=MAX;}
 return a;
}
bool integrated() noexcept {
 U count=0ULL,local_count=0ULL,final=0ULL,casts=0ULL,passive=0ULL,blocked=0ULL,disp[4]{};
 for(U ref=1ULL;ref<=4ULL;++ref)for(U r=0ULL;r<5ULL;++r)for(U m=0ULL;m<8ULL;++m)
 for(U e=0ULL;e<6ULL;++e)for(U route=0ULL;route<3ULL;++route)for(U p=0ULL;p<2ULL;++p){
  const auto in=request(ref,r,m,e,route,p!=0ULL);const auto original=in;auto out=witness_seed(1ULL);
  const auto want=witness(in,r,m,e,route,p!=0ULL);
  if(!M::evaluate(in,out)||!item15_equal(in,original)||!item15_equal(out,want))return false;
  ++count;++disp[U(want.energy.disposition)];
  if(out.admission.payload_eligible)++local_count;if(out.payload_eligible)++final;
  if(out.modeled_cast)++casts;if(!route){++passive;if(out.modeled_cast)return false;}
  if(ref>=3ULL){++blocked;if(out.admission.payload_eligible||out.payload_eligible||out.modeled_cast)return false;}
 }
 return count==5760ULL&&local_count==36ULL&&final==6ULL&&casts==4ULL&&passive==1920ULL&&
 blocked==2880ULL&&disp[1]==960ULL&&disp[2]==2880ULL&&disp[3]==1920ULL;
}
bool rejected() noexcept {
 U count=0ULL;
 for(U ref=1ULL;ref<=4ULL;++ref)for(U k=2ULL;k<10ULL;++k)for(U s=0ULL;s<2ULL;++s){
  auto in=request(ref,2ULL,0ULL,0ULL,2ULL,true);
  if(k<8ULL)source_case(in.reception,k);
  else if(k==8ULL)in.energy.output.source=in.energy.incident.source;
  else in.hop.cycle=3ULL;
  const auto original=in;const auto prior=witness_seed(s);auto out=prior;
  if(M::evaluate(in,out)||!item15_equal(in,original)||!item15_equal(out,prior))return false;
  ++count;
 }
 return count==64ULL;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&T::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!T::NATIVE_QUALIFIED&&
 !M::INDEPENDENT_PENCE&&!T::INDEPENDENT_PENCE&&!M::PHYSICAL_RF_VERIFIED&&!M::PHYSICAL_TIMING_DEFINED&&
 !M::SIXNDY_NUMERIC_DEFINED&&!M::NINE_DIMENSIONS_DEFINED&&!M::ETHERNET_FCS_IMPLEMENTED&&
 !T::HEXIBITE_WIDTH_DEFINED;
}
static_assert(flags());
}
int main(){
 if(!flags())return 1;
 if(!admissions())return 2;
 if(!integrated())return 3;
 if(!rejected())return 4;
 return flags()?0:5;
}
