// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_SHAWTAN_COREAO.hpp"
namespace GLONASS::UNICORN::AEREATH {
using U=unsigned long long;
// Abstract integer energy ticks, same unit and interval for every field.
// No conversion from Boolean masks to gain; no biological or hardware model.
struct LEDGER {U input{},supply{},stored_before{},output{},reflected{},loss{},stored_after{};};
constexpr bool add(U a,U b,U& out) noexcept {
 if(b>~U{0}-a)return false;
 out=a+b;return true;
}
constexpr bool conserved(const LEDGER& l) noexcept {
 U a{},b{};
 return add(l.input,l.supply,a)&&add(a,l.stored_before,a)&&
 add(l.output,l.reflected,b)&&add(b,l.loss,b)&&add(b,l.stored_after,b)&&a==b;
}
// Caller-supplied simulation ceilings, not certified exposure limits.
// Independent observations: isolation, bonding, retention, calibration,
// feedback stability, and measurement provenance. Missing is not passing.
struct LIMIT {U input{},output{},gain_num{},gain_den{};};
struct OBS {bool isolation{},bonding{},retention{},calibration{},feedback{},provenance{};};
constexpr bool bounded(const LEDGER& l,const LIMIT& k,const OBS& o,
 const SHAWTAN::W& w) noexcept {
 if(!o.isolation||!o.bonding||!o.retention||!o.calibration||!o.feedback||
 !o.provenance||!SHAWTAN::eligible(w)||!conserved(l))return false;
 if(!k.gain_den||!k.gain_num||k.gain_num>k.gain_den||
 l.input>k.input||l.output>k.output||l.supply||l.stored_before)return false;
 // Passive-only output/input ratio; conservative overflow rejection.
 if(l.output>~U{0}/k.gain_den||l.input>~U{0}/k.gain_num)return false;
 return l.output*k.gain_den<=l.input*k.gain_num;
}
inline constexpr bool HARDWARE_OUTPUT=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
constexpr bool regression() noexcept {
 SHAWTAN::REGISTER z{},o{};for(unsigned i=0;i<16;++i)o.limb[i]=~U{0};
 const auto w=SHAWTAN::fuse(z,z,z,o);
 LEDGER l{100,0,0,60,10,30,0};LIMIT k{100,60,3,5};
 OBS v{true,true,true,true,true,true};
 if(!bounded(l,k,v,w)||HARDWARE_OUTPUT)return false;
 v.bonding=false;if(bounded(l,k,v,w))return false;v.bonding=true;
 l.loss=29;if(bounded(l,k,v,w))return false;l.loss=30;
 k.output=59;if(bounded(l,k,v,w))return false;k.output=60;
 k.gain_num=2;if(bounded(l,k,v,w))return false;k.gain_num=3;
 k.gain_den=0;if(bounded(l,k,v,w))return false;k.gain_den=5;
 l.supply=1;l.loss=31;if(bounded(l,k,v,w))return false;
 if(conserved({~U{0},1,0,0,0,0,0}))return false;
 if(bounded({~U{0},0,0,~U{0},0,0,0},{~U{0},~U{0},2,2},v,w))return false;
 auto bad=w;bad.CORE.limb[0]=0;
 return !bounded({100,0,0,60,10,30,0},k,v,bad);
}
static_assert(regression());
}
