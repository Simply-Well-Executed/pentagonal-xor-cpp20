/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_CERVIX_LONELY_Y_R26.hpp"
namespace L=SWE::DONBASS::BUF33::CERVIX_R26;
namespace C=L::C;
namespace V=L::V;
namespace R=L::R;
constexpr L::CERVIX model() noexcept {
 L::CERVIX m{};auto& c=m.coreao;c.context={1,2,3,true,-18};
 V::J::construct(c.reasonable);unsigned i=0;
 for(auto view:V::VIEWS)for(auto role:V::ROUTES){
  ++i;c.witness[i-1]={view,role,c.context,V::STATUS::PASS,i};
 }
 return m;
}
constexpr bool small() noexcept {
 C::BUDGET b{};L::FIELD f{};
 if(L::inverse_square(b,{3,-4,12},L::PROFILE::GRID65335,f)!=L::STATUS::EXACT||
 f.radius_squared.limb[0]!=169||R::cmp(f.reciprocal.numerator,R::one<4>())||
 R::cmp(f.reciprocal.denominator,f.radius_squared)||b.divisions()!=0)return false;
 if(L::inverse_square(b,{0,0,0},L::PROFILE::GRID65335,f)!=L::STATUS::SINGULAR||
 f.radius_squared.limb[0]!=169)return false;
 if(L::inverse_square(b,{65336,0,0},L::PROFILE::GRID65335,f)!=L::STATUS::INVALID||
 L::admitted(-65336,L::PROFILE::GRID65335))return false;
 return true;
}
static_assert(small());
int main(){
 if(!small())return 1;
 constexpr L::I hi=9223372036854775807LL,lo=-hi-1;
 constexpr L::NAT grid{{0xfb4bd973u,2u,0u,0u}};
 constexpr L::NAT min64{{0u,0u,0u,0xc0000000u}};
 constexpr L::NAT max64{{3u,0u,0xfffffffdu,0xbfffffffu}};
 constexpr L::NAT min32{{0u,0xc0000000u,0u,0u}};
 L::FIELD f{};
 for(unsigned mask=0;mask<8;++mask){
  C::BUDGET b{};const L::XYZ p{mask&1?65335:-65335,mask&2?65335:-65335,mask&4?65335:-65335};
  if(L::inverse_square(b,p,L::PROFILE::GRID65335,f)!=L::STATUS::EXACT||
  R::cmp(f.radius_squared,grid)||!L::equal(p,f.source))return 2;
 }
 C::BUDGET b64{};
 if(L::inverse_square(b64,{lo,lo,lo},L::PROFILE::SIGNED64,f)!=L::STATUS::EXACT||
 R::cmp(f.radius_squared,min64))return 3;
 if(L::inverse_square(b64,{hi,hi,hi},L::PROFILE::SIGNED64,f)!=L::STATUS::EXACT||
 R::cmp(f.radius_squared,max64)||b64.additions()>768)return 4;
 C::BUDGET b32{};
 if(L::inverse_square(b32,{-2147483648LL,-2147483648LL,-2147483648LL},L::PROFILE::SIGNED32,f)!=L::STATUS::EXACT||
 R::cmp(f.radius_squared,min32)||L::admitted(2147483648LL,L::PROFILE::SIGNED32)||
 L::admitted(-2147483649LL,L::PROFILE::SIGNED32))return 5;
 auto m=model();if(!L::placement(m)||m.reasonable_depth_milliinch!=5000)return 6;
 L::LONELY_Y key{m.coreao.context,V::VIEWS[0],1,{3,-4,12},L::PROFILE::SIGNED64};
 L::PHASE phase{key,1,1,100};L::JOURNAL_RECEIPT receipt{key,1,2,2,100,101};
 L::TRANSITION t{};C::BUDGET b{};
 auto wrong=receipt;wrong.key.coordinate.x=4;
 if(L::advance(m,b,phase,wrong,t)!=L::STATUS::MISMATCH||phase.phase!=1||b.additions()!=0)return 7;
 if(L::advance(m,b,phase,receipt,t)!=L::STATUS::EXACT||phase.phase!=2||
 phase.generation!=2||phase.last_record!=101||t.field.radius_squared.limb[0]!=169||
 t.before.last_record!=100||!L::same(t.after.key,key))return 8;
 const auto adds=b.additions();
 if(L::advance(m,b,phase,receipt,t)!=L::STATUS::MISMATCH||phase.phase!=2||
 b.additions()!=adds)return 9;
 L::JOURNAL_RECEIPT second{key,2,3,3,101,102};
 m.coreao.witness[0].state=V::STATUS::UNKNOWN;
 m.coreao.witness[5].state=V::STATUS::FAIL;
 if(L::advance(m,b,phase,second,t)!=L::STATUS::EXACT||phase.phase!=3)return 10;
 m.coreao.witness[10].state=V::STATUS::FAIL;
 L::JOURNAL_RECEIPT third{key,3,4,4,102,103};
 if(L::advance(m,b,phase,third,t)!=L::STATUS::HOLD||phase.phase!=3)return 11;
 m=model();m.reasonable_depth_milliinch=4999;
 if(L::advance(m,b,phase,third,t)!=L::STATUS::INVALID||phase.phase!=3)return 12;
 m=model();C::BUDGET exhausted{};
 for(unsigned i=0;i<4096;++i)if(exhausted.admit(C::OP::ADD)!=C::STEP::EXACT)return 13;
 if(L::advance(m,exhausted,phase,third,t)!=L::STATUS::O_LIMIT||
 phase.phase!=3||!exhausted.stopped()||t.after.phase!=3)return 14;
 auto last=phase;last.phase=~L::U{0};
 if(L::advance(m,b,last,third,t)!=L::STATUS::CAPACITY)return 15;
 if(L::POSTGRESQL_CONNECTED||L::DURABLE_JOURNAL_VERIFIED||L::NATIVE_QUALIFIED||!L::RELEASE_HOLD)return 16;
 return 0;
}
