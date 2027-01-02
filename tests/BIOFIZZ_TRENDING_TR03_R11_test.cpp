/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#include "../shared/BIOFIZZ/BIOFIZZ_TRENDING_TR03_R11.hpp"
#if !defined(_MSC_VER) || !defined(_M_X64) || defined(__clang__)
#error Native AMD64 MSVC required
#endif
namespace V=GLONASS::BIOFIZZ::TRENDING_TR03_R11;
constexpr V::Request real[3]={
 {1,1,{1,3,5},{14563,24093,44033,5105,11657,25378,5498,9097,16989},511,0},
 {2,1,{1,3,5},{711,6248,27279,3445,5676,9771,5723,10127,26891},511,0},
 {3,1,{1,2,3},{337,284,183,247,252,216,182,202,225},511,0}};
constexpr V::W residual[3][3]={{10410,7169,4293},{15494,1864,12360},{-48,-41,3}};
constexpr unsigned perms[6][3]={{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
constexpr unsigned counts[3][3]={{4,2,0},{6,0,0},{1,2,3}}; // no match, TRENDY only, any SEXY
constexpr bool real_fixture(unsigned k){
 V::Report r{};if(!V::evaluate(real[k],r)||!r.crown_available||r.all_rows_inside)return false;
 for(unsigned j=0;j<3;++j)if(r.row[j].residual_numerator!=residual[k][j]*r.row[j].denominator)return false;
 return r.crown.sexy==(k==2?1u:0u);
}
constexpr bool controls(){
 V::Request q{4,1,{1,2,3},{1,2,3,4,5,6,7,8,9},511,0};V::Report a{},b{};
 if(!V::evaluate(q,a)||a.sexy_vs_linear!=V::Control::false_negative||!a.all_rows_inside)return false;
 for(unsigned i=0;i<9;++i)q.y[i]=static_cast<int>(900u-100u*i);
 if(!V::evaluate(q,a)||a.sexy_vs_linear!=V::Control::agree_accept)return false;
 q.y[8]=1;
 if(!V::evaluate(q,b)||b.sexy_vs_linear!=V::Control::false_positive||
 !V::B::same_summary(a.crown,b.crown)||b.row[2].residual_numerator!=-99)return false;
 q.tolerance=99;if(!V::evaluate(q,b)||!b.all_rows_inside)return false;
 q.tolerance=98;if(!V::evaluate(q,b)||b.all_rows_inside)return false;
 q.present=255;if(!V::evaluate(q,b)||b.crown_available||b.row[2].fit!=V::Fit::missing||b.all_rows_observed)return false;
 q.present=511;q.y[8]=q.y[7];if(!V::evaluate(q,b)||b.crown_available)return false;
 q.x[2]=q.x[1];if(V::evaluate(q,b)||b.crown_available)return false;
 return true;
}
constexpr bool uneven(){
 V::Request q{5,1,{0,2,5},{1,5,11,0,0,0,-4,-8,-14},511,0};
 V::Report r{};if(!V::evaluate(q,r)||!r.all_rows_inside||r.crown_available)return false;
 return r.row[0].prediction_numerator==22&&r.row[2].prediction_numerator==-28;
}
static_assert(controls());static_assert(uneven());
static_assert(real_fixture(0));static_assert(real_fixture(1));static_assert(real_fixture(2));
int main(){
 if(!controls()||!uneven())return 1;
 for(unsigned k=0;k<3;++k){
  if(!real_fixture(k))return 2;
  unsigned tally[3]{};
  for(unsigned p=0;p<6;++p){
   auto q=real[k];for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)q.y[3*i+j]=real[k].y[3*perms[p][i]+j];
   V::Report r{};if(!V::evaluate(q,r)||!r.crown_available)return 3;
   for(unsigned i=0;i<3;++i)if(r.row[i].residual_numerator!=residual[k][perms[p][i]]*r.row[i].denominator)return 4;
   ++tally[r.crown.sexy?2:r.crown.trendy?1:0];
  }
  for(unsigned i=0;i<3;++i)if(tally[i]!=counts[k][i])return 5;
 }
 return 0;
}
