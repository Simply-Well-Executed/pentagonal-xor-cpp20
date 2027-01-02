/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TRENDING_XX_R10.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace B=GLONASS::BIOFIZZ::TRENDING_XX_R10;namespace R=B::R;namespace T=B::T;
constexpr B::Request input[3]={
 {1,1,B::Unit::usd,B::Axis::income_quintile,{{14563,24093,44033,5105,11657,25378,5498,9097,16989}},123456789u},
 {2,1,B::Unit::usd,B::Axis::income_quintile,{{711,6248,27279,3445,5676,9771,5723,10127,26891}},0},
 {3,1,B::Unit::tenth_percentage_point,B::Axis::adult_income_quintile,{{337,284,183,247,252,216,182,202,225}},387420488u}};
constexpr R::Summary expected[3]={{144,1,0,93,145},{145,0,0,145,145},{141,3,1,80,80}};
constexpr bool fixture(unsigned k){
 B::Preview z{};if(B::preview(input[k],z)!=B::Status::PASS||!B::audit(input[k],z)||!B::same_summary(z.summary,expected[k]))return false;
 for(unsigned j=0;j<3;++j){
  const auto d=k<2?T::Direction::rising:j==0?T::Direction::falling:j==1?T::Direction::mixed:T::Direction::rising;
  if(z.row[j]!=d)return false;
 }
 if(k==0){
  const auto& s=z.station[93];if(s.origin[3]!=0||s.origin[8]!=2||s.observed[4]!=5498||s.observed[5]!=9097||s.observed[6]!=16989)return false;
 }
 if(k==2){
  const auto& s=z.station[80];if(s.classification!=R::Class::sexy||s.origin[3]!=4||s.origin[8]!=0)return false;
 }
 return true;
}
static_assert(fixture(0));static_assert(fixture(1));static_assert(fixture(2));
int main(){
 for(unsigned k=0;k<3;++k)if(!fixture(k))return 1;
 B::Preview z{};if(B::preview(input[0],z)!=B::Status::PASS)return 2;
 auto q=input[0];q.generation=2;if(B::audit(q,z))return 3;
 q=input[0];q.source=0;if(B::preview(q,z)!=B::Status::REJECTED||!B::audit(input[0],z))return 4;
 q=input[0];q.observations.lane[1]=q.observations.lane[0];if(B::preview(q,z)!=B::Status::HOLD||!B::audit(input[0],z))return 5;
 z.station[93].origin[3]=1;if(B::audit(input[0],z))return 6;
 z.station[93].origin[3]=0;z.publish_authorized=true;if(B::audit(input[0],z))return 7;
 return 0;
}
