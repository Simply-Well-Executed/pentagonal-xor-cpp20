// SPDX-License-Identifier: 0BSD
#pragma once
#include "HEART_PRIMES.hpp"
namespace GLONASS::DOUBLE_CLEFT {
namespace H=::GLONASS::HEART_PRIMES;
namespace T=H::T;namespace A=T::A;namespace S=T::O::S;
namespace C=::BOOLEANSTAR::CALCI;namespace M=C::THEORYMID;
enum class STATUS { HOLD,EXACT,INVALID,CONTRADICTED };
struct CONFIG {S::STEP x{},y{};};
constexpr bool select(CONFIG c,unsigned& mask) noexcept {
 if(!c.x.present||!c.y.present||c.x.op!=S::OP::B_VALUE||c.y.op!=S::OP::B_VALUE)return false;
 auto x=S::evaluate(c.x.op,true,c.x.operand),y=S::evaluate(c.y.op,true,c.y.operand);
 if(x.status!=S::STATUS::READY||y.status!=S::STATUS::READY)return false;
 mask=unsigned(x.value)|2u*unsigned(y.value);return true;
}
constexpr CONFIG config(unsigned m) noexcept {
 return m<4?CONFIG{{S::OP::B_VALUE,bool(m&1),true},{S::OP::B_VALUE,bool(m&2),true}}:CONFIG{};
}
// Two independent sign reflections in XY; THEORYMID half-turns also
// reverse Z. On the planar cleft Z=0 the reflections coincide.
constexpr bool fold(M::Point p,unsigned m,M::Point& out) noexcept {
 if(m>=4||!M::valid(p)||!C::equal(p.z,C::make(0,1)))return false;
 if(m&1)if(!M::tx(p,M::Op::checker,p))return false;
 if(m&2)if(!M::tx(p,M::Op::dutch,p))return false;
 out=p;return true;
}
constexpr bool unfold(M::Point p,unsigned m,M::Point& out) noexcept {
 if(m>=4||!M::valid(p)||!C::equal(p.z,C::make(0,1)))return false;
 if(m&2)if(!M::rx(p,M::Op::dutch,p))return false;
 if(m&1)if(!M::rx(p,M::Op::checker,p))return false;
 out=p;return true;
}
// Fold orientation address only. Original route identity remains in receipt.
constexpr unsigned slot(unsigned q,unsigned mask) noexcept {return q<4&&mask<4?q^mask:4;}
struct ROUTE_VIEW {T::ROUTE source{};unsigned mask{},folded_slot{},ping_slot{};};
constexpr bool route(const T::ROUTE& p,CONFIG c,ROUTE_VIEW& out) noexcept {
 unsigned m=0;if(!select(c,m)||!T::axis(p.axis_id).valid||p.torque.quarter_turns>=4||
 !T::D::valid(p.node)||!p.transfer||!p.protocol||p.dimension<1||p.dimension>5)return false;
 out={p,m,slot(p.torque.quarter_turns,m),T::PING(p.axis_id-1,p.torque)};return true;
}
constexpr bool recover(const ROUTE_VIEW& v,const T::ROUTE& expected,CONFIG c,T::ROUTE& out) noexcept {
 ROUTE_VIEW e{};if(!route(expected,c,e)||!T::same(v.source,expected)||v.mask!=e.mask||
 v.folded_slot!=e.folded_slot||v.ping_slot!=e.ping_slot||slot(v.folded_slot,v.mask)!=expected.torque.quarter_turns)return false;
 out=v.source;return true;
}
// Cache only a pure numeric kernel within one immutable, validated window.
// No route, signal identity, provenance, or automation state is deduplicated.
struct CACHE {H::I input[4][H::N]{};H::SPECTRUM result[4]{};unsigned count{},evaluations{},hits{};};
constexpr bool same_input(const H::I (&a)[H::N],const H::I (&b)[H::N]) noexcept {
 for(unsigned i=0;i<H::N;++i)if(a[i]!=b[i])return false;return true;
}
constexpr bool same_spectrum(const H::SPECTRUM& a,const H::SPECTRUM& b) noexcept {
 for(unsigned i=0;i<H::BINS;++i){auto x=a.bin[i],y=b.bin[i];
 if(x.real!=y.real||x.imag!=y.imag||x.prime_index!=y.prime_index||x.phase.present!=y.phase.present||
 x.phase.phase.x!=y.phase.phase.x||x.phase.phase.y!=y.phase.phase.y)return false;}
 return true;
}
struct STATS {unsigned evaluations{},hits{};};
constexpr STATUS batch(const H::I (&input)[4][H::N],CONFIG c,H::SPECTRUM (&out)[4],STATS& stats) noexcept {
 unsigned m=0;if(!select(c,m))return STATUS::HOLD;
 CACHE cache{};H::SPECTRUM staged[4]{};
 // Group by unfurled selector bits: 00=4 groups, 01/10=2, 11=1.
 unsigned group[4]{};
 for(unsigned q=0;q<4;++q){
  unsigned k=0;for(;k<cache.count;++k)if(group[k]==(q&(~m))&&same_input(input[q],cache.input[k]))break;
  if(k==cache.count){
   if(H::spectrum(input[q],cache.result[k])!=H::STATUS::EXACT)return STATUS::INVALID;
   for(unsigned i=0;i<H::N;++i)cache.input[k][i]=input[q][i];
   group[k]=q&(~m);++cache.count;++cache.evaluations;
  }else ++cache.hits;
  staged[q]=cache.result[k];
 }
 for(unsigned q=0;q<4;++q)out[q]=staged[q];
 stats={cache.evaluations,cache.hits};return STATUS::EXACT;
}
// Actual ECG/VCG input extraction; all source channels retained separately.
constexpr bool samples(const H::WINDOW& w,unsigned channel,H::I (&out)[H::N]) noexcept {
 if(channel>=H::CHANNELS||H::validate(w)!=H::STATUS::EXACT)return false;
 H::I v[H::N]{};
 for(unsigned i=0;i<H::N;++i){
  if(channel<8)v[i]=1000*w.ecg[i].channel[channel].microvolts;
  else if(channel==14)v[i]=w.respiration[i].value;
  else {H::H::VCG p{};auto method=channel<11?H::H::METHOD::KORS_REGRESSION:H::H::METHOD::INVERSE_DOWER;
   if(H::H::transform(w.ecg[i],method,p)!=H::H::STATUS::EXACT)return false;
   v[i]=p.nanovolts[(channel-8)%3];}
 }
 for(unsigned i=0;i<H::N;++i)out[i]=v[i];return true;
}
constexpr bool automation_view(A::TORQUE t,unsigned step,CONFIG c,A::MINZA::VIEW& out) noexcept {
 unsigned m=0;if(!select(c,m))return false;
 auto v=A::MINZA::view(step,t);if(!v.valid)return false;
 M::Point p{C::make(v.point.x,1),C::make(v.point.y,1),C::make(0,1)},f{},back{};
 if(!fold(p,m,f)||!unfold(f,m,back)||!M::equal(p,back))return false;
 out=v;return true;
}
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_AUTHORIZED=false;
}
