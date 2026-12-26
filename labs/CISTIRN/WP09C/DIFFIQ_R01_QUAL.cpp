// SPDX-License-Identifier: 0BSD
#include "../../../shared/CISTIRN_DIFFIQ_R01.hpp"
namespace D=SWE::CISTIRN::DIFFIQ_R01;
namespace {
constexpr D::CONTEXT context{1,2,3,4,5,6};
constexpr D::EXPECTED expected{context,{7,8},{9,10}};
constexpr D::ENDPOINT positive(D::U p) noexcept {
 return {p,D::SIGN::NONNEGATIVE,D::PRESENCE::PRESENT,context,expected.positive};
}
constexpr D::ENDPOINT negative(D::U n) noexcept {
 return {n,n?D::SIGN::NEGATIVE:D::SIGN::NONNEGATIVE,D::PRESENCE::PRESENT,context,expected.negative};
}
constexpr D::CODE sentinel{999u,-999};
constexpr D::MAGNITUDES sentinel_m{999u,998u};
// Separate admission oracle: feasible p interval at fixed D, and B lattice.
// It does not call the production inverse to decide validity.
constexpr bool oracle(D::U d,D::S b) noexcept {
 const D::S lo=d>255u?D::S(d)-255:0;
 const D::S hi=d<255u?D::S(d):255;
 return b>=2*lo-D::S(d) && b<=2*hi-D::S(d) && (b+255)%2==(D::S(d)+255)%2;
}
constexpr bool rejection(D::EXPECTED e,D::ENDPOINT p,D::ENDPOINT n) noexcept {
 D::CODE c=sentinel;
 return !D::evaluate(e,p,n,c) && D::same(c,sentinel);
}
constexpr bool invalid_inputs() noexcept {
 const auto p=positive(70),n=negative(32);
 auto bad=n;
 bad.magnitude=256;if(!rejection(expected,p,bad))return false;
 bad=n;bad.magnitude=0;if(!rejection(expected,p,bad))return false;
 bad=n;bad.sign=D::SIGN::NONNEGATIVE;if(!rejection(expected,p,bad))return false;
 bad=n;bad.sign=static_cast<D::SIGN>(99);if(!rejection(expected,p,bad))return false;
 bad=n;bad.presence=D::PRESENCE::MISSING;if(!rejection(expected,p,bad))return false;
 bad=n;bad.presence=static_cast<D::PRESENCE>(99);if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.session;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.generation;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.protocol;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.frame;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.calibration;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.context.profile;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.origin.source;if(!rejection(expected,p,bad))return false;
 bad=n;++bad.origin.route;if(!rejection(expected,p,bad))return false;
 auto bp=p;bp.sign=D::SIGN::NEGATIVE;if(!rejection(expected,bp,n))return false;
 bp=p;bp.magnitude=256;if(!rejection(expected,bp,n))return false;
 bp=p;bp.presence=D::PRESENCE::MISSING;if(!rejection(expected,bp,n))return false;
 auto e=expected;e.context.calibration=0;if(!rejection(e,p,n))return false;
 e=expected;e.positive.source=0;if(!rejection(e,p,n))return false;
 e=expected;e.negative.route=0;if(!rejection(e,p,n))return false;
 // Even agreeing stale operands must fail against independently supplied expected context.
 bp=p;bad=n;--bp.context.generation;--bad.context.generation;
 if(!rejection(expected,bp,bad))return false;
 if(!rejection(expected,n,p))return false;
 D::CODE c=sentinel;
 if(D::encode({256,0},c)||!D::same(c,sentinel))return false;
 if(D::encode({0,~D::U(0)},c)||!D::same(c,sentinel))return false;
 D::MAGNITUDES m=sentinel_m;
 constexpr D::CODE invalid[]={{511,0},{~D::U(0),0},{0,-256},{0,256},{1,0},{0,2},{510,2},{0,-2147483647-1},{0,2147483647}};
 for(auto k:invalid){
  if(D::decode(k,m)||!D::same(m,sentinel_m))return false;
  if(D::mirror(k,c)||!D::same(c,sentinel))return false;
 }
 if(D::verify(expected,p,n,{102,36}))return false; // valid code, wrong split
 return true;
}
static_assert(invalid_inputs());
}
int main() {
 D::U sources=0,accepted=0,rejected=0;
 for(D::U p=0;p<=255;++p)for(D::U n=0;n<=255;++n){
  D::CODE c=sentinel;
  if(!D::evaluate(expected,positive(p),negative(n),c))return 1;
  if(c.span!=p+n || c.balance!=D::S(p)-D::S(n))return 2;
  D::MAGNITUDES m=sentinel_m;
  if(!D::decode(c,m)||m.p!=p||m.n!=n)return 3;
  D::CODE mirrored=sentinel;
  if(!D::mirror(c,mirrored)||mirrored.span!=c.span||mirrored.balance!=-c.balance)return 4;
  if(!D::mirror(mirrored,mirrored)||!D::same(c,mirrored))return 5;
  if(!D::verify(expected,positive(p),negative(n),c))return 6;
  if(D::verify(expected,positive(p),negative(n),{c.span^1u,c.balance}))return 7;
  ++sources;
 }
 for(D::U d=0;d<=510;++d)for(D::S b=-255;b<=255;++b){
  D::MAGNITUDES m=sentinel_m;
  const auto got=D::decode({d,b},m);
  if(got!=oracle(d,b))return 8;
  if(got){
   if(m.p>255||m.n>255||m.p+m.n!=d||D::S(m.p)-D::S(m.n)!=b)return 9;
   ++accepted;
  }else{
   if(!D::same(m,sentinel_m))return 10;
   ++rejected;
  }
 }
 if(sources!=65536u||accepted!=65536u||rejected!=195585u)return 11;
 if(!invalid_inputs())return 12;
 return 0;
}
