/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_SOLDAT_XXX_R09.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace R=GLONASS::BIOFIZZ::SOLDAT_XXX_R09;
namespace X=R::X;namespace H=R::H;namespace T=R::T;
// USAFacts p.26 upper-left 3x3, tenths of a percentage point.
constexpr R::Values input[3]={{{14563,24093,44033,5105,11657,25378,5498,9097,16989}},
 {{711,6248,27279,3445,5676,9771,5723,10127,26891}},
 {{337,284,183,247,252,216,182,202,225}}};
constexpr unsigned expected[3][5]={{144,1,0,93,145},{145,0,0,145,145},{141,3,1,80,80}};
constexpr bool fixture(unsigned b){
 R::Encoded e{};if(!R::encode(input[b],e))return false;
 R::Summary s{};if(!R::scan(e.frame,s))return false;
 const auto& n=expected[b];
 if(s.hot!=n[0]||s.trendy!=n[1]||s.sexy!=n[2]||s.first_trendy!=n[3]||s.first_sexy!=n[4])return false;
 auto f=e.frame;
 for(unsigned k=0;k<=144;++k){
  H::Receipt r{};T::Sift sift{};R::Class c{};R::Values recovered{};
  if(!H::press(f,r)||!T::sift(r,sift)||!R::classify(sift,c)||!R::decode(e,f,recovered))return false;
  bool all=true;
  for(unsigned j=0;j<13;++j)if(r.slot[j]<0)all=false;
  const bool pass=f.lane[3]>=5&&f.lane[8]==9;
  if(c!=(pass?(all?R::Class::sexy:R::Class::trendy):R::Class::hot))return false;
  if((b==0&&k==93)||(b==2&&k==80)){
   constexpr int w1[13]={1,4,8,5,-2,-3,-6,7,9,4,0,9,0};
   constexpr int w3[13]={8,2,6,7,4,1,3,5,9,2,0,11,2};
   for(unsigned j=0;j<13;++j)if(r.slot[j]!=(b==0?w1[j]:w3[j]))return false;
  }
  if(k<144&&!X::turn(f,k%9))return false;
  if(k==144)for(unsigned j=0;j<9;++j)if(recovered.lane[j]!=input[b].lane[j])return false;
 }
 auto invalid=input[b];invalid.lane[0]=invalid.lane[1];
 return !R::encode(invalid,e);
}
static_assert(fixture(0));static_assert(fixture(1));static_assert(fixture(2));
int main(){return fixture(0)&&fixture(1)&&fixture(2)?0:1;}
