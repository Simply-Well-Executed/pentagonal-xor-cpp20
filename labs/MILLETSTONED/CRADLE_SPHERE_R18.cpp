/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_SLIPSLIDINGLONGA_SPHERE_R18.hpp"
namespace F=SWE::DONBASS::BUF33::SPHERE_R18;
namespace R=F::R;
using M=F::MODEL<29>;
constexpr char regression[]="-6941239812391239102309128390182391028319082490128490128419280419082419208412904812904812904812904812094812409812490812490812409812490812490182401928419028412098412908412098412098412908412094812094812940812490812490812409182410928412908412908475467430269324896248390652409762752";
constexpr R::NAT<29> expected_source{{0xb7e953c0u,0x85615d3u,0x12caa9du,0xe9bf70e1u,0xd015b76fu,0x64ec7423u,0x762c1763u,0xdc9b0bf7u,0x2300f8dau,0x3ff0b133u,0x931a38c7u,0x271d53a2u,0xe113ad79u,0x89e461a4u,0xb972897bu,0xa7920a39u,0xec58c263u,0xc9f6b117u,0x83c946ffu,0x1ecd7abfu,0x5e8ac961u,0x8ef1d6a3u,0x75365534u,0xd9ea5fc0u,0x523dca74u,0xb1f62c11u,0xd033dc1au,0x4bad353cu,0xc87c0eu}};
constexpr M::NAT expected_area{{0x3b984000u,0xedf3e398u,0xa4192b14u,0x83f6da76u,0x49c98572u,0xa9ceb834u,0xa1fba98au,0x952d53f4u,0xec2e3ac5u,0xf96e38d2u,0x378be9b8u,0xeaabf503u,0x62bbb1b0u,0xb29341aeu,0xc8a6d8d0u,0x556645a3u,0x6339269au,0x73f057bu,0xff652667u,0x25a1226eu,0xc3ebb73eu,0x5d4a6420u,0x9666a062u,0x66443a70u,0x11721916u,0x9a96da84u,0xfdce753fu,0xa7a3a16fu,0x85ff2252u,0xcb7add1eu,0xe65ba228u,0x29086e46u,0x38177548u,0x8889e15fu,0xbcc68b8u,0xd6d5f6u,0x2d152153u,0xace5c564u,0xd1c3cea6u,0x12ec9635u,0xbe9da7c0u,0x461768fu,0x9bd61332u,0x686c0ac6u,0x786f6adeu,0xebbb5348u,0x10213f94u,0xd887d6e8u,0x5a4442c9u,0x7a9b9536u,0x62d6167au,0xb615be10u,0x47176b08u,0x9f3da41cu,0x377816b6u,0x5fa3ff0eu,0x49d062fdu,0x27408u}};
constexpr bool partners() noexcept {
 constexpr unsigned expected[10]={7,8,3,10,6,5,1,2,9,4};
 for(unsigned i=1;i<=10;++i)if(F::partner(i)!=expected[i-1]||F::partner(F::partner(i))!=i)return false;
 return F::partner(0)==0&&F::partner(11)==0;
}
static_assert(partners());
int main(){
 M::SOURCE src{}; M::SLIPSLIDINGLONGA v{};
 if(F::parse(regression,sizeof(regression)-1,src)!=F::STATUS::EXACT||!src.negative||
 R::cmp(src.numerator,expected_source)||R::cmp(src.denominator,R::one<29>()))return 1;
 if(M::construct(src,100,v)!=F::STATUS::EXACT||!M::audit(src,100,v))return 2;
 if(R::cmp(v.whole_pi.exact.numerator,expected_area)||R::cmp(v.whole_pi.exact.denominator,R::one<M::M>())||
 !R::zero(v.upper_pi.exact.numerator)||!R::zero(v.arc_radius_squared.exact.numerator))return 3;
 if(v.whole_pi.numerator.block[0].bits!=512||v.whole_pi.numerator.block[1].bits!=512||
 v.whole_pi.numerator.block[2].bits!=512||v.whole_pi.numerator.block[3].bits!=384)return 4;
 if(v.signed_guard.numerator.block[0].tag==v.radius.numerator.block[0].tag||
 !v.signed_guard.exact.negative||v.radius.exact.negative)return 5;
 auto changed=v;changed.whole_pi.numerator.block[3].limb[0]^=1u;
 if(M::audit(src,100,changed))return 6;
 changed=v;changed.signed_guard.exact.negative=false;
 if(M::audit(src,100,changed))return 7;
 if(M::construct(src,101,v)!=F::STATUS::INVALID||!M::audit(src,100,v))return 8;
 R::RATIONAL<8> small{};
 if(F::parse("7",1,small)!=F::STATUS::EXACT||
 F::parse(regression,sizeof(regression)-1,small)!=F::STATUS::CAPACITY||
 small.numerator.limb[0]!=7)return 9;
 if(F::parse("3/0",3,small)!=F::STATUS::INVALID||small.numerator.limb[0]!=7||
 F::parse("3.5",3,small)!=F::STATUS::INVALID)return 10;
 M::SOURCE frac{};
 if(F::parse("-3/2",4,frac)!=F::STATUS::EXACT||M::construct(frac,0,v)!=F::STATUS::EXACT||
 !M::audit(frac,0,v)||v.whole_pi.exact.numerator.limb[0]!=36||
 v.whole_pi.exact.denominator.limb[0]!=4||v.upper_pi.exact.numerator.limb[0]!=1800||
 v.upper_pi.exact.denominator.limb[0]!=400)return 11;
 if(F::parse("-infinity",9,frac)!=F::STATUS::LIMIT||
 M::construct(frac,0,v)!=F::STATUS::LIMIT||v.whole_pi.exact.kind!=R::KIND::POSITIVE_INFINITY||
 M::audit(frac,0,v))return 12;
 if(F::parse("+infinity",9,frac)!=F::STATUS::LIMIT||M::construct(frac,0,v)!=F::STATUS::LIMIT)return 13;
 if(F::parse("-0",2,frac)!=F::STATUS::EXACT||frac.negative||M::construct(frac,-100,v)!=F::STATUS::EXACT||
 !R::zero(v.whole_pi.exact.numerator)||!M::audit(frac,-100,v))return 14;
 if(!partners()||F::NATIVE_QUALIFIED||!F::RELEASE_HOLD||F::FASTPI_DEFINED)return 15;
 return 0;
}
