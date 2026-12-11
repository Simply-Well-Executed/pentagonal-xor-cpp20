// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAILON_ECG_VCG.hpp"
#include "PHASINGSTAR.hpp"
namespace GLONASS::HEART_PRIMES {
namespace H=::GLONASS::THAILON_ECG_VCG;
namespace T=H::T;
namespace P=::swe::geometry::phasingstar;
using U=H::U;using I=H::I;
inline constexpr unsigned N=16,BINS=9,CHANNELS=15;
inline constexpr I SCALE=10000,INPUT_BOUND=8000000000000LL;
// Frozen rounded cosine kernel, sin obtained by quarter-turn. Exact integer
// arithmetic on this approximate kernel, not an exact trigonometric DFT.
inline constexpr int COS[N]={10000,9239,7071,3827,0,-3827,-7071,-9239,-10000,-9239,-7071,-3827,0,3827,7071,9239};
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
struct RESP {H::PROVENANCE provenance{};U sensor{},unit_definition{},sync_record{};I value{};bool present=false,artifact=false;};
struct WINDOW {U period_ns{},sync_record{};H::ECG ecg[N]{};RESP respiration[N]{};};
struct BIN {I real{},imag{};P::SYMBOL phase{};bool prime_index=false;};
struct SPECTRUM {BIN bin[BINS]{};};
constexpr bool prime(unsigned k) noexcept {return k==2||k==3||k==5||k==7;}
constexpr P::SYMBOL quadrant(I x,I y) noexcept {
 if(!x&&!y)return {};
 // Dominant axis quantization; diagonal ties favor real. Not continuous phase.
 I ax=x<0?-x:x,ay=y<0?-y:y;
 return {P::AXIS(ax>=ay?(x>=0?0:2):(y>=0?1:3)),true};
}
constexpr STATUS spectrum(const I (&v)[N],SPECTRUM& out) noexcept {
 for(auto x:v)if(x<-INPUT_BOUND||x>INPUT_BOUND)return STATUS::INVALID;
 SPECTRUM s{};
 // Max absolute component <=16*8e12*10000=1.28e18, signed 64-bit safe.
 for(unsigned k=0;k<BINS;++k){
  auto& b=s.bin[k];b.prime_index=prime(k);
  for(unsigned n=0;n<N;++n){unsigned j=(k*n)%N;b.real+=v[n]*COS[j];b.imag-=v[n]*COS[(j+12)%N];}
  b.phase=quadrant(b.real,b.imag);
 }
 out=s;return STATUS::EXACT;
}
constexpr bool stream(H::PROVENANCE a,H::PROVENANCE b) noexcept {
 return a.recording==b.recording&&a.device==b.device&&a.clock==b.clock&&a.protocol==b.protocol&&
 a.calibration==b.calibration&&a.preprocessing==b.preprocessing;
}
constexpr STATUS validate(const WINDOW& w) noexcept {
 if(!w.period_ns||!w.sync_record||w.period_ns>~U(0)/N)return STATUS::INVALID;
 const auto a=w.ecg[0].provenance;const auto b=w.respiration[0];
 if(a.tick_ns>~U(0)-(N-1)*w.period_ns||a.sample_index>~U(0)-(N-1)||
 b.provenance.sample_index>~U(0)-(N-1))return STATUS::INVALID;
 for(unsigned i=0;i<N;++i){
  const auto& e=w.ecg[i];const auto& r=w.respiration[i];auto s=H::validate(e);
  if(s==H::STATUS::HOLD||!r.present||r.artifact)return STATUS::HOLD;
  if(s==H::STATUS::INVALID)return STATUS::INVALID;
  if(s!=H::STATUS::EXACT)return STATUS::CONTRADICTED;
  if(!H::valid(r.provenance)||!r.sensor||!r.unit_definition||r.value<-INPUT_BOUND||r.value>INPUT_BOUND)return STATUS::INVALID;
  if(!stream(a,e.provenance)||!stream(b.provenance,r.provenance)||
   r.provenance.device==e.provenance.device||r.provenance.recording==e.provenance.recording||
   r.provenance.clock!=e.provenance.clock||r.provenance.tick_ns!=e.provenance.tick_ns||
   r.sync_record!=w.sync_record||r.sensor!=b.sensor||r.unit_definition!=b.unit_definition||
   e.provenance.tick_ns!=a.tick_ns+i*w.period_ns||e.provenance.sample_index!=a.sample_index+i||
   r.provenance.sample_index!=b.provenance.sample_index+i)return STATUS::CONTRADICTED;
 }
 return STATUS::EXACT;
}
// Frequency k*1e9/(16*period_ns) Hz; keep numerator and denominator separate.
struct FREQUENCY {U numerator{},denominator{};};
constexpr FREQUENCY frequency(unsigned k,U period) noexcept {
 if(k>=BINS||!period||period>~U(0)/N)return {};
 return {U(k)*1000000000ULL,N*period};
}
struct RECORD {WINDOW source{};T::ROUTE systems{},biology{};T::D::NODE systems_node{},biology_node{};
 SPECTRUM channel[CHANNELS]{};STATUS state=STATUS::HOLD;};
constexpr STATUS build(const WINDOW& w,const T::D::REGISTRY& registry,const T::ROUTE& systems,
 const T::ROUTE& biology,const T::RECEIPT& sys_custody,const T::RECEIPT& bio_custody,
 const T::O::OMNI& sys_omni,const T::O::OMNI& bio_omni,const T::O::BOOLEANSTAR& gate,RECORD& out) noexcept {
 auto s=validate(w);if(s!=STATUS::EXACT)return s;
 if(systems.axis_id!=22||biology.axis_id!=23||systems.transfer==biology.transfer||
 biology.protocol!=w.ecg[0].provenance.protocol)return STATUS::INVALID;
 T::ROUTE restored{};
 auto x=T::recover(sys_custody,registry,systems,sys_omni,gate,restored);
 auto y=T::recover(bio_custody,registry,biology,bio_omni,gate,restored);
 if(x==T::STATUS::HOLD||y==T::STATUS::HOLD)return STATUS::HOLD;
 if(x!=T::STATUS::EXACT||y!=T::STATUS::EXACT)return STATUS::CONTRADICTED;
 auto sn=T::lookup(registry,systems),bn=T::lookup(registry,biology);if(!sn||!bn)return STATUS::INVALID;
 RECORD r{};r.source=w;r.systems=systems;r.biology=biology;r.systems_node=*sn;r.biology_node=*bn;
 I samples[CHANNELS][N]{};
 for(unsigned i=0;i<N;++i){
  H::VCG k{},d{};
  if(H::transform(w.ecg[i],H::METHOD::KORS_REGRESSION,k)!=H::STATUS::EXACT||
 H::transform(w.ecg[i],H::METHOD::INVERSE_DOWER,d)!=H::STATUS::EXACT)return STATUS::HOLD;
  for(unsigned j=0;j<8;++j)samples[j][i]=1000*w.ecg[i].channel[j].microvolts;
  for(unsigned j=0;j<3;++j){samples[8+j][i]=k.nanovolts[j];samples[11+j][i]=d.nanovolts[j];}
  samples[14][i]=w.respiration[i].value;
 }
 for(unsigned i=0;i<CHANNELS;++i)if(spectrum(samples[i],r.channel[i])!=STATUS::EXACT)return STATUS::HOLD;
 r.state=STATUS::EXACT;out=r;return STATUS::EXACT;
}
constexpr bool fixture() noexcept {
 I v[N]{};SPECTRUM s{};
 for(auto& x:v)x=7;
 if(spectrum(v,s)!=STATUS::EXACT||s.bin[0].real!=7*N*SCALE||s.bin[0].imag)return false;
 for(unsigned k=1;k<BINS;++k)if(s.bin[k].real||s.bin[k].imag||s.bin[k].phase.present)return false;
 for(unsigned i=0;i<N;++i)v[i]=i%2?-1:1;
 if(spectrum(v,s)!=STATUS::EXACT||s.bin[8].real!=N*SCALE)return false;
 v[0]=INPUT_BOUND+1;if(spectrum(v,s)!=STATUS::INVALID||s.bin[8].real!=N*SCALE)return false;
 return frequency(1,1000000000ULL).denominator==16000000000ULL&&prime(7)&&!prime(8);
}
static_assert(fixture());
inline constexpr bool NATIVE_QUALIFIED=false,CLINICAL_QUALIFIED=false,RELEASE_AUTHORIZED=false;
}
