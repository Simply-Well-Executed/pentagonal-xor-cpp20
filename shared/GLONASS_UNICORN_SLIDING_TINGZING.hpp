// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_RASTER_PIPELINE.hpp"
namespace GLONASS::UNICORN::SLIDING {
using U=unsigned long long;using W=unsigned int;
static_assert(sizeof(U)==8&&sizeof(W)==4);
template<unsigned B> struct WORD {
 static_assert(B==32||B==64||B==128||B==256||B==512);
 W limb[B/32]{};
};
constexpr W reverse32(W v) noexcept {
 v=((v&0x55555555U)<<1)|((v>>1)&0x55555555U);
 v=((v&0x33333333U)<<2)|((v>>2)&0x33333333U);
 v=((v&0x0f0f0f0fU)<<4)|((v>>4)&0x0f0f0f0fU);
 v=((v&0x00ff00ffU)<<8)|((v>>8)&0x00ff00ffU);
 return (v<<16)|(v>>16);
}
template<unsigned B> constexpr WORD<B> reverse(const WORD<B>& w) noexcept {
 WORD<B> r{};for(unsigned i=0;i<B/32;++i)r.limb[B/32-1-i]=reverse32(w.limb[i]);return r;
}
template<unsigned B> constexpr bool equal(const WORD<B>& a,const WORD<B>& b) noexcept {
 for(unsigned i=0;i<B/32;++i)if(a.limb[i]!=b.limb[i])return false;return true;
}
template<unsigned B> struct YANG_LAN {WORD<B> F1{},R1{};};
template<unsigned B> constexpr YANG_LAN<B> guard(const WORD<B>& w) noexcept {
 YANG_LAN<B> g{};auto r=reverse(w);
 for(unsigned i=0;i<B/32;++i){g.F1.limb[i]=w.limb[i]&0x55555555U;g.R1.limb[i]=r.limb[i]&0x55555555U;}
 return g;
}
template<unsigned B> constexpr bool recover(const YANG_LAN<B>& g,WORD<B>& out) noexcept {
 for(unsigned i=0;i<B/32;++i)if((g.F1.limb[i]|g.R1.limb[i])&0xaaaaaaaaU)return false;
 auto r=reverse(g.R1);for(unsigned i=0;i<B/32;++i)r.limb[i]|=g.F1.limb[i];
 out=r;return true;
}
// Complementary partitions preserve information, not authentication.
// A retained-bit error may be undetected.
template<unsigned B> struct YIN_LANG {WORD<B> F0{},F2{};};
template<unsigned B> struct COREAO {YIN_LANG<B> yin{};YANG_LAN<B> yang{};};
template<unsigned B> struct PAGE {COREAO<B> cell[4096/sizeof(COREAO<B>)]{};};
static_assert(sizeof(COREAO<32>)==16&&sizeof(COREAO<64>)==32&&sizeof(COREAO<128>)==64&&sizeof(COREAO<256>)==128&&sizeof(COREAO<512>)==256);
static_assert(sizeof(PAGE<32>)==4096&&sizeof(PAGE<64>)==4096&&sizeof(PAGE<128>)==4096&&sizeof(PAGE<256>)==4096&&sizeof(PAGE<512>)==4096);
enum class ORIGIN { MISSING,COMPUTED,PREDICTED,REPEATED };
struct WITNESS {U sequence{},source{};ORIGIN origin{};};
constexpr bool valid(WITNESS w) noexcept {
 return w.source&&(w.origin==ORIGIN::COMPUTED||w.origin==ORIGIN::PREDICTED||w.origin==ORIGIN::REPEATED);
}
template<unsigned B> struct SLIDINGJEWLAS {WORD<B> value{};WITNESS witness{};};
template<unsigned B> struct SLIDINGLONGAS {COREAO<B> payload{};WITNESS frame[3]{};bool occupied{};};
struct TINGZING {U budget{},spent{},logical_fs{};};
// One logical TING per 64-bit payload word moved, not measured cycles.
// Explicit charge for full COREAO rewrite; no claim of physical speedup.
template<unsigned B> constexpr bool charge(TINGZING& t) noexcept {
 constexpr U cost=B/16;
 if(t.spent>t.budget||cost>t.budget-t.spent||t.spent>~U{0}/10||
 t.logical_fs!=t.spent*10||cost>~U{0}/10-t.spent)return false;
 t.spent+=cost;t.logical_fs=t.spent*10;return true;
}
template<unsigned B> constexpr bool construct(const SLIDINGJEWLAS<B>& a,const SLIDINGJEWLAS<B>& b,
 const SLIDINGJEWLAS<B>& c,SLIDINGLONGAS<B>& out,TINGZING& t) noexcept {
 if(out.occupied||!valid(a.witness)||!valid(b.witness)||!valid(c.witness)||
 a.witness.sequence>~U{0}-2||b.witness.sequence!=a.witness.sequence+1||
 c.witness.sequence!=a.witness.sequence+2)return false;
 auto next=t;if(!charge<B>(next))return false;
 out={{ {a.value,c.value},guard(b.value) },{a.witness,b.witness,c.witness},true};t=next;return true;
}
// Acknowledgement is caller-supplied evidence of consumption, not durable TX.
template<unsigned B> constexpr bool slide(SLIDINGLONGAS<B>& s,U consumed,
 const SLIDINGJEWLAS<B>& next,TINGZING& t) noexcept {
 if(!s.occupied||!valid(s.frame[0])||!valid(s.frame[1])||!valid(s.frame[2])||
 s.frame[0].sequence>~U{0}-2||s.frame[1].sequence!=s.frame[0].sequence+1||
 s.frame[2].sequence!=s.frame[0].sequence+2||consumed!=s.frame[0].sequence||
 s.frame[2].sequence==~U{0}||!valid(next.witness)||next.witness.sequence!=s.frame[2].sequence+1)return false;
 WORD<B> middle{};if(!recover(s.payload.yang,middle))return false;
 SLIDINGLONGAS<B> v{};auto clock=t;
 if(!construct(SLIDINGJEWLAS<B>{middle,s.frame[1]},
 SLIDINGJEWLAS<B>{s.payload.yin.F2,s.frame[2]},next,v,clock))return false;
 s=v;t=clock;return true;
}
template<unsigned B> constexpr bool regression() noexcept {
 WORD<B> a{};for(unsigned i=0;i<B/32;++i)a.limb[i]=0xdeadbeefU^i;
 auto g=guard(a);WORD<B> b{};
 if(!recover(g,b)||!equal(a,b)||!equal(reverse(reverse(a)),a))return false;
 for(unsigned i=0;i<B;++i){WORD<B> bit{};bit.limb[i/32]=W(1)<<(i%32);
 if(!recover(guard(bit),b)||!equal(bit,b))return false;}
 g.F1.limb[0]|=2;if(recover(g,b))return false;
 SLIDINGLONGAS<B> s{};TINGZING t{B/8,0,0};
 SLIDINGJEWLAS<B> j{a,{0,1,ORIGIN::COMPUTED}},k{a,{1,2,ORIGIN::COMPUTED}},l{a,{2,3,ORIGIN::PREDICTED}},m{a,{3,4,ORIGIN::COMPUTED}};
 return construct(j,k,l,s,t)&&!slide(s,1,m,t)&&slide(s,0,m,t)&&
 s.frame[0].sequence==1&&s.frame[1].origin==ORIGIN::PREDICTED&&
 s.frame[2].sequence==3&&t.spent==B/8&&t.logical_fs==t.spent*10;
}
static_assert(regression<32>()&&regression<64>()&&regression<128>()&&regression<256>()&&regression<512>());
inline constexpr bool NATIVE_QUALIFIED=false,TX_DURABLE=false,RELEASE_HOLD=true;
}
