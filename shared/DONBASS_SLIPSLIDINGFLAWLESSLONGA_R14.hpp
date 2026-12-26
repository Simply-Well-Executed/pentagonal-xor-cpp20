/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#pragma once
#include "DONBASS_BUF33.hpp"
#include "FLAWLESS.hpp"
#include "slipslidingtoolong.hpp"
// New composition, not a replacement of any historical LONGA family.
namespace SWE::DONBASS::BUF33::WIDE_R14 {
namespace S=::swe::slipslidingtoolong;
namespace F=::GLONASS::FLAWLESS;
namespace R=F::R;
inline constexpr unsigned LIMBS=12; // 384 bits, >= 258-bit quartic requirement
using NAT=R::NAT<LIMBS>;
using Q=F::Q<LIMBS>;
using I=long long;
using U=R::U;
static_assert(sizeof(I)==8&&sizeof(U)==8&&LIMBS<=S::MAX_LIMBS);
struct SLIPSLIDINGFLAWLESSLONGA {
 Q exact{};
 S::Register numerator{},denominator{};
};
// Guarded lossless transport only; no rounding or authentication claim.
// A checksum uses its existing intentional modular arithmetic.
constexpr bool pack_nat(const NAT& n,S::u32 tag,S::Register& out) noexcept {
 auto wide=S::make_register(384,tag);
 for(unsigned i=0;i<LIMBS;++i)wide.limb[i]=n.limb[i];
 wide.digest=S::checksum(wide);
 for(unsigned bits:S::WIDTHS){
  if(bits>384)break;
  const auto p=S::GLINTING(wide,bits);
  if(p.status==S::Result::REJECT_LOSS)continue;
  if(p.status!=S::Result::PASS)return false;
  const auto back=S::GLIZZING(p.value,384);
  if(back.status!=S::Result::PASS||!S::same(back.value,wide))return false;
  out=p.value;return true;
 }
 return false;
}
constexpr bool seal(const Q& q,SLIPSLIDINGFLAWLESSLONGA& out) noexcept {
 if(!R::accounting(q))return false;
 SLIPSLIDINGFLAWLESSLONGA b{};b.exact=q;
 if(!pack_nat(q.numerator,q.negative?3u:1u,b.numerator)||!pack_nat(q.denominator,2,b.denominator))return false;
 out=b;return true;
}
constexpr bool consistent(const SLIPSLIDINGFLAWLESSLONGA& b) noexcept {
 SLIPSLIDINGFLAWLESSLONGA expected{};
 return seal(b.exact,expected)&&S::same(expected.numerator,b.numerator)&&
 S::same(expected.denominator,b.denominator);
}
// Exact signed magnitude; safe even for LLONG_MIN.
struct SIGNED_NAT { NAT magnitude{};bool negative{}; };
constexpr U magnitude(I x) noexcept {return x<0?U(-(x+1))+1:U(x);}
constexpr bool signed_sum(I x,I y,SIGNED_NAT& out) noexcept {
 NAT a{},b{},v{};
 if(!R::import(magnitude(x),a)||!R::import(magnitude(y),b))return false;
 bool neg=false;
 if((x<0)==(y<0)){if(!R::add(a,b,v))return false;neg=x<0;}
 else if(R::cmp(a,b)>=0){if(!R::sub(a,b,v))return false;neg=x<0;}
 else {if(!R::sub(b,a,v))return false;neg=y<0;}
 out={v,neg&&!R::zero(v)};return true;
}
constexpr bool fraction(const NAT& n,const NAT& d,bool neg,SLIPSLIDINGFLAWLESSLONGA& out) noexcept {
 Q q{};q.numerator=n;q.denominator=d;q.negative=neg&&!R::zero(n);
 return seal(q,out);
}
struct Buf33 {
 Vec9aProjection source{}; // original full signed-64 operands, not normalized
 SLIPSLIDINGFLAWLESSLONGA cell[3][3]{};
 SLIPSLIDINGFLAWLESSLONGA Pwhole{},quadratic{};
};
// |n| <= 2^64; n^4 <= 2^256; sum <= 3*2^256 < 2^258.
// q+4 < 2^130; 2|n| <= 2^65. All fit 384-bit storage.
// No R13 ±40000 restriction or signed scalar multiplication.
constexpr bool construct(Vec9aProjection src,Buf33& out) noexcept {
 const I x[]={src.input.z,src.input.x,src.input.y};
 const I y[]={src.hypothetical.z,src.hypothetical.x,src.hypothetical.y};
 SIGNED_NAT n[3]{};NAT p4[3]{},q{},p{},two{},four{},sixteen{},den{};
 if(!R::import(2,two)||!R::import(4,four)||!R::import(16,sixteen))return false;
 for(unsigned i=0;i<3;++i){
  NAT sq{};
  if(!signed_sum(x[i],y[i],n[i])||!R::mul(n[i].magnitude,n[i].magnitude,sq)||
     !R::mul(sq,sq,p4[i])||!R::add(q,sq,q)||!R::add(p,p4[i],p))return false;
 }
 if(!R::add(q,four,den))return false;
 Buf33 b{};b.source=src;
 if(!fraction(p,sixteen,false,b.Pwhole)||!fraction(q,four,false,b.quadratic))return false;
 for(unsigned i=0;i<3;++i){
  NAT doubled{};
  if(!R::add(n[i].magnitude,n[i].magnitude,doubled)||
     !fraction(n[i].magnitude,two,n[i].negative,b.cell[i][COORDINATE])||
     !fraction(p4[i],sixteen,false,b.cell[i][JEWLAS4])||
     !fraction(doubled,den,n[i].negative,b.cell[i][COUSIN]))return false;
 }
 out=b;return true;
}
// And3y is a view of the same exact cousin column, never copied numeric authority.
struct And3y {Q z{},x{},y{};};
constexpr And3y cousin(const Buf33& b) noexcept {
 return {b.cell[0][COUSIN].exact,b.cell[1][COUSIN].exact,b.cell[2][COUSIN].exact};
}
inline constexpr bool NATIVE_QUALIFIED=false,FASTPI_DEFINED=false,RELEASE_HOLD=true;
}
