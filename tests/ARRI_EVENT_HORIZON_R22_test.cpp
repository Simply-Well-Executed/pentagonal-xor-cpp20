/*
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/ARRI_EVENT_HORIZON_R22.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace H=SWE::ARRI_EVENT_HORIZON_R22;
namespace D=H::D;
using S=H::Result;
constexpr bool codec() noexcept {
 H::Vector v{{{D::Presence::PRIORITY,0},{D::Presence::ASSIGNED,4094}},
 {{true,0},{true,7},{true,63},{true,65535}}},back{};
 H::U code{},again{};
 if(!H::encode(v,code)||!H::decode(code,back)||!H::encode(back,again)||again!=code||
 !back.policy.service_pcp.present||back.policy.service_pcp.value||
 back.policy.sgt.value!=65535)return false;
 v.tags.service={};
 if(H::encode(v,again)||again!=code)return false;
 v.policy.service_pcp={};
 if(!H::encode(v,code)||!H::decode(code,back)||back.policy.service_pcp.present)return false;
 return !H::decode(H::vector_count,back);
}
constexpr bool horizon() noexcept {
 H::R::B::Map m{};if(!H::R::B::initialize(7,2,-2,1,m))return false;
 H::Snapshot s{};s.horizon={7,1,2,3,10,20};s.count=3;
 for(unsigned i=0;i<3;++i)s.witness[i]={i?i+1:0,7,1,2,3,10+i,i+1,H::core,H::core,0};
 H::Report r{};
 if(H::qualify(m,s,r)!=S::PASS||r.slots!=4||r.identities!=3||r.effective!=3||!r.complete)return false;
 s.count=2;if(H::qualify(m,s,r)!=S::HOLD||r.incomplete!=1||r.complete)return false;
 s.count=3;s.witness[2].passed=H::core&~H::ACCESS;
 if(H::qualify(m,s,r)!=S::HOLD||r.incomplete!=1)return false;
 s.witness[2].failed=H::ACCESS;
 if(H::qualify(m,s,r)!=S::HOLD||r.failed!=1||r.incomplete)return false;
 s.witness[2].requested=1;
 if(H::qualify(m,s,r)!=S::REJECTED||r.failed!=1)return false;
 s.witness[2].requested=3;s.witness[2].tick=21;
 if(H::qualify(m,s,r)!=S::REJECTED)return false;
 s.witness[2].tick=20;s.witness[2].epoch=3;
 return H::qualify(m,s,r)==S::REJECTED;
}
static_assert(codec());
static_assert(horizon());
int main(){
 if(!codec()||!horizon())return 1;
 const H::U samples[]={0,1,2,32768,65535,65536};
 unsigned checks=0;
 for(H::U a=0;a<9;++a)for(H::U b=0;b<9;++b)for(H::U c=0;c<65;++c)for(auto d:samples){
  H::Vector v{{{D::Presence::PRIORITY,0},{D::Presence::PRIORITY,0}},
   {H::field(a),H::field(b),H::field(c),H::field(d)}},back{};
  H::U code{},again{};
  if(!H::encode(v,code)||!H::decode(code,back)||!H::encode(back,again)||code!=again)return 2;
  ++checks;
 }
 if(checks!=31590)return 3;
 H::R::B::Map m{};if(!H::R::B::initialize(1,1,1,-1,m))return 4;
 for(unsigned i=2;i<=31;++i)if(H::R::B::children(m,i,1,1,-1)!=S::PASS)return 5;
 H::Snapshot s{};s.horizon={1,1,1,1,0,0};s.count=63;
 for(unsigned i=0;i<63;++i)s.witness[i]={i+1,1,1,1,1,0,i+1,H::core,H::core,0};
 H::Report r{};
 if(H::qualify(m,s,r)!=S::PASS||r.effective!=63||r.slots!=64)return 6;
 s.witness[0].requested=0;
 return H::qualify(m,s,r)==S::PASS&&r.effective==63?0:7;
}
