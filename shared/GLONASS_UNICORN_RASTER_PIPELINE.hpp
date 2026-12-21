// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_ZED_BLOCK999.hpp"
#include "GLONASS_RASTER23D_CPU_SHADER.hpp"
namespace GLONASS::UNICORN {
namespace R=::SWE::economics::INFINITI_RATIONAL;
namespace G=::GLONASS::ZED_GEOMETRY;
using U=R::U;using I=long long;
inline constexpr U MAX_BLOCK=9873215,FINAL_NUMBER=98732140,TING_FS=10;
static_assert((MAX_BLOCK-1)*TING_FS==FINAL_NUMBER);
// FINAL_NUMBER is a composite project budget bound, not a prime or hardware limit.
enum class SYMBOL:unsigned char { X,Y,Z,Q,F,R,O,P };
struct EVENT {U threshold{};SYMBOL symbol{};bool cancelled{};};
struct BLOCK {U count{};EVENT events[10]{};unsigned recorded{},active{},retained_at_888{};};
constexpr void append(BLOCK& b,U t,SYMBOL s) noexcept {
 b.events[b.recorded++]={t,s,false};++b.active;
}
constexpr bool construct(U n,BLOCK& out) noexcept {
 if(!n||n>MAX_BLOCK)return false;
 BLOCK b{};b.count=n;append(b,1,SYMBOL::X);
 if(n>32)append(b,33,SYMBOL::Y);
 if(n>=64)append(b,64,SYMBOL::Z);
 if(n>=128)append(b,128,SYMBOL::Q);
 if(n>=256)append(b,256,SYMBOL::F);
 if(n>=512)append(b,512,SYMBOL::R);
 if(n>=888){
  append(b,888,SYMBOL::Z);append(b,888,SYMBOL::O);
  append(b,888,SYMBOL::R);append(b,888,SYMBOL::P);
  b.events[5].cancelled=true;b.events[8].cancelled=true;
  b.active-=2;b.retained_at_888=3;
 }
 out=b;return true;
}
constexpr unsigned exponent(const BLOCK& b,U i) noexcept {
 return !b.count||b.count>MAX_BLOCK||i>=b.count?0:(!i||i==b.count-1?2:1);
}
// Separate execution count from coordinate count. Only a certified pure
// involution permits cancellation. Caller attestation is not proof.
struct OPTIMIZATION {U requested{},effective{},gross_saved_fs{};};
constexpr bool optimize(U n,bool pure_involution,OPTIMIZATION& out) noexcept {
 if(n>MAX_BLOCK||!pure_involution)return false;
 U k=n&1ULL;out={n,k,(n-k)*TING_FS};return true;
}
// MOD m means exponent 2m, a project convention, not GPU capability.
// Integer axes and sample positions in a shared subpixel coordinate system.
// Exact cross multiplication: dx^e*b^e + dz^e*a^e <= a^e*b^e.
// Bounds <= 2048: each product <= 2^528, sum <= 2^529; 17 limbs suffice.
using NAT=R::NAT<17>;
constexpr bool power(U v,unsigned e,NAT& out) noexcept {
 NAT a{},b=R::one<17>();if(!R::import(v,a))return false;
 while(e){if((e&1U)&&!R::mul(b,a,b))return false;
  e>>=1;if(e&&!R::mul(a,a,a))return false;}
 out=b;return true;
}
enum class REGION { HOLD,INTERIOR,BOUNDARY,EXTERIOR };
struct SHAPE {I cx{},cz{};U a{},b{};unsigned mod{};U record{},source{};};
constexpr bool valid(const SHAPE& s) noexcept {
 return s.record&&s.source&&s.mod>=1&&s.mod<=12&&s.a>=1&&s.a<=2048&&
 s.b>=1&&s.b<=2048&&s.cx>=-1024&&s.cx<=1024&&s.cz>=-1024&&s.cz<=1024;
}
struct SCALAR {SHAPE shape{};NAT a{},b{},rhs{};};
constexpr bool prepare(const SHAPE& s,SCALAR& out) noexcept {
 if(!valid(s))return false;
 SCALAR v{};v.shape=s;unsigned e=2*s.mod;
 if(!power(s.a,e,v.a)||!power(s.b,e,v.b)||!R::mul(v.a,v.b,v.rhs))return false;
 out=v;return true;
}
constexpr REGION classify(const SCALAR& v,I x,I z) noexcept {
 const auto& s=v.shape;if(!valid(s)||x< -1024||x>1024||z< -1024||z>1024)return REGION::HOLD;
 I dx=x-s.cx,dz=z-s.cz;U ax=U(dx<0?-dx:dx),az=U(dz<0?-dz:dz);
 if(ax>s.a||az>s.b)return REGION::EXTERIOR;
 NAT p{},q{},lhs{};unsigned e=2*s.mod;
 if(!power(ax,e,p)||!power(az,e,q)||!R::mul(p,v.b,p)||
 !R::mul(q,v.a,q)||!R::add(p,q,lhs))return REGION::HOLD;
 int k=R::cmp(lhs,v.rhs);return k<0?REGION::INTERIOR:k==0?REGION::BOUNDARY:REGION::EXTERIOR;
}
struct PIXEL {unsigned char r{},g{},b{},a{};};
struct TILE {PIXEL pixel[32][32]{};};
static_assert(sizeof(PIXEL)==4&&sizeof(TILE)==4096);
// Metadata is outside the 4096-byte payload. Pixel centers at odd subpixel
// coordinates, spacing two units. Flat replacement shading, no blending.
struct RECEIPT {U record{},source{},revision{};I x{},z{};unsigned covered{},samples{};};
constexpr bool raster(const SHAPE& shape,I x,I z,PIXEL ink,PIXEL background,
 U revision,TILE& out,RECEIPT& receipt) noexcept {
 if(!revision||x< -1024||x>961||z< -1024||z>961)return false;
 SCALAR s{};if(!prepare(shape,s))return false;
 TILE next{};RECEIPT r{shape.record,shape.source,revision,x,z,0,0};
 for(unsigned j=0;j<32;++j)for(unsigned i=0;i<32;++i){
  auto c=classify(s,x+I(2*i+1),z+I(2*j+1));
  if(c==REGION::HOLD)return false;
  bool hit=c!=REGION::EXTERIOR;next.pixel[j][i]=hit?ink:background;
  ++r.samples;if(hit)++r.covered;
 }
 out=next;receipt=r;return true;
}
// Existing exact circle and Vec9a view remain independent of sampled coverage.
using CIRCLE_POINT=G::CIRCLE_POINT;using Vec9a=G::Vec9a;
constexpr bool regression() noexcept {
 BLOCK b{};OPTIMIZATION o{};
 if(!construct(MAX_BLOCK,b)||b.events[0].symbol!=SYMBOL::X||b.recorded!=10||
 b.active!=8||b.retained_at_888!=3||!b.events[5].cancelled||!b.events[8].cancelled||
 exponent(b,0)!=2||exponent(b,1)!=1||exponent(b,MAX_BLOCK-1)!=2||
 !optimize(MAX_BLOCK,true,o)||o.gross_saved_fs!=FINAL_NUMBER)return false;
 for(unsigned m=1;m<=12;++m){
  SCALAR s{};if(!prepare({0,0,10,10,m,1,1},s)||
  classify(s,0,0)!=REGION::INTERIOR||classify(s,10,0)!=REGION::BOUNDARY||
  classify(s,10,10)!=REGION::EXTERIOR||
  classify(s,-10,0)!=REGION::BOUNDARY)return false;
 }
 return true;
}
inline bool tile_regression() noexcept {
 TILE t{};RECEIPT r{};
 if(!raster({0,0,5,5,1,1,1},-1,-1,{255,0,0,255},{},1,t,r))return false;
 return r.samples==1024&&r.covered>0&&t.pixel[0][0].r==255&&
 t.pixel[31][31].a==0&&!raster({0,0,5,5,13,1,1},-1,-1,{},{},2,t,r)&&r.revision==1;
}
inline constexpr bool NATIVE_QUALIFIED=false,GPU_VERIFIED=false,
 NERD_BENCH_MEASURED=false,RELEASE_HOLD=true;
}
