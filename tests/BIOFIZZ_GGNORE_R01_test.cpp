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
#include "../shared/BIOFIZZ/BIOFIZZ_GGNORE_R01.hpp"
namespace {
namespace G=SWE::BIOFIZZ::GGNORE_R01;
namespace M=G::M;namespace T=G::A::T;
using W=G::W;using U=G::U;
constexpr bool geometry(W a,W h) noexcept {
 M::Pyramid p{};
 if(!M::build(a,h,p)||!M::closed_topology(p))return false;
 const W side=2LL*a;
 if(p.half_side!=a||p.height!=h||p.base_area!=side*side||
 p.volume.n!=side*side*h||p.volume.d!=3LL||
 p.slant_height_squared!=h*h+a*a||
 4LL*p.lateral_face_area_squared!=side*side*(h*h+a*a))return false;
 if(p.vertex_count+p.face_count-p.edge_count!=2ULL)return false;
 const W xs[5]={-a,a,a,-a,0LL},ys[5]={-a,-a,a,a,0LL};
 for(U i=0ULL;i<5ULL;++i){
  const auto v=p.vertices[i];
  if(v.x!=xs[i]||v.y!=ys[i]||v.z!=(i==4ULL?h:0LL))return false;
 }
 return true;
}
constexpr bool malformed() noexcept {
 M::Pyramid p{};if(!M::build(2LL,3LL,p))return false;
 if(M::build(0LL,3LL,p)||M::build(2LL,101LL,p)||
 M::build(-9223372036854775807LL-1LL,3LL,p)||p.half_side!=2LL||p.height!=3LL)return false;
 auto q=p;q.faces[4].count=3ULL;if(M::closed_topology(q))return false;
 q=p;q.faces[4].vertex[0]=5ULL;if(M::closed_topology(q))return false;
 q=p;q.faces[4].vertex[0]=q.faces[4].vertex[1];if(M::closed_topology(q))return false;
 q=p;q.faces[4].vertex[0]=0ULL;q.faces[4].vertex[1]=1ULL;
 q.faces[4].vertex[2]=2ULL;q.faces[4].vertex[3]=3ULL;
 if(M::closed_topology(q))return false;
 q=p;q.faces[4].face=M::Face::biofizz;if(M::closed_topology(q))return false;
 q=p;q.edge_count=7ULL;return !M::closed_topology(q);
}
constexpr G::Request base() noexcept {
 G::Request r{};
 r.exchange={1ULL,{21ULL,22ULL,23ULL},23LL,{T::Pole::north,T::Pole::south,T::Pole::east},
 T::Operation::beacon_ka,T::Wireless::n,T::Wireless::g,
 {1ULL,1ULL,2ULL,{11ULL,12ULL,13ULL,14ULL},
 {{1LL,0LL,1LL},{0LL,1LL,1LL},{1LL,1LL},45LL},
 45LL,2LL,{0LL,1LL},0LL,1000000LL,true}};
 r.biofizz_source=24ULL;r.ggnore_source=25ULL;r.half_side=12LL;r.height=32LL;
 return r;
}
constexpr bool actors() noexcept {
 constexpr U permutations[6][3]={{1ULL,2ULL,3ULL},{1ULL,3ULL,2ULL},{2ULL,1ULL,3ULL},
 {2ULL,3ULL,1ULL},{3ULL,1ULL,2ULL},{3ULL,2ULL,1ULL}};
 constexpr U sources[5]={24ULL,21ULL,22ULL,23ULL,25ULL};
 G::Witness w{};
 for(const auto& poles:permutations)for(U close=0ULL;close<=1ULL;++close)
 for(U mode=1ULL;mode<=2ULL;++mode)for(W tilt=0LL;tilt<=1LL;++tilt){
  auto r=base();r.closure=G::Closure(close);
  for(U i=0ULL;i<3ULL;++i)r.exchange.poles[i]=T::Pole(poles[i]);
  if(mode==1ULL){r.exchange.operation=T::Operation::passive_k;r.exchange.from=T::Wireless{};r.exchange.to=T::Wireless{};}
  r.exchange.coordination.mirror_slope={tilt,3LL};
  if(!G::evaluate(r,w)||!w.geometric_closed||w.cycle_closed!=(close==1ULL)||
    w.automatic_rematch||w.release_authorized||
    w.actors.modeled_exchange!=(mode==2ULL&&tilt==0LL)||
    w.actors.sixndy.numeric_defined||w.actors.sixndy.source!=23ULL||
    w.actors.buf33.tx.n!=69LL||w.actors.vec9a.rx.n!=-23LL||w.actors.vec9a.rx.d!=3LL)return false;
  for(U i=0ULL;i<5ULL;++i)
   if(U(w.faces[i].face)!=i+1ULL||w.faces[i].source!=sources[i])return false;
 }
 auto r=base();r.closure=G::Closure::ggnore;
 if(!G::evaluate(r,w)||!w.cycle_closed)return false;
 const auto retained=[&]() constexpr noexcept {return w.cycle_closed&&w.faces[4].source==25ULL&&w.actors.sixndy.source==23ULL;};
 r.ggnore_source=0ULL;if(G::evaluate(r,w)||!retained())return false;
 r=base();r.ggnore_source=24ULL;if(G::evaluate(r,w)||!retained())return false;
 r=base();r.ggnore_source=23ULL;if(G::evaluate(r,w)||!retained())return false;
 r=base();r.biofizz_source=11ULL;if(G::evaluate(r,w)||!retained())return false;
 r=base();r.closure=G::Closure(2ULL);if(G::evaluate(r,w)||!retained())return false;
 r=base();r.height=0LL;if(G::evaluate(r,w)||!retained())return false;
 r=base();r.exchange.poles[2]=T::Pole::west;return !G::evaluate(r,w)&&retained();
}
static_assert(geometry(12LL,32LL));
static_assert(malformed());
static_assert(!G::DURABLE_REPLAY_GUARD&&!G::RELEASE_AUTHORIZED&&G::RELEASE_HOLD);
}
int main(){
 volatile U run=1ULL;if(run!=1ULL)return 1;
 for(W a=1LL;a<=100LL;++a)for(W h=1LL;h<=100LL;++h)
  if(!geometry(a,h))return 2;
 if(!malformed())return 3;
 if(!actors())return 4;
 return 0;
}
