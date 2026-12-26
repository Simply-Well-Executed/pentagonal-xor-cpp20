#pragma once
// SPDX-License-Identifier: 0BSD
#include "GAS_PROPAGATION_R30.hpp"
#include "SLEIGH_CUSTODY_R26.hpp"
namespace milletstoned::lot41::custody {
namespace P=lot37::custody; namespace C=lot32::custody; namespace M=lot18;
using Cursor=P::Cursor; using Reader=P::Reader;
inline constexpr unsigned STATE=8+10*16, REQUEST=8+8+3*16, ROOM=24, RESULT=STATE+16*16;
inline constexpr unsigned BODY=80+ROOM+STATE+REQUEST+RESULT, SIZE=BODY+32;
static_assert(BODY==760 && SIZE==792);
struct Wire { M::B bytes[SIZE]{}; };
struct Record { U generation{}; C::Digest previous{},tests{}; Room room{}; State before{}; Request request{}; Result witness{}; };
template<class X,class S> constexpr bool state(X& c,S& s){
 if(!c.word(s.tick))return false;
 for(auto& m:s.mass_mg)if(!c.ratio(m))return false;
 return c.ratio(s.reservoir_mg);
}
constexpr bool put(Cursor& c,const Record& r){
 if(!c.ratio(r.room.volume_m3)||!c.word(static_cast<U>(r.room.boundary))||!state(c,r.before)||
 !c.word(r.request.tick)||!c.word(r.request.reverse)||!c.ratio(r.request.injection_mg)||!c.ratio(r.request.advection)||!c.ratio(r.request.diffusion)||!state(c,r.witness.next))return false;
 for(const auto& f:r.witness.faces)if(!c.ratio(f.forward)||!c.ratio(f.backward))return false;
 return true;
}
constexpr bool get(Reader& c,Record& r){
 U boundary{},reverse{};
 if(!c.ratio(r.room.volume_m3)||!c.word(boundary)||boundary!=0||!state(c,r.before)||
 !c.word(r.request.tick)||!c.word(reverse)||reverse>1||!c.ratio(r.request.injection_mg)||!c.ratio(r.request.advection)||!c.ratio(r.request.diffusion)||!state(c,r.witness.next))return false;
 r.room.boundary=Boundary::original;r.request.reverse=reverse!=0;
 for(auto& f:r.witness.faces)if(!c.ratio(f.forward)||!c.ratio(f.backward))return false;
 return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool encode(const Record& r,Wire& out){
 if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||!calcu(r.room,r.before,r.request,r.witness))return false;
 Result z{};if(!step(r.room,r.before,r.request,z))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};if(!c.word(0x4741530000000030ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!put(c,r)||c.off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};
 if(!c.word(tag)||tag!=0x4741530000000030ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 Wire canonical{};if(!get(c,r)||c.off!=BODY||!encode(r,canonical)||!same(w,canonical))return false;
 out=r;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};
 if(!decode(a,x)||!decode(b,y)||!M::H::equal(seal(a),trusted)||x.generation==~0ULL||y.generation!=x.generation+1||!M::H::equal(y.previous,trusted)||
 !O::equal(x.room.volume_m3,y.room.volume_m3)||x.witness.next.tick!=y.before.tick||!O::equal(x.witness.next.reservoir_mg,y.before.reservoir_mg))return false;
 for(unsigned i=0;i<CELLS;++i)if(!O::equal(x.witness.next.mass_mg[i],y.before.mass_mg[i]))return false;
 return true;
}
constexpr C::Recovery recover(const Wire& expected,const M::B* p,unsigned n,Record& out){
 Record z{};if(n>SIZE||(!p&&n)||!decode(expected,z))return C::Recovery::invalid;
 for(unsigned i=0;i<n;++i)if(p[i]!=expected.bytes[i])return C::Recovery::invalid;
 if(n!=SIZE)return C::Recovery::partial;out=z;return C::Recovery::verified;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
}
