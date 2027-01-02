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
#include "../shared/BIOFIZZ/BIOFIZZ_VOXUM_CAT_QUALIFICATION_R02.hpp"
#include "../shared/BIOFIZZ/BIOFIZZ_VOXUM_CAT_JUT_COMPACT_R01.hpp"
namespace {
namespace C=::SWE::BIOFIZZ::VOXUM_CAT_LAB_R01;
namespace Q=::SWE::BIOFIZZ::VOXUM_CAT_QUALIFICATION_R02;
namespace J=::SWE::BIOFIZZ::VOXUM_CAT_JUT_COMPACT_R01;
using namespace C;
constexpr RedB B{true,1ULL,72ULL};
constexpr Input input(Overlap a) noexcept{return {true,2ULL,72ULL,a};}
constexpr bool admitted(Overlap a) noexcept {
 const auto in=input(a);Witness e{},c{};J::Reduced r{};
 if(C::evaluate(B,in,e)!=Status::candidate_only||J::evaluate(B,in,c)!=Status::candidate_only||
    Q::verify(B,in,e)!=Status::candidate_only||Q::verify(B,in,c)!=Status::candidate_only||e!=c)return false;
 if(J::reduce(B,in,r)!=Status::candidate_only||r.ground!=B||r.source!=in||r.system!=e.system||r.environment!=e.environment)return false;
 for(U j=0ULL;j<2ULL;++j){
  Matrix<2ULL> dest{};dest.d=7LL;const auto prior=dest;
  const auto st=Q::conditional(B,in,c,j,dest);
  if(c.outcome[j].defined){if(st!=Q::Conditional::available||dest!=c.outcome[j].conditional)return false;}
  else if(st!=Q::Conditional::impossible||dest!=prior)return false;
 }
 return true;
}
constexpr bool reject(const RedB& b,const Input& in,Status want) noexcept {
 Witness e{},c{};e.joint.d=17LL;c=e;const auto prior=e;
 J::Reduced r{};r.system.d=19LL;const auto before=r;
 return C::evaluate(b,in,e)==want&&J::evaluate(b,in,c)==want&&J::reduce(b,in,r)==want&&
  Q::verify(b,in,prior)==want&&e==prior&&c==prior&&r==before;
}
constexpr bool controls() noexcept {
 const auto in=input({3,0,4,5});Witness w{};
 if(C::evaluate(B,in,w)!=Status::candidate_only||!admitted(in.gamma))return false;
 auto bad=w;bad.joint.cell[0][3].r=-20LL;bad.joint.cell[3][0].r=-20LL;
 if(Q::rank_one(bad.joint)||Q::exact_joint(in.gamma,bad.joint)||Q::verify(B,in,bad)!=Status::reject_content)return false;
 const auto& m=bad.joint.cell;
 const I det=m[0][0].r*(m[2][2].r*m[3][3].r-m[2][3].r*m[3][2].r)
  -m[0][2].r*(m[2][0].r*m[3][3].r-m[2][3].r*m[3][0].r)
  +m[0][3].r*(m[2][0].r*m[3][2].r-m[2][2].r*m[3][0].r);
 if(det!=-14400LL)return false;
 Witness plus{},minus{};const auto p=input({0,0,1,1}),n=input({0,0,-1,1});
 if(C::evaluate(B,p,plus)!=Status::candidate_only||C::evaluate(B,n,minus)!=Status::candidate_only||
    !Q::rank_one(minus.joint)||plus.system!=minus.system||plus.environment!=minus.environment||
    Q::exact_joint(p.gamma,minus.joint)||Q::verify(B,p,minus)!=Status::reject_binding)return false;
 auto swapped=plus;swapped.joint=minus.joint;
 if(Q::verify(B,p,swapped)!=Status::reject_content)return false;
 for(U r=0ULL;r<4ULL;++r)for(U c=0ULL;c<4ULL;++c)for(U f=0ULL;f<2ULL;++f){
  bad=w;if(f)++bad.joint.cell[r][c].i;else ++bad.joint.cell[r][c].r;
  if(Q::exact_joint(in.gamma,bad.joint)||Q::verify(B,in,bad)!=Status::reject_content)return false;
 }
 constexpr I lo=-9223372036854775807LL-1LL,hi=9223372036854775807LL;
 constexpr I extremes[]={lo,hi,-2097153LL,2097153LL};
 for(I x:extremes){
  bad=w;bad.joint.cell[0][0].r=x;if(Q::rank_one(bad.joint))return false;
  bad=w;bad.joint.cell[3][3].i=x;if(Q::rank_one(bad.joint))return false;
 }
 constexpr I den[]={0LL,-1LL,2097153LL,hi};
 for(I d:den){bad=w;bad.joint.d=d;if(Q::rank_one(bad.joint))return false;}
 constexpr I inputs[]={lo,hi,-1025LL,1025LL};
 for(I x:inputs){
  if(!reject(B,input({x,0,1,1}),Status::reject_range)||!reject(B,input({0,x,1,1}),Status::reject_range)||
     !reject(B,input({0,0,x,1}),Status::reject_range)||!reject(B,input({0,0,1,x}),Status::reject_range))return false;
 }
 constexpr Overlap edges[]={{1024,0,0,1024},{-1024,0,0,1024},{0,1024,0,1024},{0,-1024,0,1024},
  {0,0,1024,1024},{0,0,-1024,1024},{3,4,12,13}};
 for(auto a:edges)if(!admitted(a))return false;
 Matrix<2ULL> dest{};dest.d=9LL;const auto prior=dest;
 bad=w;bad.outcome[0].conditional.cell[0][0].r=0LL;
 if(Q::conditional(B,in,bad,0ULL,dest)!=Q::Conditional::rejected||dest!=prior||
    Q::conditional(B,in,w,2ULL,dest)!=Q::Conditional::rejected||dest!=prior)return false;
 auto missing=in;missing.present=false;auto wrong=in;wrong.run=73ULL;
 auto missingB=B;missingB.present=false;auto zeroSource=in;zeroSource.source=0ULL;
 auto invalidWrong=input({0,0,0,0});invalidWrong.run=73ULL;
 return reject(B,missing,Status::short_missing)&&reject(B,wrong,Status::reject_binding)&&
  reject(missingB,in,Status::short_missing)&&reject(B,zeroSource,Status::short_missing)&&
  reject(missingB,invalidWrong,Status::short_missing)&&reject(B,invalidWrong,Status::reject_binding);
}
bool sweep() noexcept {
 U valid=0ULL,excluded=0ULL,zero=0ULL;
 for(I k=1LL;k<=32LL;++k)for(I g=-k;g<=k;++g)for(I h=-k;h<=k;++h){
  const I rem=k*k-g*g-h*h;I l=0LL;while(l*l<rem)++l;
  if(rem<0LL||l*l!=rem){
   if(C::admit({g,h,l,k})||!reject(B,input({g,h,l,k}),Status::reject_range))return false;
   ++excluded;continue;
  }
  if(!admitted({g,h,l,k}))return false;++valid;
  if(l){if(!admitted({g,h,-l,k}))return false;++valid;}else ++zero;
 }
 return valid==2712ULL&&excluded==46440ULL&&zero==216ULL;
}
bool custody() noexcept {
 History h{};for(U i=0ULL;i<44ULL;++i)h.item[i]={72ULL,i+1ULL,100ULL+i,i%11ULL,
  static_cast<Form>(i%4ULL),i!=20ULL,static_cast<I>(i%3ULL),-static_cast<I>(i%5ULL),(i==16ULL||i==27ULL)?8ULL:0ULL};
 const auto prior=h;U cases=0ULL;
 for(U d=0ULL;d<2ULL;++d)for(U s=0ULL;s<=45ULL;++s){
  const U steps=s==45ULL?~U{0}:s;
  History expanded{},back{},lazy{};
  if(C::reorder(B,h,steps,d!=0ULL,expanded)!=Status::candidate_only)return false;
  for(U j=0ULL;j<44ULL;++j)
   if(J::read_record(B,h,j,steps,d!=0ULL,lazy.item[j])!=Status::candidate_only||
      lazy.item[j]!=expanded.item[j])return false;
  if(C::restore(B,lazy,steps,d!=0ULL,back)!=Status::candidate_only||back!=prior||h!=prior||
     C::audit(B,prior,back)!=Status::short_missing)return false;
  ++cases;
 }
 Record dest=h.item[0];const auto original=dest;auto malformed=h;++malformed.item[43].sequence;
 if(J::read_record(B,h,44ULL,0ULL,false,dest)!=Status::reject_range||dest!=original||
    J::read_record(B,malformed,0ULL,0ULL,false,dest)!=Status::reject_binding||dest!=original)return false;
 auto erasure=h;erasure.item[16].discrepancy=erasure.item[27].discrepancy=0ULL;
 return cases==92ULL&&C::audit(B,h,erasure)==Status::reject_content&&
  C::audit(B,erasure,erasure)==Status::short_missing&&h==prior;
}
static_assert(controls());
}
int main(){return controls()&&sweep()&&custody()?0:1;}
