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
using U=M::U;
constexpr U MAX=~0ULL;
static_assert(sizeof(U)==8);
// Explicitly author-selected 16-symbol toy domain; not HEXIBITE packing,
// physical modulation, X/Y geometry, or an adopted operator.
constexpr U MASK=15ULL;
enum class Role:U { x=1ULL,y=2ULL };
enum class State:U { empty=0ULL,agree=1ULL,disagree=2ULL };
struct Record {U cycle{},protocol{},source{};Role role{};U value{};};
struct Pair {Record x{},y{};};
struct Request {U cycle{},protocol{},x_source{},y_source{},symbol{};};
struct Witness {Pair original{};U from_x{},from_y{};State state{};bool available{};};
constexpr bool eq20(const Record& a,const Record& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.source==b.source&&
 a.role==b.role&&a.value==b.value;
}
constexpr bool eq20(const Pair& a,const Pair& b) noexcept {
 return eq20(a.x,b.x)&&eq20(a.y,b.y);
}
constexpr bool eq20(const Request& a,const Request& b) noexcept {
 return a.cycle==b.cycle&&a.protocol==b.protocol&&a.x_source==b.x_source&&
 a.y_source==b.y_source&&a.symbol==b.symbol;
}
constexpr bool eq20(const Witness& a,const Witness& b) noexcept {
 return eq20(a.original,b.original)&&a.from_x==b.from_x&&a.from_y==b.from_y&&
 a.state==b.state&&a.available==b.available;
}
// Candidate complement on bounded symbols: X=s, Y=15 XOR s.
// Exact involution; no wire representation or throughput claim.
constexpr bool encode20(const Request& in,Pair& out) noexcept {
 if(!in.cycle||!in.protocol||!in.x_source||!in.y_source||
    in.x_source==in.y_source||in.symbol>MASK)return false;
 out={{in.cycle,in.protocol,in.x_source,Role::x,in.symbol},
      {in.cycle,in.protocol,in.y_source,Role::y,MASK^in.symbol}};
 return true;
}
// Structural success is not agreement. Preserve both decoded candidates
// on disagreement; never select one or admit a fresh payload.
constexpr bool decode20(const Pair& in,Witness& out) noexcept {
 const auto x=in.x,y=in.y;
 if(!x.cycle||!x.protocol||!x.source||!y.source||
    x.cycle!=y.cycle||x.protocol!=y.protocol||x.source==y.source||
    x.role!=Role::x||y.role!=Role::y||x.value>MASK||y.value>MASK)return false;
 const U a=x.value,b=MASK^y.value;
 const bool agree=a==b;
 out={in,a,b,agree?State::agree:State::disagree,agree};
 return true;
}
constexpr Request request20(U s,U p) noexcept {
 Request r{11ULL,12ULL,13ULL,14ULL,s};
 if(p==1ULL){r.cycle=MAX;r.protocol=MAX-1ULL;r.x_source=MAX-2ULL;r.y_source=MAX-3ULL;}
 else if(p==2ULL){r.cycle=13ULL;r.protocol=13ULL;}
 else if(p==3ULL)r.cycle=0ULL;
 else if(p==4ULL)r.protocol=0ULL;
 else if(p==5ULL)r.x_source=0ULL;
 else if(p==6ULL)r.y_source=0ULL;
 else if(p==7ULL)r.y_source=r.x_source;
 return r;
}
// Independent arithmetic oracle; only called on bounded s.
constexpr Pair literal20(const Request& r) noexcept {
 return {{r.cycle,r.protocol,r.x_source,Role::x,r.symbol},
         {r.cycle,r.protocol,r.y_source,Role::y,MASK-r.symbol}};
}
constexpr Pair pair_seed20(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return literal20(request20(7ULL,0ULL));
 return {{0ULL,MAX,0ULL,Role{},MAX},{MAX,0ULL,0ULL,Role::x,MAX}};
}
constexpr Witness witness_seed20(U k) noexcept {
 if(!k)return {};
 if(k==1ULL)return {pair_seed20(1ULL),7ULL,7ULL,State::agree,true};
 return {pair_seed20(2ULL),MAX,MAX,State::disagree,true};
}
constexpr bool flags20() noexcept {
 return M::RELEASE_HOLD&&!M::NATIVE_QUALIFIED&&!M::INDEPENDENT_PENCE&&
 !M::PHYSICAL_RF_VERIFIED&&!M::ETHERNET_FCS_IMPLEMENTED&&
 !M::T::HEXIBITE_WIDTH_DEFINED&&!M::T::KEYSVINLINE_NUMERIC_DEFINED&&
 !M::T::TONAR_NUMERIC_DEFINED;
}
constexpr bool anchors20() noexcept {
 const auto r=request20(0ULL,0ULL);Pair p{};Witness w{};
 if(!encode20(r,p)||!eq20(p,literal20(r))||!decode20(p,w)||
    !eq20(w,Witness{p,0ULL,0ULL,State::agree,true}))return false;
 p.y.value=14ULL;
 if(!decode20(p,w)||!eq20(w,Witness{p,0ULL,1ULL,State::disagree,false}))return false;
 const auto prior=w;p.y.source=p.x.source;
 return !decode20(p,w)&&eq20(w,prior)&&flags20();
}
static_assert(anchors20());
bool encode_matrix20() noexcept {
 constexpr U values[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,7ULL,
  8ULL,9ULL,10ULL,11ULL,12ULL,13ULL,14ULL,15ULL,16ULL,MAX};
 U calls=0ULL,yes=0ULL,no=0ULL;
 for(U s:values)for(U p=0ULL;p<8ULL;++p)for(U k=0ULL;k<3ULL;++k){
  const auto r=request20(s,p),original=r;const auto prior=pair_seed20(k);auto out=prior;
  const bool ok=s<=MASK&&p<3ULL;
  if(encode20(r,out)!=ok||!eq20(r,original))return false;
  if(ok){if(!eq20(out,literal20(r)))return false;++yes;}
  else {if(!eq20(out,prior))return false;++no;}
  ++calls;
 }
 return calls==432ULL&&yes==144ULL&&no==288ULL;
}
constexpr void corrupt20(Pair& p,U k) noexcept {
 // 0 is valid metadata; 1..13 independent malformed dimensions.
 switch(k){
 case 1ULL:p.x.cycle=0ULL;break;
 case 2ULL:p.y.cycle=0ULL;break;
 case 3ULL:p.y.cycle=p.x.cycle==MAX?1ULL:MAX;break;
 case 4ULL:p.x.protocol=0ULL;break;
 case 5ULL:p.y.protocol=0ULL;break;
 case 6ULL:p.y.protocol=MAX;break;
 case 7ULL:p.x.source=0ULL;break;
 case 8ULL:p.y.source=0ULL;break;
 case 9ULL:p.y.source=p.x.source;break;
 case 10ULL:p.x.role=Role::y;break;
 case 11ULL:p.y.role=Role::x;break;
 case 12ULL:p.x.role=static_cast<Role>(MAX);break;
 case 13ULL:p.y.role=Role{};break;
 default:break;
 }
}
bool decode_matrix20() noexcept {
 constexpr U values[]={0ULL,1ULL,2ULL,3ULL,4ULL,5ULL,6ULL,7ULL,
  8ULL,9ULL,10ULL,11ULL,12ULL,13ULL,14ULL,15ULL,16ULL,MAX};
 U calls=0ULL,agree=0ULL,disagree=0ULL,reject=0ULL;
 for(U a:values)for(U b:values)for(U p=0ULL;p<3ULL;++p)
 for(U m=0ULL;m<14ULL;++m)for(U k=0ULL;k<3ULL;++k){
  auto in=literal20(request20(0ULL,p));in.x.value=a;in.y.value=b;corrupt20(in,m);
  const auto original=in;const auto prior=witness_seed20(k);auto out=prior;
  const bool ok=a<=MASK&&b<=MASK&&!m;
  if(decode20(in,out)!=ok||!eq20(in,original))return false;
  if(!ok){if(!eq20(out,prior))return false;++reject;}
  else {
   const U y=MASK-b;const bool match=a==y;
   if(!eq20(out,Witness{in,a,y,match?State::agree:State::disagree,match}))return false;
   if(match)++agree;else ++disagree;
  }
  ++calls;
 }
 return calls==40824ULL&&agree==144ULL&&disagree==2160ULL&&reject==38520ULL;
}
// All valid symbols and every one-bit mutation on either record;
// matched two-record mutation illustrates undetectable coherent corruption.
bool roundtrip20() noexcept {
 U enc=0ULL,dec=0ULL,agree=0ULL,disagree=0ULL;
 constexpr U flips[]={1ULL,2ULL,4ULL,8ULL};
 for(U s=0ULL;s<=MASK;++s)for(U p=0ULL;p<3ULL;++p){
  const auto r=request20(s,p);Pair pair{};Witness w=witness_seed20(2ULL);
  if(!encode20(r,pair)||!eq20(pair,literal20(r)))return false;++enc;
  if(!decode20(pair,w)||!eq20(w,Witness{pair,s,s,State::agree,true}))return false;
  ++dec;++agree;
  for(U bit:flips){
   auto x=pair;x.x.value^=bit;
   if(!decode20(x,w)||!eq20(w,Witness{x,s^bit,s,State::disagree,false}))return false;
   ++dec;++disagree;
   auto y=pair;y.y.value^=bit;
   if(!decode20(y,w)||!eq20(w,Witness{y,s,s^bit,State::disagree,false}))return false;
   ++dec;++disagree;
   x.y.value^=bit;
   if(!decode20(x,w)||!eq20(w,Witness{x,s^bit,s^bit,State::agree,true}))return false;
   ++dec;++agree;
  }
 }
 return enc==48ULL&&dec==624ULL&&agree==240ULL&&disagree==384ULL;
}
}
int main(){
 if(!flags20())return 1;
 if(!encode_matrix20())return 2;
 if(!decode_matrix20())return 3;
 if(!roundtrip20())return 4;
 return flags20()?0:5;
}
