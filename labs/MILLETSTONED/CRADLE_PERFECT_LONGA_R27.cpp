/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_PERFECT_LONGA_R27.hpp"
namespace P=SWE::DONBASS::BUF33::PERFECT_LONGA_R27;
namespace R=P::R;
namespace C=P::C;
namespace L=P::L;
namespace V=L::V;
int main(){
 using M=P::MODEL<4>;M::XYZ p{};M::PERFECT_LONGA f{};
 if(!P::P::power(3,64,p.x))return 1;
 p.y=p.x;p.z=p.x;p.y.negative=true;
 const M::NAT expected{{0x9f936e03u,0x80c63d84u,0xf273aa2du,0xad09ae76u,0xee78ccfu,0xdab3b28fu,0x1602u,0x0u,0x0u}};
 C::BUDGET b{};
 if(M::construct(b,p,f)!=P::STATUS::EXACT||R::cmp(f.reciprocal.denominator,expected)||
 !M::guarded(f)||!f.source.y.negative)return 2;
 if(M::audit(b,p,f)!=P::STATUS::EXACT||b.divisions()!=0)return 3;
 auto bad=f;bad.axes[1].block[0].limb[0]^=1u;
 if(M::guarded(bad)||M::audit(b,p,bad)!=P::STATUS::GUARD)return 4;
 auto wrong=p;wrong.y.negative=false;
 if(M::audit(b,wrong,f)!=P::STATUS::MISMATCH)return 5;
 M::PERFECT_LONGA counterfeit{};
 if(!M::seal(p,R::one<M::M>(),counterfeit)||!M::guarded(counterfeit))return 6;
 C::BUDGET check{};
 if(M::audit(check,p,counterfeit)!=P::STATUS::MISMATCH)return 7;
 if(M::construct(b,M::XYZ{},f)!=P::STATUS::SINGULAR||!M::guarded(f))return 8;
 using W=P::MODEL<29>;W::XYZ src{};W::PERFECT_LONGA wide{};
 src.y.magnitude={{0xb7e953c0u,0x85615d3u,0x12caa9du,0xe9bf70e1u,0xd015b76fu,0x64ec7423u,0x762c1763u,0xdc9b0bf7u,0x2300f8dau,0x3ff0b133u,0x931a38c7u,0x271d53a2u,0xe113ad79u,0x89e461a4u,0xb972897bu,0xa7920a39u,0xec58c263u,0xc9f6b117u,0x83c946ffu,0x1ecd7abfu,0x5e8ac961u,0x8ef1d6a3u,0x75365534u,0xd9ea5fc0u,0x523dca74u,0xb1f62c11u,0xd033dc1au,0x4bad353cu,0xc87c0eu}};src.y.negative=true;
 const W::NAT exact{{0xee61000u,0x3b7cf8e6u,0xa9064ac5u,0xa0fdb69du,0x1272615cu,0xaa73ae0du,0x287eea62u,0x654b54fdu,0xbb0b8eb1u,0x3e5b8e34u,0xcde2fa6eu,0x3aaafd40u,0x98aeec6cu,0x2ca4d06bu,0xf229b634u,0x95599168u,0xd8ce49a6u,0xc1cfc15eu,0xbfd94999u,0x8968489bu,0x30faedcfu,0x97529908u,0x2599a818u,0x99910e9cu,0x45c8645u,0xe6a5b6a1u,0xff739d4fu,0xa9e8e85bu,0xa17fc894u,0x32deb747u,0xb996e88au,0xa421b91u,0xce05dd52u,0x22227857u,0x82f31a2eu,0xc035b57du,0xb454854u,0xab397159u,0x7470f3a9u,0x4bb258du,0xefa769f0u,0x81185da3u,0xa6f584ccu,0x9a1b02b1u,0x1e1bdab7u,0x3aeed4d2u,0x4084fe5u,0x7621f5bau,0x969110b2u,0x9ea6e54du,0x18b5859eu,0x2d856f84u,0x11c5dac2u,0xa7cf6907u,0x8dde05adu,0x57e8ffc3u,0x127418bfu,0x9d02u,0x0u}};
 C::BUDGET large{};
 if(W::construct(large,src,wide)!=P::STATUS::EXACT||R::cmp(wide.reciprocal.denominator,exact)||
 !W::guarded(wide)||wide.denominator.block[3].bits!=384)return 9;
 W::XYZ recovered{};if(!W::recover(wide,recovered)||!W::same_source(src,recovered))return 10;
 if(W::audit(large,src,wide)!=P::STATUS::EXACT)return 11;
 C::BUDGET exhausted{};
 for(unsigned i=0;i<4096;++i)if(exhausted.admit(C::OP::ADD)!=C::STEP::EXACT)return 12;
 if(W::construct(exhausted,src,wide)!=P::STATUS::O_LIMIT||!exhausted.stopped()||
 !W::guarded(wide)||R::cmp(wide.reciprocal.denominator,exact))return 13;
 P::LEGACY::XYZ legacy{};
 constexpr L::I lo=-9223372036854775807LL-1;
 C::BUDGET endpoints{};P::LEGACY::PERFECT_LONGA g{};
 const P::LEGACY::NAT minimum{{0u,0u,0u,0xc0000000u,0u}};
 if(!P::lift({lo,lo,lo},legacy)||P::LEGACY::construct(endpoints,legacy,g)!=P::STATUS::EXACT||
 R::cmp(g.reciprocal.denominator,minimum))return 14;
 L::CERVIX m{};auto& core=m.coreao;core.context={1,2,3,true,-18};
 if(!V::J::construct(core.reasonable))return 15;
 unsigned index=0;for(auto view:V::VIEWS)for(auto role:V::ROUTES){
 ++index;core.witness[index-1]={view,role,core.context,V::STATUS::PASS,index};}
 L::LONELY_Y key{core.context,V::VIEWS[0],1,{3,-4,12},L::PROFILE::SIGNED64};
 L::PHASE phase{key,1,1,100};L::JOURNAL_RECEIPT receipt{key,1,2,2,100,101};
 P::PHASE_LONGA t{};C::BUDGET journal{};
 if(P::advance(m,journal,phase,receipt,t)!=L::STATUS::EXACT||
 phase.phase!=2||!P::LEGACY::guarded(t.field)||t.field.reciprocal.denominator.limb[0]!=169)return 16;
 if(P::advance(m,journal,phase,receipt,t)!=L::STATUS::MISMATCH||phase.phase!=2||
 t.transition.after.phase!=2)return 17;
 return P::NATIVE_QUALIFIED||P::DURABLE_JOURNAL_VERIFIED||!P::RELEASE_HOLD?18:0;
}
