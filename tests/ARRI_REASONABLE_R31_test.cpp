/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ_ARRI_XX_R31.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace X=GLONASS::BIOFIZZ::ARRI_XX_R31;namespace M=X::M;namespace R=M::R;
namespace B=M::B;namespace D=M::D;using S=M::Result;
constexpr bool catalog() noexcept {
 bool seen[729]{};unsigned count=0,flight=0,n177=0;
 M::Character c{};
 for(unsigned x=0;x<9;++x)for(unsigned y=0;y<9;++y)for(unsigned z=0;z<9;++z){
  if(M::character({x,y,z},c)!=S::PASS||c.index>=729||seen[c.index]||
   c.norm2!=x*x+y*y+z*z||c.direction_defined!=(c.norm2!=0))return false;
  seen[c.index]=true;++count;if(c.flight_designated)++flight;if(c.norm2==177)++n177;
  if(c.flight_designated!=(x==7&&y==8&&z==8))return false;
  if(c.direction_defined&&(!c.range_factor2.d||
   c.range_factor2.n<0||static_cast<M::U>(c.range_factor2.n)>c.range_factor2.d))return false;
 }
 if(count!=729||flight!=1||n177!=3)return false;
 if(M::character({7,8,8},c)!=S::PASS||c.norm2!=177||c.index!=647||
  !R::same(c.range_factor2,{28928,31329}))return false;
 return M::character({9,8,8},c)==S::REJECTED&&c.norm2==177;
}
constexpr bool islands() noexcept {
 M::Island a{};
 return M::island(M::T::Family::A,6,a)==S::PASS&&R::same(a.reference_radius2,{3,1})&&
 R::same(a.supine_radius2,{12,1})&&R::same(a.alpine_radius2,{3,4})&&
 M::inside_alpine(512,0,2)&&!M::inside_alpine(513,0,2)&&
 M::island(M::T::Family::A,0,a)==S::REJECTED&&R::same(a.alpine_radius2,{3,4});
}
static_assert(catalog());static_assert(islands());
int main(){
 if(!catalog()||!islands())return 1;
 B::Map m{};if(!B::initialize(7,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,-1)!=S::PASS)return 3;
 D::Snapshot s{};s.horizon={7,1,2,3,10,20};s.setup=4;
 M::T::Request q{};q.family[0]={3,1,3};q.family[1]={0,2,2};q.family[2]={0,5,3};
 q.count=63;for(unsigned i=0;i<63;++i)q.third[i]={7,i+1,static_cast<M::I>(i)-31};
 const R::Frame f{7,10,20,{0,0,0}};
 X::Preview p{};
 if(X::preview(m,s,q,{7,8,8},f,true,true,p)!=S::PASS||p.reasonable.count!=63||
 p.reasonable.island[0].inside!=61||p.reasonable.island[0].outside!=2||
 p.reasonable.island[1].inside!=63||p.reasonable.island[2].inside!=63||
 p.lifecycle_status!=S::PASS||p.lifecycle.phase!=R::Phase::D_EXIT||
 p.lifecycle.custody!=64||p.native_accepted||p.publish_authorized)return 4;
 for(unsigned i=0;i<63;++i)if(p.reasonable.mark[i].id!=i+1||
 p.reasonable.active.node[i].id!=i+1||p.reasonable.mark[i].source!=7)return 5;
 if(X::preview(m,s,q,{8,8,7},f,false,false,p)!=S::PASS||
 p.reasonable.selected.flight_designated||p.reasonable.selected.norm2!=177||
 p.lifecycle_status!=S::HOLD||p.lifecycle.exit_authorized)return 6;
 if(X::preview(m,s,q,{9,8,8},f,false,true,p)!=S::REJECTED||
 p.reasonable.selected.digit.x!=8)return 7;
 return 0;
}
