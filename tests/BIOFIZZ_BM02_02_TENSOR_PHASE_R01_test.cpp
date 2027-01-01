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
#include "../shared/BIOFIZZ/BIOFIZZ_BM02_02_TENSOR_PHASE_R01.hpp"
namespace {
namespace D=SWE::BIOFIZZ::BM02_02_TENSOR_PHASE_R01;
using W=D::W;using Q=D::Q;using C=D::C;using X=D::Input;using Y=D::Witness;using S=D::Status;
constexpr C z(W a=0LL,W b=0LL,W c=0LL,W d=0LL) noexcept {return {{a,b},{c,d}};}
struct Case {X in;Q det,xx,xy;bool separable;};
constexpr Case cases[]={
 {{4LL,{z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(0LL,1LL,0LL,0LL),z(0LL,0LL,0LL,0LL)}},{2LL,0LL},{0LL,2LL},{0LL,0LL},false},
 {{2LL,{z(0LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(-1LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL)}},{1LL,0LL},{-2LL,0LL},{0LL,0LL},false},
 {{2LL,{z(0LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL)}},{1LL,0LL},{2LL,0LL},{0LL,0LL},false},
 {{4LL,{z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL)}},{0LL,0LL},{4LL,0LL},{0LL,0LL},true},
 {{4LL,{z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(1LL,0LL,0LL,0LL),z(-1LL,0LL,0LL,0LL)}},{4LL,0LL},{0LL,0LL},{0LL,0LL},false},
 {{2LL,{z(1LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL),z(0LL,0LL,1LL,0LL)}},{1LL,0LL},{0LL,0LL},{2LL,0LL},false},
 {{2LL,{z(1LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL),z(0LL,0LL,-1LL,0LL)}},{1LL,0LL},{0LL,0LL},{-2LL,0LL},false},
 {{6LL,{z(1LL,1LL,0LL,0LL),z(1LL,-1LL,0LL,0LL),z(0LL,0LL,0LL,0LL),z(0LL,0LL,0LL,0LL)}},{0LL,0LL},{0LL,0LL},{0LL,0LL},true},
 {{96LL,{z(2LL,2LL,2LL,2LL),z(2LL,-2LL,2LL,-2LL),z(2LL,2LL,2LL,2LL),z(2LL,-2LL,2LL,-2LL)}},{0LL,0LL},{-32LL,0LL},{0LL,0LL},true}
};
constexpr Y sentinel() noexcept {Y y{};y.source.denominator=-9LL;y.xx={-7LL,4LL};return y;}
constexpr bool rejects(const X& in,S status) noexcept {
 Y out=sentinel();return D::evaluate(in,out)==status&&D::same(out,sentinel())&&!D::verify(in,out);
}
constexpr bool named_cases() noexcept {
 for(const auto& c:cases){Y y{};if(D::evaluate(c.in,y)!=S::candidate_only||!D::verify(c.in,y)||
  !D::same(y.det_squared,c.det)||!D::same(y.xx,c.xx)||!D::same(y.xy,c.xy)||y.separable!=c.separable)return false;}
 // Distinct signs/phases with identical diagonal weights.
 constexpr W pairs[3][2]={{1LL,2LL},{3LL,4LL},{5LL,6LL}};
 for(const auto& pair:pairs){Y a{},b{};if(D::evaluate(cases[pair[0]].in,a)!=S::candidate_only||
  D::evaluate(cases[pair[1]].in,b)!=S::candidate_only)return false;
  for(W i=0LL;i<4LL;++i)if(!D::same(a.joint[i][i],b.joint[i][i]))return false;
  if(D::verify(cases[pair[0]].in,b))return false;
  b.source=a.source;if(D::verify(cases[pair[0]].in,b))return false;
 }
 for(const auto& c:cases){Y y{};if(D::evaluate(c.in,y)!=S::candidate_only)return false;
  for(W i=0LL;i<4LL;++i)for(W j=0LL;j<4LL;++j)for(W k=0LL;k<4LL;++k){
   Y m=y;C& v=m.joint[i][j];if(k==0LL)++v.re.a;else if(k==1LL)++v.re.b;else if(k==2LL)++v.im.a;else ++v.im.b;
   if(D::verify(c.in,m))return false;
  }
  Y m=y;m.det_squared.a+=1LL;if(D::verify(c.in,m))return false;
  m=y;m.xx.b+=1LL;if(D::verify(c.in,m))return false;
  m=y;m.xy.a+=1LL;if(D::verify(c.in,m))return false;
  m=y;m.separable=!m.separable;if(D::verify(c.in,m))return false;
  m=y;m.source.z[0].re.a=9223372036854775807LL;if(D::verify(c.in,m))return false;
 }
 return true;
}
constexpr bool guards() noexcept {
 constexpr W max=9223372036854775807LL,min=-max-1LL;
 X x=cases[0].in;constexpr W bad[]={min,-3LL,3LL,max};
 for(W v:bad){for(W i=0LL;i<4LL;++i)for(W k=0LL;k<4LL;++k){
  x=cases[0].in;C& a=x.z[i];if(k==0LL)a.re.a=v;else if(k==1LL)a.re.b=v;else if(k==2LL)a.im.a=v;else a.im.b=v;
  if(!rejects(x,S::outside_domain))return false;
 }}
 constexpr W den[]={min,-1LL,0LL,97LL,max};
 for(W v:den){x=cases[0].in;x.denominator=v;if(!rejects(x,S::outside_domain))return false;}
 x=cases[0].in;x.denominator=3LL;if(!rejects(x,S::not_normalized))return false;
 return rejects(X{3LL,{z(1,1),z(),z(),z()}},S::not_normalized)&&
  rejects(X{1LL,{}},S::not_normalized);
}
// Gaussian subdomain: independent scalar determinant and XX/XY formulas.
bool gaussian() noexcept {
 W good=0LL,sep=0LL,ent=0LL;
 for(W n=0LL;n<6561LL;++n){
  W rem=n,d=0LL;W a[4]{},b[4]{};X x{};
  for(W i=0LL;i<4LL;++i){const W t=rem%9LL;rem/=9LL;a[i]=t/3LL-1LL;b[i]=t%3LL-1LL;
   x.z[i]=z(a[i],0LL,b[i]);d+=a[i]*a[i]+b[i]*b[i];}
  x.denominator=d;if(d==0LL){if(!rejects(x,S::outside_domain))return false;continue;}
  const W dr=a[0]*a[3]-b[0]*b[3]-a[1]*a[2]+b[1]*b[2];
  const W di=a[0]*b[3]+b[0]*a[3]-a[1]*b[2]-b[1]*a[2];
  const W xx=2LL*(a[0]*a[3]+b[0]*b[3]+a[1]*a[2]+b[1]*b[2]);
  const W xy=2LL*(b[1]*a[2]-a[1]*b[2]-b[0]*a[3]+a[0]*b[3]);
  Y y{};if(D::evaluate(x,y)!=S::candidate_only||!D::same(y.det_squared,Q{dr*dr+di*di,0LL})||
   !D::same(y.xx,Q{xx,0LL})||!D::same(y.xy,Q{xy,0LL})||y.separable!=(dr==0LL&&di==0LL))return false;
  ++good;if(y.separable)++sep;else ++ent;
 }
 return good==6560LL&&sep==672LL&&ent==5888LL;
}
static_assert(named_cases()&&guards());
}
int main(){return named_cases()&&guards()&&gaussian()&&D::RELEASE_HOLD&&!D::NATIVE_QUALIFIED&&!D::INDEPENDENT_PENCE?0:1;}
