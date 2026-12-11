// SPDX-License-Identifier: 0BSD
#pragma once
#include "SEPTOGONAL_XOR.hpp"
#include "PENTAGONAL_BRIDGE.hpp"
#include "GLONASS_OCTOBER11.hpp"
#include "GLONASS_V_DAY_D_DAY.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R02.hpp"
#include "GLONASS_OCTOBER11_LADDERDI_R03.hpp"
namespace SWE::NETWORK_PRIME {
namespace OCTOBER11_LADDERDI = ::GLONASS::OCTOBER11_LADDERDI;
namespace OCTOBER11 = ::GLONASS::OCTOBER11;
namespace V_DAY_D_DAY = ::GLONASS::V_DAY_D_DAY;
using U=unsigned long long;
using I=long long;
using B=unsigned char;
static_assert(static_cast<B>(256u)==0);
namespace HEXAGONAL_XOR {
constexpr unsigned PARITY(unsigned v) noexcept { unsigned p=0; for(unsigned i=0;i<8;++i)p^=(v>>i)&1u; return p; }
constexpr unsigned TING(unsigned v,unsigned mode=0) noexcept { return v<128&&mode<2 ? v|((PARITY(v)^mode)<<7):256; }
constexpr bool PING(unsigned v,unsigned mode=0) noexcept { return v<256&&mode<2&&PARITY(v)==mode; }
constexpr unsigned TONG(unsigned v,unsigned mode=0) noexcept { return PING(v,mode)?v&127u:256; }
}
namespace SYMBOL_PRIME {
struct PERMUTATION { unsigned s[4]; };
constexpr bool VALID(PERMUTATION p) noexcept { unsigned seen=0;for(auto s:p.s){if(s>=4||(seen&(1u<<s)))return false;seen|=1u<<s;}return seen==15; }
constexpr PERMUTATION INVERSE(PERMUTATION p) noexcept { if(!VALID(p))return {{4,4,4,4}};PERMUTATION r{};for(unsigned i=0;i<4;++i)r.s[p.s[i]]=i;return r; }
constexpr unsigned TRANSFORM(unsigned v,PERMUTATION p) noexcept { if(v>=256||!VALID(p))return 256;unsigned r=0;for(unsigned i=0;i<4;++i)r|=p.s[(v>>(2*i))&3]<<(2*i);return r; }
inline constexpr PERMUTATION CHAOS{{2,0,3,1}};
}
namespace DUTCH_FOLD {
constexpr unsigned FOLD(unsigned v,unsigned w) noexcept {
 if(v>=256||!w||w>4)return 256;
 unsigned s[4]{(v>>6)&3,(v>>4)&3,(v>>2)&3,v&3};
 for(unsigned i=0;i<4;i+=w){unsigned a=i,b=i+w;if(b>4)b=4;--b;while(a<b){unsigned t=s[a];s[a++]=s[b];s[b--]=t;}}
 return (s[0]<<6)|(s[1]<<4)|(s[2]<<2)|s[3];
}
constexpr unsigned SEAL(unsigned v,bool inverse=false) noexcept {
 const unsigned widths[4]{3,4,2,1};
 for(unsigned i=0;i<4;++i)v=FOLD(v,widths[inverse?3-i:i]);
 return v;
}
constexpr unsigned PRIME(unsigned v) noexcept {return v<256?(v&0xCCu)|((v&0x30u)>>4)|((v&3u)<<4):256;}
}
// Monolithic RAW identity object. Borrowed reference; no copy or conversion.
// Rvalues are rejected to avoid a dangling borrowed reference.
struct DENISTHEGRIPPER_OBJECT final {
 template<class T> constexpr T& operator()(T& input) const noexcept { return input; }
 template<class T> constexpr const T&& operator()(const T&&) const = delete;
};
inline constexpr DENISTHEGRIPPER_OBJECT DENISTHEGRIPPER{};
namespace VISTA {
constexpr unsigned POWER(unsigned q,unsigned level) noexcept { return q<4?(level?q^3u:DENISTHEGRIPPER(q)):4; }
constexpr unsigned WALK(unsigned q,unsigned level,bool inverse=false) noexcept {
 if(q>=4||level>5)return 4;
 if(!level)return DENISTHEGRIPPER(q);
 for(unsigned i=0;i<9;++i){unsigned lap=inverse?8-i:i;if(level>1)q=WALK(q,level-1,inverse);else{unsigned m=((lap%2==0)!=inverse)?1:2;q^=m;q^=m^3u;}}
 return q;
}
constexpr unsigned WORD(unsigned v,unsigned level) noexcept {return v<256?(level?v^255u:DENISTHEGRIPPER(v)):256;}
}
static_assert(VISTA::POWER(3,0)==3 && VISTA::WALK(3,0,true)==3);
static_assert(VISTA::WORD(255,0)==255 && VISTA::POWER(0,23)==3);
static_assert(VISTA::POWER(4,0)==4 && VISTA::WORD(256,0)==256);
namespace COMMON_TIME {
struct CLOCK{U epoch;bool latched;};
struct XYZQ{unsigned x,y,z;U q;};
constexpr CLOCK SERIAL(U q) noexcept{return {q,q!=0};}
constexpr bool VALID(XYZQ a) noexcept{return a.x>=1&&a.x<=9&&a.y>=1&&a.y<=9&&a.z>=1&&a.z<=9&&a.q;}
constexpr XYZQ PARALLEL(CLOCK c,unsigned x,unsigned y,unsigned z) noexcept{XYZQ a{x,y,z,c.epoch};return c.latched&&VALID(a)?a:XYZQ{};}
constexpr XYZQ RX(XYZQ a) noexcept{return VALID(a)?XYZQ{a.z,a.y,a.x,a.q}:XYZQ{};}
constexpr bool PING(XYZQ a,CLOCK c) noexcept{auto r=RX(RX(a));return VALID(a)&&c.latched&&a.q==c.epoch&&r.x==a.x&&r.y==a.y&&r.z==a.z&&r.q==a.q;}
enum class DANCE: B{CHAUSTERBITTDANCING,CHOSUBITTDANCING,SINE};
struct LANE{DANCE dance;U frequency_numerator,frequency_denominator,phase_numerator,phase_denominator;};
constexpr bool VALID(LANE l) noexcept{return static_cast<unsigned>(l.dance)<3&&l.frequency_denominator&&l.phase_denominator;}
struct POLYDANCING{LANE x,y,z;CLOCK q;};
constexpr bool PING(POLYDANCING p) noexcept{return p.q.latched&&p.q.epoch&&VALID(p.x)&&VALID(p.y)&&VALID(p.z);}
}
namespace QUANTUM {
struct COMPLEX{I real,imaginary;};
struct QUBIT{COMPLEX alpha,beta;U denominator;};
constexpr bool BOUNDED(I n) noexcept{return n>=-1000000000LL&&n<=1000000000LL;}
constexpr bool PING(QUBIT q) noexcept{
 if(!q.denominator||q.denominator>1000000000ULL||!BOUNDED(q.alpha.real)||!BOUNDED(q.alpha.imaginary)||!BOUNDED(q.beta.real)||!BOUNDED(q.beta.imaginary))return false;
 return static_cast<U>(q.alpha.real*q.alpha.real+q.alpha.imaginary*q.alpha.imaginary+q.beta.real*q.beta.real+q.beta.imaginary*q.beta.imaginary)==q.denominator*q.denominator;
}
constexpr QUBIT FLIP(QUBIT q) noexcept{return PING(q)?QUBIT{q.beta,q.alpha,q.denominator}:QUBIT{};}
inline constexpr QUBIT Q{{3,0},{4,0},5};
static_assert(PING(Q)&&PING(FLIP(Q)));
}
namespace EQUILIBRIUM {
struct TERM{int coefficient;unsigned exponent;};
inline constexpr TERM FLAP[3]{{81,10},{-81,9},{1,0}};
}
namespace MPEG_LAB {
// Synthetic word model only, not MPEG parsing or compression.
struct RECEIPT{unsigned source,light,mpge,symbol,folded,vista;U epoch;bool valid;};
constexpr RECEIPT TX(unsigned source,unsigned light,U q) noexcept{
 if(source>=256||light>=256||!q)return {};
 unsigned m=source^light,s=SYMBOL_PRIME::TRANSFORM(m,SYMBOL_PRIME::CHAOS),f=DUTCH_FOLD::SEAL(s);
 return {source,light,m,s,f,VISTA::WORD(f,4),q,true};
}
constexpr unsigned RX(RECEIPT r,U q) noexcept{
 if(!r.valid||!q||r.epoch!=q||r.source>=256||r.light>=256||r.mpge>=256||r.symbol>=256||r.folded>=256||r.vista>=256)return 256;
 unsigned f=VISTA::WORD(r.vista,4),s=DUTCH_FOLD::SEAL(f,true),m=SYMBOL_PRIME::TRANSFORM(s,SYMBOL_PRIME::INVERSE(SYMBOL_PRIME::CHAOS));
 unsigned v=m^r.light;
 return f==r.folded&&s==r.symbol&&m==r.mpge&&v==r.source?v:256;
}
// XOR-uncompute scratch from preserved input and independently regenerated witness.
constexpr bool UNCOMPUTE(RECEIPT r,U q) noexcept{
 if(RX(r,q)>=256)return false;
 const auto t=TX(r.source,r.light,q);
 r.mpge^=t.mpge;r.symbol^=t.symbol;r.folded^=t.folded;r.vista^=t.vista;
 return !(r.mpge|r.symbol|r.folded|r.vista);
}
static_assert(RX(TX(107,65,1),1)==107);
static_assert(UNCOMPUTE(TX(107,65,1),1));
static_assert(RX(TX(107,65,1),2)==256);
}
namespace LINKING_NETWORK {
namespace L=::GLONASS::OCTOBER11_LADDERDI_R03;
struct RECEIPT { MPEG_LAB::RECEIPT data{}; L::TRACE ladder{}; bool valid=false; };
constexpr RECEIPT TX(unsigned source,unsigned light,U epoch,const L::ROUTE& route) noexcept {
 RECEIPT r{};if(route.subject!=epoch||L::execute(route,r.ladder)!=L::STATUS::EXACT)return r;
 r.data=MPEG_LAB::TX(source,light,epoch);r.valid=r.data.valid;return r;
}
constexpr unsigned RX(const RECEIPT& r,U epoch,const L::ROUTE& route) noexcept {
 unsigned word=0;if(!r.valid||route.subject!=epoch||L::recover(r.ladder,route,word)!=L::STATUS::EXACT)return 256;
 return MPEG_LAB::RX(r.data,epoch);
}
}

namespace PENTAGONAL_BRIDGE = ::GLONASS::PENTAGONAL_BRIDGE;
namespace BRIDGED_NETWORK {
namespace B=::GLONASS::PENTAGONAL_BRIDGE;
struct RECEIPT {MPEG_LAB::RECEIPT data{}; B::RECEIPT bridge{};};
constexpr RECEIPT TX(unsigned source,unsigned light,U epoch,const B::ROUTE& route) noexcept {
 RECEIPT r{};if(route.domain!=B::DOMAIN_KIND::NETWORK||route.subject!=epoch||B::build(route,r.bridge)!=B::STATUS::EXACT)return {};
 r.data=MPEG_LAB::TX(source,light,epoch);return r.data.valid?r:RECEIPT{};
}
constexpr unsigned RX(const RECEIPT& r,U epoch,U revision,const B::ROUTE& expected) noexcept {
 if(B::verify(r.bridge,expected,B::DOMAIN_KIND::NETWORK,epoch,revision)!=B::STATUS::EXACT)return 256;
 return MPEG_LAB::RX(r.data,epoch);
}
}

inline constexpr bool PHYSICAL_QUBIT=false, SPEEDUP_VERIFIED=false, SOURCE_MUTATION=false;
}
