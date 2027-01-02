/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TPS_ZED_R10.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace T=GLONASS::BIOFIZZ::TPS_ZED_R10;
namespace G=T::G;namespace V=T::V;namespace B=T::B;
using S=T::Status;
constexpr bool topology() noexcept {
 for(unsigned alt=0;alt<G::nodes;++alt)for(unsigned f=0;f<=G::all;++f){
  G::Topology t{alt,f};const unsigned mask=G::forwarding(t);
  // Independent graph flood; any admitted topology has exactly six
  // forwarding edges and all stations reachable.
  unsigned seen=1;
  for(unsigned j=0;j<G::nodes;++j)for(unsigned k=0;k<G::nodes;++k){
   const unsigned a=1u<<k,b=1u<<((k+1)%G::nodes);
   if((mask&a)&&(seen&(a|b)))seen|=a|b;
  }
  if(G::connected(t)!=(seen==G::all)||G::count(mask)>6)return false;
  for(unsigned k=0;k<G::nodes;++k){
   G::Route r{};if(G::route(t,k,r)!=G::connected(t))return false;
   if(!G::connected(t))continue;
   if(r.count!=((mask&(1u<<k))?2u:7u)||r.station[0]!=k||
    r.station[r.count-1]!=(k+1)%G::nodes)return false;
   unsigned used=0;
   for(unsigned i=0;i<r.count;++i){
    const unsigned node=r.station[i];if(node>=G::nodes||(used&(1u<<node)))return false;
    used|=1u<<node;
    if(i){const unsigned prev=r.station[i-1];
     if((prev+1)%G::nodes==node){if(!(mask&(1u<<prev)))return false;}
     else if((node+1)%G::nodes==prev){if(!(mask&(1u<<node)))return false;}
     else return false;
    }
   }
  }
 }
 return true;
}
constexpr bool lifecycle() noexcept {
 G::State s{};G::Handoff h{};G::Change c{};
 if(!G::initialize(9,0,s)||G::propose(s,s.token,h)!=G::Result::PASS||h.path.count!=7)return false;
 const auto stale=h;
 if(G::reconfigure(s,s.token,{0,2},false,c)!=G::Result::HOLD||s.token.epoch!=1)return false;
 if(G::reconfigure(s,s.token,{0,2},true,c)!=G::Result::PASS||s.token.epoch!=2||
 G::commit(s,stale)!=G::Result::REJECTED||s.token.owner!=0||G::forwarding(s.topology)!=125)return false;
 if(G::propose(s,s.token,h)!=G::Result::PASS||h.path.count!=2)return false;
 auto bad=h;bad.path.station[1]=3;
 if(G::commit(s,bad)!=G::Result::REJECTED||G::commit(s,h)!=G::Result::PASS||
 G::commit(s,h)!=G::Result::REJECTED||s.token.owner!=1||s.token.serial!=1)return false;
 if(G::reconfigure(s,s.token,{0,6},true,c)!=G::Result::PASS||!s.frozen||
 G::propose(s,s.token,h)!=G::Result::HOLD)return false;
 if(G::reconfigure(s,s.token,{0,0},true,c)!=G::Result::PASS||s.frozen||s.token.owner!=1)return false;
 for(unsigned i=0;i<G::nodes;++i)if(G::propose(s,s.token,h)!=G::Result::PASS||G::commit(s,h)!=G::Result::PASS)return false;
 if(s.token.owner!=1||s.token.serial!=8)return false;
 s.token.serial=~G::U{0};if(G::propose(s,s.token,h)!=G::Result::HOLD)return false;
 s.token.epoch=~G::U{0};return G::reconfigure(s,s.token,{1,0},true,c)==G::Result::HOLD;
}
static_assert(lifecycle());
int main(){
 if(!topology()||!lifecycle())return 1;
 const V::N::Input n{1,2,3,2,{},{{3,0,0}},1,3,{{25,{}}}};
 const B::B::B::B::E::Input matrix{1,2,3,3,{{1,2,3},{0,1,4},{5,6,0}}};
 const B::B::B::X::Request req{{{{1,2,1,470},{300000,290000,200,470},1250,3},
 {{1,2,2,500},{300000,290000,200,500},1250,3},100,7,9,55},7,630};
 const auto a=V::P::F::fixture_frame(false),b=V::P::F::fixture_frame(true);
 const B::B::B::Geometry::Box before{{0,0,0},{6,4,1}},after{{0,0,0},{8,3,1}};
 T::Preview out{};T::Request in{{11,412,7},{{1,2,3}},42,0};
 if(T::preview(in,n,matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.current.tps.phase!=T::Phase::TPS_REQUIRED||!out.current.tps.zero_energy||
 out.current.tps.next_law_known||out.current.xva.right_known||!out.current.xva.left_known||
 out.current.xva.a_right_m_s2.denominator||out.current.xva.a_left_m_s2.numerator.x[0]!=-3||
 out.current.xat.absolute_ms!=437||out.current.vevfa.direction_defined||
 out.current.vector.algebra.dot!=3||out.current.velulari.zero_ms!=412)return 2;
 const T::Zed tags[]={out.current.xva.zed,out.current.xat.zed,out.current.velulari.zed,
 out.current.vevfa.zed,out.current.vector.zed,out.current.acceleration.zed,out.current.tps.zed};
 for(unsigned i=0;i<G::nodes;++i){
  if(static_cast<unsigned>(tags[i].role)!=i||tags[i].tick!=412)return 3;
  for(unsigned j=0;j<i;++j)if(tags[i].address==tags[j].address)return 4;
 }
 in.motion.query_ms=411;
 if(T::preview(in,n,matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.current.tps.phase!=T::Phase::IN_FLIGHT||!out.current.xva.right_known||
 !out.current.vevfa.direction_defined)return 5;
 auto corrupt=out.prior;++corrupt.vector.query.position_um.numerator.x[0];
 if(T::project(in,corrupt,out.current)!=S::HOLD||out.current.xat.relative_ms!=411)return 6;
 in.motion.query_ms=413;
 if(T::preview(in,n,matrix,req,a,b,{2,1},0,0,before,after,out)!=S::REJECTED||
 out.current.xat.relative_ms!=411)return 7;
 auto stationary=n;stationary.velocity_mm_s={};in.motion.query_ms=0;
 if(T::preview(in,stationary,matrix,req,a,b,{2,1},0,0,before,after,out)!=S::PASS||
 out.current.tps.phase!=T::Phase::TPS_REQUIRED||out.current.xva.left_known||
 out.current.xva.right_known||out.current.velulari.zero_ms)return 8;
 return 0;
}
