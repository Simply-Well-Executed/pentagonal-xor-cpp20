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
#include "../shared/BIOFIZZ/BIOFIZZ_VOXUM_PHOTON_LAB_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::VOXUM_PHOTON_LAB_R01;
constexpr bool samples() noexcept {
 QuantumWitness w{};Projection p{};Reflection r{};
 if(dephase({1,1,1,0,2},{3,0,5},w)!=Status::candidate_only)return false;
 if(!(w.reduced==Density{5,5,3,0,10})||!(w.determinant==Ratio{16,100})||
 !(w.purity==Ratio{68,100})||!(w.plus==Ratio{16,20})||!(w.minus==Ratio{4,20}))return false;
 if(project({1,1},{1,0},p)!=Status::candidate_only||!(p.joint==Ratio{1,4}))return false;
 if(project({1,0},{1,1},p)!=Status::candidate_only||!(p.joint==Ratio{1,2}))return false;
 if(project({0,1},{1,0},p)!=Status::candidate_only||p.second_defined||p.joint.n!=0LL)return false;
 const RedB g{true,1,{0,0}};const TriangleInput t{true,2,{{0,0},{3,0},{0,4}}};
 if(reflect(g,t,Form::PALM,r)!=Status::candidate_only||r.reflected!=Form::PALMA||r.area2_before!=12LL||r.area2_after!=-12LL)return false;
 if(reflect(g,t,Form::OLIV,r)!=Status::candidate_only||r.reflected!=Form::OLIVE)return false;
 const auto prior=r.image;const RedB missing{};
 if(reflect(missing,t,Form::PALM,r)!=Status::short_missing||!(r.image==prior))return false;
 if(dephase({1,1,2,0,2},{1,0,1},w)!=Status::reject_range||!(w.reduced==Density{5,5,3,0,10}))return false;
 if(dephase({1,1,1,0,2},{1,1,1},w)!=Status::reject_range)return false;
 if(project({0,0},{1,0},p)!=Status::reject_range||p.joint.n!=0LL)return false;
 return true;
}
bool sweep() noexcept {
 I valid=0,invalid=0,channels=0,projections=0,triangles=0;
 constexpr Overlap gs[]={{0,0,1},{1,0,1},{-1,0,1},{0,1,1},{3,4,5},{3,0,5}};
 for(I d=1;d<=8LL;++d)for(I a=0;a<=d;++a)for(I r=-d;r<=d;++r)for(I i=-d;i<=d;++i){
  const Density s{a,d-a,r,i,d};const bool ok=r*r+i*i<=a*(d-a);
  if(valid_density(s)!=ok)return false;
  if(!ok){++invalid;continue;}++valid;
  for(const auto& g:gs){
   QuantumWitness w{};if(dephase(s,g,w)!=Status::candidate_only)return false;
   const auto t=w.reduced;
   if(t.a+t.b!=t.d||t.a!=s.a*g.d||t.b!=s.b*g.d||
    t.r*t.r+t.i*t.i!=(r*r+i*i)*(g.r*g.r+g.i*g.i)||
    w.determinant.n<0LL||w.plus.n<0LL||w.plus.n>w.plus.d||
    w.purity.n*d*d>(a*a+(d-a)*(d-a)+2LL*(r*r+i*i))*w.purity.d)return false;
   ++channels;
  }
 }
 for(I x=-4;x<=4LL;++x)for(I y=-4;y<=4LL;++y)if(x||y)
 for(I u=-4;u<=4LL;++u)for(I v=-4;v<=4LL;++v)if(u||v){
  Projection p{};if(project({x,y},{u,v},p)!=Status::candidate_only)return false;
  const I n=x*x+y*y,m=u*u+v*v;
  const I qx=u*(u*x*x+v*x*y),qy=v*(u*x*x+v*x*y);
  if(p.joint.d!=n*n*m||p.joint.n*m!=qx*qx+qy*qy||p.joint.n>p.joint.d)return false;
  ++projections;
 }
 for(I bx=-1;bx<=1LL;++bx)for(I by=-1;by<=1LL;++by)
 for(I cx=-1;cx<=1LL;++cx)for(I cy=-1;cy<=1LL;++cy)
 for(I dx=-1;dx<=1LL;++dx)for(I dy=-1;dy<=1LL;++dy){
  Reflection r{};if(reflect({true,1,{bx,by}},{true,2,{{bx,by},{cx,cy},{dx,dy}}},Form::PALM,r)!=Status::candidate_only)return false;
  const I expected=bx*cy+cx*dy+dx*by-by*cx-cy*dx-dy*bx;
  const I x=r.image.C.x,z=r.image.D.x;
  const I mirrored=bx*cy+x*dy+z*by-by*x-cy*z-dy*bx;
  if(r.area2_before!=expected||r.area2_after!=mirrored||mirrored!=-expected||2LL*bx-x!=cx||2LL*bx-z!=dx)return false;
  ++triangles;
 }
 return valid==704LL&&invalid==6300LL&&channels==4224LL&&projections==6400LL&&triangles==729LL;
}
static_assert(samples());
}
int main(){return samples()&&sweep()?0:1;}
