/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_BIRD_ROOT_BRIDGE_R20.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace R=SWE::ARRI_BIRD_ROOT_BRIDGE_R20;
namespace B=R::B;
constexpr bool fixture() noexcept {
 B::Map m{};R::View a{},b{};R::Count c{};
 if(!B::initialize(7,2,-2,1,m)||!R::resolve(m,0,a)||!R::resolve(m,1,b)||
 !R::same(a.identity,b.identity)||!a.map_view||b.map_view||!a.root||
 a.parent!=B::none||b.parent!=B::none||R::twin(m,0,1)||!R::twin(m,2,3)||
 !R::count(m,c)||c.slots!=4||c.identities!=3||c.edges!=2)return false;
 if(!R::resolve(m,2,a)||a.absolute_height!=2||a.weight!=-2||
 R::resolve(m,4,a)||a.requested!=2)return false;
 auto bad=m;bad.record[3].height=3;
 if(R::resolve(bad,0,a)||R::twin(bad,2,3))return false;
 unsigned address=0;R::TagPair v{};
 return R::encode({4094,4094},address)&&address==16760835u&&
 R::decode(address,v)&&v.outer==4094&&v.inner==4094&&
 !R::encode({0,1},address)&&address==16760835u&&
 !R::decode(R::pair_count,v)&&v.outer==4094;
}
static_assert(fixture());
int main(){
 if(!fixture())return 1;
 B::Map m{};R::Count c{};
 if(!B::initialize(1,1,1,-1,m))return 2;
 for(unsigned i=2;i<=31;++i)if(B::children(m,i,1,1,-1)!=B::Result::PASS)return 3;
 if(!R::count(m,c)||c.slots!=64||c.identities!=63||c.edges!=62)return 4;
 R::View v{};
 for(unsigned i=2;i<64;++i){
  if(!R::resolve(m,i,v)||v.parent>=i||v.parent<1||
   !R::twin(m,i,(i&1u)?i-1:i+1))return 5;
 }
 for(unsigned a=1;a<=R::vid_max;++a)for(unsigned b=1;b<=R::vid_max;++b){
  unsigned i{};R::TagPair p{};
  if(!R::encode({a,b},i)||!R::decode(i,p)||p.outer!=a||p.inner!=b)return 6;
 }
 return 0;
}
