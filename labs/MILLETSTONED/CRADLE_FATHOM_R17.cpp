/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../../shared/DONBASS_FATHOM_THAGHTCHER_R17.hpp"
namespace F=SWE::DONBASS::BUF33::FATHOM_R17;
namespace R=F::R;
using Q=F::Q<8>;
constexpr Q number(R::U n,R::U d=1,bool negative=false) noexcept {
 Q v{};if(R::make(negative,n,d,v)!=R::STATE::EXACT)v.denominator={};return v;
}
int main(){
 F::BASES<8> b{};
 if(!F::fathom(number(2),number(3),number(5),b))return 1;
 for(unsigned i=0;i<10;++i)if(!F::same(b.value[i],number(i+1)))return 2;
 if(b.observed!=22u||b.derived!=1001u)return 3;
 if(F::fathom(number(2),number(3),number(6),b))return 4;
 for(unsigned i=0;i<10;++i)if(!F::same(b.value[i],number(i+1)))return 5;
 if(!F::fathom(number(3,2,true),number(1,1,true),number(0),b)||
    !F::same(b.value[0],number(2,1,true))||
    !F::same(b.value[3],number(1,2,true))||
    !F::same(b.value[9],number(5,2)))return 6;
 F::SPHERE<8> s{};F::ARC<8> a{};
 if(!F::sphere(number(3,1,true),s)||s.state!=F::STATE::FINITE||
    !F::same(s.radius,number(3))||!F::same(s.area_pi,number(36)))return 7;
 if(!F::thaghtcher(s,number(2),a)||!F::same(a.radius_squared,number(5))||
    !F::same(a.upper_pi,number(6))||!F::same(a.lower_pi,number(30)))return 8;
 if(!F::thaghtcher(s,number(3),a)||!F::same(a.upper_pi,number(0))||
    !F::same(a.radius_squared,number(0))||!F::same(a.lower_pi,number(36)))return 9;
 if(F::thaghtcher(s,number(4),a)||!F::same(a.lower_pi,number(36)))return 10;
 if(!F::thaghtcher(s,number(3,1,true),a)||
    !F::same(a.upper_pi,number(36))||!F::same(a.lower_pi,number(0)))return 11;
 if(!F::sphere(number(0),s)||!F::thaghtcher(s,number(0),a)||
    !F::same(a.whole_pi,number(0)))return 12;
 if(!F::sphere(R::infinity<8>(true),s)||s.state!=F::STATE::LIMIT||
    s.signed_radius.kind!=R::KIND::NEGATIVE_INFINITY||
    s.area_pi.kind!=R::KIND::POSITIVE_INFINITY||F::thaghtcher(s,number(0),a))return 13;
 if(!F::sphere(R::infinity<8>(false),s)||s.state!=F::STATE::LIMIT||
    s.signed_radius.kind!=R::KIND::POSITIVE_INFINITY)return 14;
 Q large{};large.numerator={{0x797ebd01u,0x7932278cu,0x56d4af8fu,0x2bu}};
 const R::NAT<8> expected{{0x2a19e804u,0x1085206u,0xedef8d92u,0x91623df3u,0x6934bbbfu,0x239a4369u,0x1d59u}};
 if(!F::sphere(large,s)||R::cmp(s.area_pi.numerator,expected)||
    R::cmp(s.area_pi.denominator,R::one<8>()))return 15;
 auto malformed=s;malformed.area_pi=number(1);
 if(F::thaghtcher(malformed,number(0),a)||!F::same(a.whole_pi,number(0)))return 16;
 F::Q<1> huge{};huge.numerator.limb[0]=0xffffffffu;F::SPHERE<1> small{};
 if(F::sphere(huge,small)||small.state!=F::STATE::HOLD)return 17;
 F::FATHOM_HOLE<8> h{};
 if(!F::pull_fathom(number(155,4),number(74),number(9),h)||
    !h.magnitude_matches||!F::same(h.missing_squared,number(81)))return 19;
 if(!F::pull_fathom(number(155,4),number(74),number(9,1,true),h)||
    !h.magnitude_matches||!h.candidate.negative)return 20;
 if(!F::pull_fathom(number(155,4),number(74),number(8),h)||
    h.magnitude_matches)return 21;
 if(F::pull_fathom(number(155,4),number(156),number(9),h)||
    !F::same(h.candidate,number(8)))return 22;
 if(F::FASTPI_DEFINED||F::NATIVE_QUALIFIED||!F::RELEASE_HOLD)return 18;
 return 0;
}
