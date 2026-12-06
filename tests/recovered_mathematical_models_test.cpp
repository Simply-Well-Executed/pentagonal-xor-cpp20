/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/PENTASTAR.hpp"
#include "../shared/HEREAO.hpp"
#include "../shared/LIFECYCLE.hpp"
#include "../shared/HISTOGRAM.hpp"
#include "../shared/BARDICHE.hpp"
namespace {
namespace p=swe::geometry::pentastar;
namespace h=swe::cosmics::hereao;
namespace l=swe::cosmics::lifecycle;
namespace m=swe::cosmics::biomeasure;
namespace b=swe::cosmics::bardiche;
bool geometry(){
 unsigned rejected=0;
 for(unsigned i=0;i<10;++i){
  for(unsigned slot=0;slot<3;++slot)for(int x=-1;x<=11;++x){
   auto s=p::build(); auto& f=s.f[i];
   unsigned* v=slot==0?&f.a:slot==1?&f.b:&f.c;
   if(*v==static_cast<unsigned>(x))continue;
   *v=static_cast<unsigned>(x);
   if(p::incidence(s))return false;
   ++rejected;
  }
  auto s=p::build();auto tmp=s.f[i].b;s.f[i].b=s.f[i].c;s.f[i].c=tmp;
  if(p::incidence(s))return false;
  ++rejected;
 }
 if(rejected!=370)return false;
 for(unsigned R=2;R<=100;++R)for(unsigned r=1;r<R;++r){
  if(!p::incidence(p::build(R,r)))return false;
  auto e=p::edge_squared(R,r);
  if(!e.valid||e.a!=static_cast<long long>(R*R+r*r)||e.b!=-static_cast<long long>(R*r)||
     p::area_coefficient(R,r)!=5ULL*R*r||p::perimeter(R,r).multiplier!=10)return false;
 }
 auto s=p::build();s.v[2].turn_num=0;if(p::incidence(s))return false;
 s=p::build();s.radial[0].b=2;if(p::incidence(s))return false;
 s=p::build();s.boundary[0].b=3;if(p::incidence(s))return false;
 s=p::build();auto f=s.f[0];s.f[0]=s.f[9];s.f[9]={f.b,f.c,f.a};
 if(!p::incidence(s))return false;
 for(unsigned shift=0;shift<10;shift+=2){
  auto rotated=p::build();
  for(unsigned i=0;i<10;++i){
   const unsigned a=(i+shift)%10+1,b=(i+shift+1)%10+1;
   rotated.f[i]={0,a,b};
  }
  if(!p::incidence(rotated))return false;
 }
 const auto e=p::edge_squared(1000000,999999);
 const auto q=p::perimeter(5,5);
 return !p::build(5,5).valid&&!p::build(1000001,1).valid&&
        !p::build(5,0).valid&&p::incidence(p::build(1000000,999999))&&
        e.valid&&e.a==1999998000001LL&&e.b==-999999000000LL&&
        p::area_coefficient(1000000,999999)==4999995000000ULL&&
        !q.radicand.valid&&!p::edge_squared(~p::Word{0},1).valid&&
        p::area_coefficient(~p::Word{0},1)==0;
}
bool resources(){
 unsigned accepted=0,total=0;
 for(unsigned c=0;c<10;++c)for(unsigned a=0;a<11;++a)for(unsigned r=0;r<11;++r)
 for(unsigned ph=0;ph<4;++ph)for(unsigned ac=0;ac<4;++ac)for(unsigned n=0;n<11;++n){
  h::State s{c,a,r,static_cast<h::Phase>(ph)};
  bool want=a+r==c&&ph==0&&((ac==0&&n<=a)||((ac==1||ac==2)&&n==0));
  bool got=h::fusion(s,static_cast<h::Action>(ac),n);++total;
  if(got!=want)return false;
  if(!got){if(s.capacity!=c||s.active!=a||s.returned!=r||static_cast<unsigned>(s.phase)!=ph)return false;continue;}
  ++accepted;
  unsigned next=ac==0?a-n:0;
  if(s.capacity!=c||s.active!=next||s.returned!=c-next||static_cast<unsigned>(s.phase)!=ac||!h::integrity(s))return false;
 }
 h::State bad{~0u,~0u,1,h::Phase::active};
 if(h::integrity(bad)||h::fusion(bad,h::Action::yield,1)||bad.returned!=1||bad.active!=~0u)return false;
 h::State terminal{9,1,8,h::Phase::terminated};
 if(h::integrity(terminal)||h::fusion(terminal,h::Action::yield,1))return false;
 h::State max{~0u,~0u,0,h::Phase::active};
 return total==212960&&accepted==330&&h::star_flight()&&
 h::fusion(max,h::Action::yield,~0u)&&max.returned==~0u&&h::integrity(max);
}
bool lifecycle(){
 unsigned accepted=0,integrated=0,total=0;
 for(unsigned e=0;e<32;++e)for(unsigned o=0;o<32;++o){
  bool want=e==o&&e>=16;
  if(l::conforms({e,o})!=want)return false;
  accepted+=want;
  for(unsigned t=0;t<32;++t)for(unsigned ph=0;ph<3;++ph)for(unsigned bind=0;bind<2;++bind){
   bool expected=want&&t==e&&ph==2&&bind==1;
   bool got=l::gate({e,o},{e,t},static_cast<h::Phase>(ph),bind!=0);
   ++total;integrated+=got;if(got!=expected)return false;
  }
 }
 // Independently vary both expected masks, preserving the original frozen sweep above.
 unsigned expanded_total=0,expanded_accepted=0;
 for(unsigned he=0;he<32;++he)for(unsigned ho=0;ho<32;++ho)
 for(unsigned te=0;te<32;++te)for(unsigned to=0;to<32;++to)
 for(unsigned ph=0;ph<3;++ph)for(unsigned bind=0;bind<2;++bind){
  const bool expected=he>=16&&he==ho&&he==te&&he==to&&ph==2&&bind==1;
  const bool got=l::gate({he,ho},{te,to},static_cast<h::Phase>(ph),bind!=0);
  ++expanded_total;expanded_accepted+=got;
  if(got!=expected)return false;
 }
 return expanded_total==6291456&&expanded_accepted==16&&
 accepted==16&&integrated==16&&total==196608&&!l::conforms({32,32})&&
 !l::gate({31,31},{31,31},static_cast<h::Phase>(255),true)&&!l::gate({16,16},{17,17},h::Phase::terminated,true);
}
bool histogram(){
 constexpr unsigned expected[]{32,160,320,320,160,32};
 unsigned trials=0;
 for(unsigned k=0;k<6;++k)for(unsigned lo=0;lo<6;++lo)for(unsigned hi=0;hi<6;++hi)
 for(unsigned threshold=0;threshold<=1024;++threshold){
  auto n=lo>hi?m::Verdict::unknown:k>=lo&&k<=hi?m::Verdict::yes:m::Verdict::no;
  auto u=k==2||k==3?m::Verdict::yes:m::Verdict::no;
  auto s=expected[k]<threshold?m::Verdict::yes:m::Verdict::no;
  auto r=m::normalized(k);++trials;
  if(m::normal(k,lo,hi)!=n||m::usual(k)!=u||m::suspect(k,threshold)!=s||
     r.numerator!=expected[k]||r.denominator!=1024)return false;
 }
 return trials==221400&&m::normalized(6).denominator==0&&m::normal(6,0,5)==m::Verdict::unknown&&
 m::usual(6)==m::Verdict::unknown&&m::suspect(0,1025)==m::Verdict::unknown&&
 m::normal(0,0,6)==m::Verdict::unknown&&m::normal(0,6,5)==m::Verdict::unknown&&
 m::suspect(6,0)==m::Verdict::unknown&&m::normalized(~0u).numerator==0;
}
bool bardiche(){
 unsigned counts[3]{};
 for(unsigned n=0;n<19683;++n){
  b::TRUTH9 t{};unsigned x=n,expected[3]{};
  for(unsigned i=0;i<9;++i){unsigned d=x%3;x/=3;t.blade[i]=static_cast<b::Witness>(d);++expected[d];}
  auto r=t.scan();auto v=t.qualify();
  if(r.t!=expected[2]||r.c!=expected[1]||r.u!=expected[0]||
   v!=(expected[1]?b::Verdict::review:expected[0]?b::Verdict::incomplete:b::Verdict::conformant))return false;
  ++counts[static_cast<unsigned>(v)];
 }
 if(counts[0]!=511||counts[1]!=19171||counts[2]!=1)return false;
 constexpr unsigned expected[9][3]={{99999,0,0},{0,0,99999},{0,99999,0},{99998,1,0},{99998,1,0},{99998,0,1},{33333,33333,33333},{99998,0,1},{99997,1,1}};
 b::LIEDETECTOR99999 t{};
 for(unsigned j=0;j<9;++j){
  for(unsigned i=0;i<99999;++i)t.blade[i]=j==1?b::Witness::unknown:j==2?b::Witness::contradiction:j==6?static_cast<b::Witness>(i%3):b::Witness::conformant;
  if(j==3||j==8)t.blade[0]=b::Witness::contradiction;
  if(j==4)t.blade[99998]=b::Witness::contradiction;
  if(j==5||j==8)t.blade[99998]=b::Witness::unknown;
  if(j==7)t.blade[99998]=static_cast<b::Witness>(255);
  auto r=t.scan();if(r.t!=expected[j][0]||r.c!=expected[j][1]||r.u!=expected[j][2])return false;
  const auto want=expected[j][1]?b::Verdict::review:expected[j][2]?b::Verdict::incomplete:b::Verdict::conformant;
  if(t.qualify()!=want)return false;
 }
 return true;
}
}
int main(){if(!geometry())return 1;if(!resources())return 2;if(!lifecycle())return 3;if(!histogram())return 4;if(!bardiche())return 5;return 0;}
