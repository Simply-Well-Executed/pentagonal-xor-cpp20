// SPDX-License-Identifier: 0BSD
#pragma once
// Independent classical exact-arithmetic LAB, not a physical quantum model.
// R01/R02 geometric A..E and DISCO KUMATE remain unchanged.
namespace SWE::CISTIRN::COREAO_ENVELOPE_R03 {
using U32=unsigned int;
using U64=unsigned long long;
static_assert(sizeof(U32)==4&&sizeof(U64)==8);
inline constexpr unsigned BITS=128,Q_CELL4_COUNT=32;
struct U128 { U32 limb[4]{}; }; // little-endian positional limbs
constexpr bool same(U128 a,U128 b) noexcept {
 for(unsigned i=0;i<4;++i)if(a.limb[i]!=b.limb[i])return false;
 return true;
}
constexpr U128 from(U64 v) noexcept {
 return {{U32(v),U32(v>>32),0,0}};
}
constexpr bool multiply_small(U128 a,U32 b,U128& out) noexcept {
 U128 v{};U64 carry=0;
 for(unsigned i=0;i<4;++i){
  const U64 t=U64(a.limb[i])*b+carry;
  v.limb[i]=U32(t);carry=t>>32;
 }
 if(carry)return false;out=v;return true;
}
constexpr bool subtract_small(U128 a,U32 b,U128& out) noexcept {
 U128 v{};U64 borrow=b;
 for(unsigned i=0;i<4;++i){
  const U64 x=a.limb[i];
  v.limb[i]=U32(x+(U64(1)<<32)-borrow);
  borrow=x<borrow?1:0;
 }
 if(borrow)return false;out=v;return true;
}
constexpr bool domain(U32 n) noexcept {return n>=2&&n<=256;}
constexpr bool hawk(U32 n,U128& out) noexcept {
 if(!domain(n))return false;
 U128 v=from(1);
 // n^4*(n^12-1)-n avoids a 129-bit intermediate at n=256.
 for(unsigned i=0;i<12;++i)if(!multiply_small(v,n,v))return false;
 if(!subtract_small(v,1,v))return false;
 for(unsigned i=0;i<4;++i)if(!multiply_small(v,n,v))return false;
 if(!subtract_small(v,n,v))return false;
 out=v;return true;
}
// Q_CELL4 is a classical radix-16 symbol, not a physical qubit.
// 32 symbols encode 128 bits; unpacked byte array does not save storage.
struct Q_CELLS { unsigned char digit[Q_CELL4_COUNT]{}; };
constexpr Q_CELLS encode(U128 a) noexcept {
 Q_CELLS q{};
 for(unsigned i=0;i<Q_CELL4_COUNT;++i)
  q.digit[i]=static_cast<unsigned char>((a.limb[i/8]>>(4*(i%8)))&15u);
 return q;
}
constexpr bool decode(const Q_CELLS& q,U128& out) noexcept {
 U128 v{};
 for(unsigned i=0;i<Q_CELL4_COUNT;++i){
  if(q.digit[i]>15)return false;
  v.limb[i/8]|=U32(q.digit[i])<<(4*(i%8));
 }
 out=v;return true;
}
enum class Z_POLARITY:unsigned { POSITIVE,NEGATIVE };
enum class Q_STATE:unsigned { READY,PAUSED }; // not a signed number or time
struct A_SEED {
 U64 session{},revision{},protocol{};
 U32 n{};
 Z_POLARITY z{};
};
constexpr bool valid(A_SEED a) noexcept {
 return a.session&&a.revision&&a.protocol&&domain(a.n)&&unsigned(a.z)<=1;
}
constexpr bool same(A_SEED a,A_SEED b) noexcept {
 return a.session==b.session&&a.revision==b.revision&&a.protocol==b.protocol&&
 a.n==b.n&&a.z==b.z;
}
struct E_WITNESS { U64 stringthings{};U128 hawk{}; };
constexpr bool same(E_WITNESS a,E_WITNESS b) noexcept {
 return a.stringthings==b.stringthings&&same(a.hawk,b.hawk);
}
struct ENVELOPE { A_SEED A{};E_WITNESS E{};Q_STATE state=Q_STATE::READY; };
struct BCD {
 U64 X{}; // B = DISCO square
 U64 Z_magnitude{};Z_POLARITY Z_sign{}; // C = signed HEXCEL projection
 U64 Y{}; // D = DISCO cube
};
constexpr bool make_E(A_SEED a,E_WITNESS& out) noexcept {
 if(!valid(a))return false;
 const U64 n=a.n,s=n*n;
 E_WITNESS e{s*s,{}};
 if(!hawk(a.n,e.hawk))return false;out=e;return true;
}
constexpr bool pause(A_SEED a,ENVELOPE& out) noexcept {
 E_WITNESS e{};if(!make_E(a,e))return false;
 out={a,e,Q_STATE::PAUSED};return true;
}
// Expected seed supplied separately by caller; exact structural comparison,
// not authentication, durable storage, replay prevention or saved progress.
constexpr bool resume(A_SEED expected,const ENVELOPE& saved,BCD& out) noexcept {
 if(saved.state!=Q_STATE::PAUSED||!same(expected,saved.A))return false;
 E_WITNESS e{};if(!make_E(expected,e)||!same(e,saved.E))return false;
 const U64 n=expected.n,m=n-1,s=n*n,c=s*n;
 out={s,c-m*m*m,expected.z,c};return true;
}
constexpr bool same(BCD a,BCD b) noexcept {
 return a.X==b.X&&a.Z_magnitude==b.Z_magnitude&&a.Z_sign==b.Z_sign&&a.Y==b.Y;
}
constexpr bool fixtures() noexcept {
 const A_SEED a{1,2,3,9,Z_POLARITY::NEGATIVE};
 ENVELOPE e{};BCD v{};
 if(!pause(a,e)||!resume(a,e,v)||v.X!=81||v.Y!=729||
    v.Z_magnitude!=217||v.Z_sign!=Z_POLARITY::NEGATIVE||
    e.E.stringthings!=6561||!same(e.E.hawk,{{0xe21e24d7u,0x6954fu,0,0}}))return false;
 auto bad=e;bad.E.hawk.limb[0]^=1u;const auto keep=v;
 if(resume(a,bad,v)||!same(v,keep))return false;
 bad=e;bad.A.z=Z_POLARITY::POSITIVE;
 if(resume(a,bad,v)||!same(v,keep))return false;
 bad=e;bad.state=Q_STATE::READY;
 if(resume(a,bad,v)||!same(v,keep))return false;
 auto positive=a;positive.z=Z_POLARITY::POSITIVE;
 ENVELOPE ep{};
 if(!pause(positive,ep)||!same(ep.E,e.E)||!resume(positive,ep,v)||
    v.Z_sign!=Z_POLARITY::POSITIVE||v.Z_magnitude!=217)return false;
 U128 h{};
 if(!hawk(2,h)||!same(h,from(65518))||
    !hawk(5,h)||!same(h,{{0x86f26d4bu,0x23u,0,0}})||
    !hawk(16,h)||!same(h,{{0xfffefff0u,0xffffffffu,0,0}})||
    !hawk(255,h)||!same(h,{{0xd471f301u,0x6f36f718u,0x0f1b8219u,0xf075d70bu}})||
    !hawk(256,h)||!same(h,{{0xffffff00u,0xfffffffeu,0xffffffffu,0xffffffffu}}))return false;
 const auto last=h;
 if(hawk(257,h)||hawk(1,h)||!same(h,last))return false;
 auto q=encode(last);U128 round{};
 if(!decode(q,round)||!same(last,round))return false;
 q.digit[31]=16;
 if(decode(q,round)||!same(last,round))return false;
 const U128 max{{~U32(0),~U32(0),~U32(0),~U32(0)}};
 if(multiply_small(max,2,round)||subtract_small(from(0),1,round)||!same(last,round))return false;
 auto invalid=a;invalid.n=0;
 if(pause(invalid,e)||!same(e.A,a))return false;
 return true;
}
static_assert(fixtures());
inline constexpr bool PHYSICAL_QUBIT=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
