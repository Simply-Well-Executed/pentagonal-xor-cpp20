/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
    (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_VOXUM_CAT_LAB_R01.hpp"
namespace {
using namespace SWE::BIOFIZZ::VOXUM_CAT_LAB_R01;
constexpr RedB B{true,1ULL,72ULL};
constexpr Input input(Overlap a) noexcept{return {true,2ULL,72ULL,a};}
constexpr bool check(Overlap a,const Witness& w) noexcept {
 const I k=a.k,g=a.g,h=a.h,l=a.l,D=2LL*k*k;
 const Matrix<2ULL> S{{{{k*k,0LL},{k*g,k*h}},{{k*g,-k*h},{k*k,0LL}}},D};
 const Matrix<2ULL> E{{{{k*k+g*g+h*h,0LL},{g*l,-h*l}},{{g*l,h*l},{l*l,0LL}}},D};
 if(!(w.ground==B)||!(w.source==input(a))||w.joint.d!=D||!(w.system==S)||!(w.environment==E))return false;
 I tr=0LL;for(U r=0ULL;r<4ULL;++r){
  tr+=w.joint.cell[r][r].r;
  for(U c=0ULL;c<4ULL;++c){
   const auto x=w.joint.cell[r][c],y=w.joint.cell[c][r];
   if(x.r!=y.r||x.i!=-y.i)return false;
  }
 }
 if(tr!=D||w.joint_purity!=Ratio{D*D,D*D}||
    w.system_purity!=Ratio{2LL*k*k*(k*k+g*g+h*h),D*D}||w.environment_purity!=w.system_purity)return false;
 if(w.x_plus!=Ratio{D+2LL*k*g,2LL*D}||w.y_plus!=Ratio{D-2LL*k*h,2LL*D})return false;
 if(w.visibility2!=Ratio{g*g+h*h,k*k}||w.distinguishability2!=Ratio{l*l,k*k})return false;
 const Matrix<2ULL> block0{{{{k*k,0LL},{k*g,k*h}},{{k*g,-k*h},{g*g+h*h,0LL}}},D};
 const Matrix<2ULL> block1{{{{0LL,0LL},{0LL,0LL}},{{0LL,0LL},{l*l,0LL}}},D};
 const Matrix<2ULL> blocks[2]={block0,block1};
 I total=0LL;
 for(U e=0ULL;e<2ULL;++e){
  const auto& q=w.outcome[e];const auto n=e==0ULL?k*k+g*g+h*h:l*l;
  if(q.block!=blocks[e]||q.probability!=Ratio{n,D}||q.defined!=(n!=0LL))return false;
  auto conditional=blocks[e];
  if(n){conditional.d=n;if(q.conditional!=conditional)return false;}
  else if(q.conditional!=Matrix<2ULL>{})return false;
  total+=n;
 }
 return total==D;
}
constexpr bool sample() noexcept {
 Witness w{},z{};const Overlap complex{3LL,4LL,12LL,13LL};
 if(evaluate(B,input(complex),w)!=Status::candidate_only||!check(complex,w))return false;
 if(w.joint.cell[2][3]!=Complex{36LL,-48LL}||w.joint.cell[0][2]!=Complex{39LL,52LL})return false;
 if(evaluate(B,input({0,0,1,1}),w)!=Status::candidate_only||
    evaluate(B,input({0,0,-1,1}),z)!=Status::candidate_only||
    w.system!=z.system||w.joint.cell[0][3]!=Complex{1,0}||z.joint.cell[0][3]!=Complex{-1,0})return false;
 if(evaluate(B,input({3,4,0,5}),w)!=Status::candidate_only||w.outcome[1].defined||
    w.x_plus!=Ratio{80,100}||w.y_plus!=Ratio{10,100})return false;
 if(evaluate(B,input({0,0,1024,1024}),w)!=Status::candidate_only||!check({0,0,1024,1024},w))return false;
 const Witness prior=w;constexpr I lo=-9223372036854775807LL-1LL,hi=9223372036854775807LL;
 constexpr Overlap bad[]={{0,0,0,0},{0,0,1025,1025},{0,0,0,-1},{lo,0,0,1},{0,hi,0,1},{0,0,lo,1},{1,1,1,1},{0,0,0,1}};
 for(auto a:bad)if(evaluate(B,input(a),w)!=Status::reject_range||w!=prior)return false;
 auto missing=input(complex);missing.present=false;
 if(evaluate(B,missing,w)!=Status::short_missing||w!=prior)return false;
 auto wrong=input(complex);++wrong.run;
 return evaluate(B,wrong,w)==Status::reject_binding&&w==prior;
}
bool sweep() noexcept {
 U valid=0ULL,excluded=0ULL,zero=0ULL;
 for(I k=1LL;k<=32LL;++k)for(I g=-k;g<=k;++g)for(I h=-k;h<=k;++h){
  const I n=k*k-g*g-h*h;
  if(n<0LL){++excluded;continue;}
  I l=0LL;while(l*l<n)++l;
  if(l*l!=n){++excluded;continue;}
  Witness w{};const Overlap a{g,h,l,k};
  if(evaluate(B,input(a),w)!=Status::candidate_only||!check(a,w))return false;
  ++valid;if(!w.outcome[1].defined)++zero;
 }
 return valid==1464ULL&&excluded==46440ULL&&zero==216ULL;
}
constexpr History history() noexcept {
 History h{};for(U i=0ULL;i<44ULL;++i)
  h.item[i]={72ULL,i+1ULL,100ULL+i,i%11ULL,static_cast<Form>(i%4ULL),i!=20ULL,
    static_cast<I>(i%3ULL),-static_cast<I>(i%5ULL),(i==16ULL||i==27ULL)?8ULL:0ULL};
 return h;
}
bool custody() noexcept {
 const History h=history();History v{},z{};U cases=0ULL;
 constexpr U base[11]={0,5,6,1,2,7,8,3,4,9,10};
 for(U d=0ULL;d<2ULL;++d)for(U s=0ULL;s<=44ULL;++s){
  U ids[11]{};for(U i=0ULL;i<11ULL;++i)ids[i]=base[i];
  for(U t=0ULL;t<s;++t){
   if(!d){const U first=ids[0];for(U j=0ULL;j<10ULL;++j)ids[j]=ids[j+1ULL];ids[10]=first;}
   else {const U last=ids[10];for(U j=10ULL;j>0ULL;--j)ids[j]=ids[j-1ULL];ids[0]=last;}
  }
  if(reorder(B,h,s,d!=0ULL,v)!=Status::candidate_only)return false;
  for(U j=0ULL;j<44ULL;++j)if(v.item[j]!=h.item[11ULL*(j/11ULL)+ids[j%11ULL]])return false;
  if(restore(B,v,s,d!=0ULL,z)!=Status::candidate_only||z!=h||audit(B,h,z)!=Status::short_missing)return false;
  ++cases;
 }
 if(cases!=90ULL)return false;
 for(U i=0ULL;i<44ULL;++i)for(U f=0ULL;f<9ULL;++f){
  auto bad=h;auto& r=bad.item[i];
  switch(f){
   case 0:++r.source;break;case 1:r.form=static_cast<Form>((static_cast<U>(r.form)+1ULL)%4ULL);break;
   case 2:r.present=!r.present;break;case 3:++r.real;break;case 4:++r.imag;break;case 5:++r.discrepancy;break;
   case 6:++r.run;break;case 7:++r.sequence;break;default:++r.role;break;
  }
  if(audit(B,h,bad)!=(f<6ULL?Status::reject_content:Status::reject_binding))return false;
 }
 auto bad=h;bad.item[16].discrepancy=bad.item[27].discrepancy=0ULL;
 if(audit(B,h,bad)!=Status::reject_content||audit(B,bad,bad)!=Status::short_missing)return false;
 auto complete=h;complete.item[20].present=true;
 if(audit(B,complete,complete)!=Status::candidate_only)return false;
 if(reorder(B,h,~U{0},false,v)!=Status::candidate_only||restore(B,v,~U{0},false,z)!=Status::candidate_only||z!=h)return false;
 ++v.item[0].sequence;
 return restore(B,v,~U{0},false,z)==Status::reject_binding&&z==h;
}
static_assert(sample());
}
int main(){return sample()&&sweep()&&custody()?0:1;}
