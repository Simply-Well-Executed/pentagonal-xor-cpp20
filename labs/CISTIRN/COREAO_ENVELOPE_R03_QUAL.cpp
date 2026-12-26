// SPDX-License-Identifier: 0BSD
#include "../../shared/CISTIRN_COREAO_ENVELOPE_R03.hpp"
// Isolated author-side qualification candidate. No native receipt yet.
// Independent base-256 direct-polynomial oracle; not an independent reviewer.
namespace R=::SWE::CISTIRN::COREAO_ENVELOPE_R03;
namespace {
struct WIDE { unsigned byte[17]{}; }; // 136-bit capacity, digits 0..255
constexpr bool power(unsigned n,unsigned exponent,WIDE& out) noexcept {
 if(n<2||n>256||exponent>16)return false;
 WIDE a{};a.byte[0]=1;
 for(unsigned k=0;k<exponent;++k){
  unsigned carry=0;
  for(unsigned i=0;i<17;++i){
   const unsigned x=a.byte[i]*n+carry; // at most 65535
   a.byte[i]=x%256;carry=x/256;
  }
  if(carry)return false;
 }
 out=a;return true;
}
constexpr bool subtract(WIDE a,const WIDE& b,WIDE& out) noexcept {
 unsigned borrow=0;
 for(unsigned i=0;i<17;++i){
  const unsigned need=b.byte[i]+borrow;
  if(a.byte[i]<need){a.byte[i]=256+a.byte[i]-need;borrow=1;}
  else{a.byte[i]-=need;borrow=0;}
 }
 if(borrow)return false;
 out=a;return true;
}
constexpr bool direct_hawk(unsigned n,WIDE& out) noexcept {
 WIDE a{},b{},c{};
 if(!power(n,16,a)||!power(n,4,b)||!subtract(a,b,c))return false;
 WIDE d{};d.byte[0]=n%256;d.byte[1]=n/256;
 return subtract(c,d,out);
}
constexpr bool matches(const WIDE& a,R::U128 b) noexcept {
 if(a.byte[16])return false;
 for(unsigned i=0;i<16;++i)
  if(a.byte[i]!=((b.limb[i/4]>>(8*(i%4)))&255u))return false;
 return true;
}
constexpr bool digits_match(const WIDE& a,const R::Q_CELLS& q) noexcept {
 for(unsigned i=0;i<32;++i)
  if(q.digit[i]!=(i%2?a.byte[i/2]/16:a.byte[i/2]%16))return false;
 return true;
}
constexpr bool rejected(R::A_SEED expected,const R::ENVELOPE& bad) noexcept {
 const R::BCD marker{123,456,R::Z_POLARITY::NEGATIVE,789};
 auto out=marker;
 return !R::resume(expected,bad,out)&&R::same(marker,out);
}
int run() noexcept {
 for(unsigned n=2;n<=256;++n){
  WIDE expected{};R::U128 actual{};
  if(!direct_hawk(n,expected)||!R::hawk(n,actual)||!matches(expected,actual))return 1;
  const auto digits=R::encode(actual);
  if(!digits_match(expected,digits))return 2;
  R::U128 decoded{};
  if(!R::decode(digits,decoded)||!R::same(decoded,actual))return 3;
  for(unsigned i=0;i<32;++i){
   auto bad=digits;bad.digit[i]=16;
   if(R::decode(bad,decoded)||!R::same(decoded,actual))return 4;
  }
  for(unsigned s=0;s<2;++s){
   const auto sign=static_cast<R::Z_POLARITY>(s);
   const R::A_SEED seed{1,2,3,n,sign};
   R::ENVELOPE e{};R::BCD out{};
   if(!R::pause(seed,e)||!R::resume(seed,e,out))return 5;
   const R::U64 k=n;
   if(out.X!=k*k||out.Y!=k*k*k||out.Z_magnitude!=3*k*k-3*k+1||
      out.Z_sign!=sign||e.E.stringthings!=k*k*k*k||
      !matches(expected,e.E.hawk))return 6;
   // Repeated deterministic replay is expected; not single-use authority.
   const auto first=out;
   if(!R::resume(seed,e,out)||!R::same(first,out))return 7;
   auto bad=e;bad.A.session++;if(!rejected(seed,bad))return 8;
   bad=e;bad.A.revision++;if(!rejected(seed,bad))return 9;
   bad=e;bad.A.protocol++;if(!rejected(seed,bad))return 10;
   bad=e;bad.A.n=0;if(!rejected(seed,bad))return 11;
   bad=e;bad.A.z=static_cast<R::Z_POLARITY>(1-s);if(!rejected(seed,bad))return 12;
   bad=e;bad.state=R::Q_STATE::READY;if(!rejected(seed,bad))return 13;
   bad=e;bad.E.stringthings^=1;if(!rejected(seed,bad))return 14;
   for(unsigned i=0;i<4;++i){
    bad=e;bad.E.hawk.limb[i]^=1u;if(!rejected(seed,bad))return 15;
   }
  }
 }
 return 0;
}
}
int main(){return run();}
