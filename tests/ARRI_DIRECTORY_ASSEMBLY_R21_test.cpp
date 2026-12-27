/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_DIRECTORY_R21.hpp"
#include "../shared/ARRI_SHARD_FRAGMENT_VOXEL_R21.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace D=SWE::ARRI_DIRECTORY_R21;
namespace A=SWE::ARRI_SHARD_FRAGMENT_VOXEL_R21;
template<unsigned N>constexpr D::Name name(const char (&s)[N]) noexcept {
 static_assert(N>1&&N<=33);D::Name n{};n.length=N-1;
 for(unsigned i=0;i<N-1;++i)n.text[i]=s[i];
 return n;
}
constexpr bool directory() noexcept {
 D::R::B::Map m{};if(!D::R::B::initialize(7,2,-2,1,m))return false;
 const D::Tags t{{D::Presence::ABSENT,0},{D::Presence::PRIORITY,0}};
 D::Directory d{7,1,3,{{1,name("MAP"),t,0},{1,name("ROOT"),t,1},
 {2,name("MAP"),t,2}}};
 D::Resolution r{};D::TagResolution q{};
 if(D::resolve(m,d,1,name("MAP"),r)!=D::Result::PASS||r.tag_address!=1||
 r.view.identity.canonical!=1||!r.view.map_view||
 D::resolve_tags(m,d,1,t,q)!=D::Result::PASS||q.matches!=2||q.identity.canonical!=1||
 D::resolve_tags(m,d,2,t,q)!=D::Result::PASS||q.matches!=1||q.identity.canonical!=2||
 D::resolve(m,d,1,name("map"),r)!=D::Result::HOLD||r.view.requested!=0)return false;
 d.entry[1].target=2;if(D::valid(m,d))return false;
 d.entry[1].target=1;d.entry[1].name=name("MAP");if(D::valid(m,d))return false;
 unsigned code=17;
 return !D::encode(D::Tag{D::Presence::ASSIGNED,0},code)&&code==17&&
 !D::encode(D::Tag{D::Presence::ASSIGNED,4095},code)&&
 D::valid(D::NativeContext{true,1})&&!D::valid(D::NativeContext{true,0});
}
constexpr bool assembly() noexcept {
 using L=A::Layer;using S=A::Result;
 A::Observation a{{1,0},{L::HAS_ZERO,L::NO_ZERO,L::ABSENT}},
 b{{1,1},{L::ABSENT,L::HAS_ZERO,L::NO_ZERO}};
 A::Classification c{};
 if(!A::classify(a,c)||!c.shard||c.reasons!=7||c.present!=3||c.zero!=1)return false;
 A::Fragment f[4]{};
 for(unsigned i=0;i<4;++i){
  a.key.id=2*i;b.key.id=2*i+1;
  if(A::pair({2,i},a,b,f[i])!=S::PASS)return false;
 }
 A::Voxel v{};if(A::assemble({3,0},f,v)!=S::PASS||v.fragment[3].shard[1].key.id!=7)return false;
 auto old=f[3];f[3].shard[1]=f[0].shard[0];
 if(A::assemble({3,1},f,v)!=S::REJECTED||v.key.id!=0)return false;
 f[3]=old;f[3].shard[1].layer[1]=L::UNINSPECTED;
 return A::assemble({3,1},f,v)==S::HOLD&&v.key.id==0;
}
static_assert(directory());
static_assert(assembly());
int main(){
 if(!directory()||!assembly())return 1;
 for(unsigned i=0;i<D::space;++i){
  D::Tags t{};unsigned back{};
  if(!D::decode(i,t)||!D::encode(t,back)||back!=i)return 2;
 }
 using L=A::Layer;
 const L states[]={L::ABSENT,L::NO_ZERO,L::HAS_ZERO};
 unsigned cases=0,shards=0,asym=0;
 for(auto x:states)for(auto y:states)for(auto z:states){
  A::Classification c{};
  if(!A::classify({{1,0},{x,y,z}},c)||c.pending)return 3;
  ++cases;if(c.shard)++shards;if(c.reasons)++asym;
 }
 return cases==27&&shards==12&&asym==22?0:4;
}
