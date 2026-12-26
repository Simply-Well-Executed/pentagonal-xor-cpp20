/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_SLIPLIDINGLONGA_R15.hpp"
namespace C=SWE::DONBASS::BUF33::CENTRIX_R15;
namespace R=C::R;
namespace S=C::S;
template<unsigned N> constexpr bool number(const R::NAT<N>& n,R::U v) noexcept {
 R::NAT<N> a{};return R::import(v,a)&&R::cmp(a,n)==0;
}
template<unsigned N> constexpr bool same_axis(typename C::MODEL<N>::Vec9a& a,R::U base,R::U exponent) noexcept {
 typename C::MODEL<N>::Vec9a v{};
 for(unsigned i=0;i<3;++i)if(!C::power(base,exponent,v.input[i]))return false;
 a=v;return true;
}
constexpr bool parity32() noexcept {
 for(unsigned k=0;k<32;++k){
  C::PENTAGONAL_XOR p{};unsigned ones=0;
  for(unsigned i=0;i<5;++i){p.lane[i]=((k>>i)&1u)!=0;ones+=p.lane[i]?1u:0u;}
  if(p.parity()!=((ones%2)!=0)||p.complete()!=(k==31))return false;
 }
 return true;
}
static_assert(parity32());
int main(){
 using A=C::MODEL<4>;A::Vec9a src{};A::SLIPLIDINGLONGA b{};
 // n is pre-division summed numerator; coordinate = n/2.
 if(!same_axis<4>(src,2,65)||!A::construct(src,b)||!A::audit(src,b).complete())return 1;
 A::NAT p4{},p5{};p4.limb[8]=0x30u;p5.limb[10]=0x60u;
 if(R::cmp(p4,b.buffer.Pwhole4.exact.numerator)||
    R::cmp(p5,b.Pwhole5.exact.numerator)||
    !number(b.buffer.Pwhole4.exact.denominator,16)||
    !number(b.Pwhole5.exact.denominator,32))return 2;
 if(b.buffer.Pwhole4.numerator.block[0].bits!=384||
    b.Pwhole5.numerator.block[0].bits!=384)return 3;
 if(!same_axis<4>(src,3,64)||!A::construct(src,b)||!A::audit(src,b).complete())return 4;
 const A::NAT c4{{0x1592dc03u,0x76311d8du,0x160c77f5u,0x60e6119au,0x1b01358au,0xfc76c784u,0x27effe85u,0x5709cc28u,0xc4ea996u,0xe0e0a1e5u,0xf49a1dc2u,0x2c74e58u,0xa17f35u}};
 const A::NAT c5{{0x367b1303u,0x83101564u,0x93524e26u,0x3870fa1bu,0x8ea7409au,0x93d7f70bu,0x861b636fu,0xd7561bc9u,0x28986163u,0x2453303au,0xca190671u,0x2f5c62cdu,0xfff5f1eeu,0x7f46f0b4u,0x5ec72a96u,0x1b5724cfu}};
 if(R::cmp(c4,b.buffer.Pwhole4.exact.numerator)||R::cmp(c5,b.Pwhole5.exact.numerator)||
    b.buffer.Pwhole4.numerator.block[0].bits!=448||b.Pwhole5.numerator.block[0].bits!=512)return 5;
 // Independent flags: two corrupted lanes can leave odd parity true.
 auto changed=b;changed.fifth[0].exact.negative=true;
 auto audit=A::audit(src,changed);
 if(audit.lane[C::JEWLAS5]||audit.parity()||audit.complete())return 6;
 changed.buffer.cell[0][2].numerator.block[0].limb[0]^=1u;
 audit=A::audit(src,changed);
 if(audit.lane[C::AND3Y]||audit.lane[C::JEWLAS5]||!audit.parity()||audit.complete())return 7;
 // Sign cancellation retains nonnegative zero, fourth power retains magnitude.
 A::Vec9a cancel{};cancel.input[0]=src.input[0];cancel.input[1]=src.input[0];cancel.input[1].negative=true;
 if(!A::construct(cancel,b)||!A::audit(cancel,b).complete()||
    !R::zero(b.Pwhole5.exact.numerator)||b.Pwhole5.exact.negative||
    R::zero(b.buffer.Pwhole4.exact.numerator))return 8;
 // Larger than any individual 512-bit transport register.
 using D=C::MODEL<8>;D::Vec9a big{};D::SLIPLIDINGLONGA wide{};
 if(!same_axis<8>(big,3,128)||!D::construct(big,wide)||!D::audit(big,wide).complete())return 9;
 const D::NAT big5{{0x2e192603u,0x15147fd8u,0x58b49ca2u,0x8721aa63u,0x13140490u,0x40734f29u,0xf36e9822u,0x63f57489u,0x5e4c11aau,0xb10a24bfu,0xb0939126u,0x864dc5c4u,0xe20e8356u,0xd9e312e1u,0xc9a69a33u,0xf2f4dcc1u,0x368612d6u,0x28123912u,0x2ebaf447u,0x32a6d3f4u,0x390c87f5u,0x87b6244cu,0x372edf32u,0x1da31420u,0xf31bd53bu,0x762d8b30u,0x508d1bc4u,0x34247796u,0xc6a7e8bbu,0xa192e21u,0xed6922ffu,0xf92a79u}};
 if(R::cmp(big5,wide.Pwhole5.exact.numerator)||
    wide.Pwhole5.numerator.block[0].bits!=512||
    wide.Pwhole5.numerator.block[1].bits!=512||
    wide.Pwhole5.numerator.block[2].bits!=32)return 10;
 auto r0=wide.Pwhole5.numerator.block[0];wide.Pwhole5.numerator.block[0]=wide.Pwhole5.numerator.block[1];wide.Pwhole5.numerator.block[1]=r0;
 if(D::audit(big,wide).lane[C::JEWLAS5])return 11;
 // Capacity exhaustion never commits partial power.
 C::SIGNED<1> keep{};
 if(!C::power(2,31,keep)||C::power(2,32,keep)||!number(keep.magnitude,2147483648ULL)||
    C::power(0,0,keep)||!number(keep.magnitude,2147483648ULL))return 12;
 // The full source-limb endpoint, including pair sum beyond its input width.
 using E=C::MODEL<1>;E::Vec9a full{};E::SLIPLIDINGLONGA edge{};
 for(unsigned i=0;i<3;++i){full.input[i].magnitude.limb[0]=0xffffffffu;full.hypothetical[i]=full.input[i];}
 if(!E::construct(full,edge)||!E::audit(full,edge).complete())return 13;
 const E::NAT e4{{0x30u,0xffffff40u,0x11fu,0xffffff40u,0x2fu,0u}};
 const E::NAT e5{{0xffffffa0u,0x1dfu,0xfffffc40u,0x3bfu,0xfffffe20u,0x5fu}};
 if(R::cmp(e4,edge.buffer.Pwhole4.exact.numerator)||R::cmp(e5,edge.Pwhole5.exact.numerator))return 14;
 // Negative zero source invalid; caller result must survive intact.
 auto invalid=full;invalid.input[0]={};invalid.input[0].negative=true;
 if(E::construct(invalid,edge)||!E::audit(full,edge).complete())return 15;
 // Direct coordinate (not just numerator) 3^64: both source operands equal.
 if(!same_axis<4>(src,3,64))return 17;
 for(unsigned i=0;i<3;++i)src.hypothetical[i]=src.input[i];
 if(!A::construct(src,b)||!A::audit(src,b).complete())return 18;
 const A::NAT direct5{{0xcf626060u,0x6202ac86u,0x6a49c4d0u,0xe1f4372u,0xd4e81347u,0x7afee171u,0xc36c6df2u,0xeac37930u,0x130c2c7au,0x8a660745u,0x4320ce24u,0xeb8c59b9u,0xfebe3dc5u,0xe8de169fu,0xd8e552cfu,0x6ae499ebu,0x3u}};
 if(R::cmp(direct5,b.Pwhole5.exact.numerator)||
    b.Pwhole5.numerator.block[1].limb[0]!=3u)return 19;
 // Original R13 source fixture and signed fifth-power reversal.
 A::Vec9a original{};
 const R::U first[3]={5,3,4},second[3]={4,2,3};
 for(unsigned i=0;i<3;++i){
  if(!R::import(first[i],original.input[i].magnitude)||
     !R::import(second[i],original.hypothetical[i].magnitude))return 20;
 }
 if(!A::construct(original,b)||!number(b.buffer.Pwhole4.exact.numerator,9587)||
    !number(b.Pwhole5.exact.numerator,78981)||!A::audit(original,b).complete())return 21;
 for(unsigned i=0;i<3;++i){original.input[i].negative=true;original.hypothetical[i].negative=true;}
 if(!A::construct(original,b)||!b.Pwhole5.exact.negative||
    !number(b.Pwhole5.exact.numerator,78981)||b.buffer.Pwhole4.exact.negative)return 22;
 if(!parity32()||C::NATIVE_QUALIFIED||C::FASTPI_DEFINED||!C::RELEASE_HOLD)return 16;
 return 0;
}
