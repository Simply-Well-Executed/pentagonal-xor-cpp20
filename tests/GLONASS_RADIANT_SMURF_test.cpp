// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_RADIANT_SMURF.hpp"
#include "../shared/GLONASS/GLONASS_UNICORN_SMURF.hpp"
namespace S=GLONASS::RADIANT::SMURF;
namespace SC=S::SC;
using U=S::U;
bool oracle() noexcept {
 for(unsigned a=0;a<8;++a)for(unsigned b=0;b<8;++b)for(unsigned c=0;c<8;++c)
 for(U t=0;t<=16;++t){
  SC::ARRAY_ABC<1> coeff{{static_cast<unsigned char>(a)},{static_cast<unsigned char>(b)},{static_cast<unsigned char>(c)}};
  U x[1]{},by[1]{},x2[1]{a*t*t+b*t+c},by2[1]{x2[0]};
  S::Report<1> r{};
  if(!SC::quadratic(coeff,t,x)||!S::differences(coeff,t,by)||
     !S::reconcile(coeff,{1,2,3,t},x,by,x2,by2,r)||r.value[0]!=x2[0])return false;
 }
 return true;
}
bool boundaries() noexcept {
 SC::ARRAY_ABC<256> coeff{};
 U x[256]{},by[256]{},x2[256]{},by2[256]{};
 for(unsigned i=0;i<256;++i){
  coeff.A[i]=static_cast<unsigned char>(i);
  coeff.B[i]=static_cast<unsigned char>(255-i);
  coeff.C[i]=255;
  x2[i]=U(i)*4096*4096+U(255-i)*4096+255;
  by2[i]=x2[i];
 }
 S::Report<256> r{};
 if(!SC::quadratic(coeff,4096,x)||!S::differences(coeff,4096,by)||
    !S::reconcile(coeff,{1,2,3,4096},x,by,x2,by2,r))return false;
 for(unsigned i=0;i<256;++i)if(r.value[i]!=x2[i])return false;
 const U saved=by[0];U sum=7;
 return !S::differences(coeff,4097,by)&&by[0]==saved&&
 !S::differences(coeff,~U{0},by)&&by[0]==saved&&
 !S::add(~U{0},1,sum)&&sum==7;
}
bool rejects() noexcept {
 SC::ARRAY_ABC<2> a{{2,1},{3,4},{1,2}};
 U x[2]{28,23},by[2]{28,23},x2[2]{28,23},by2[2]{28,23};
 S::Report<2> r{};
 if(!S::reconcile(a,{1,2,3,3},x,by,x2,by2,r))return false;
 if(S::reconcile(a,{1,2,3,3},x,x,x2,by2,r)||
    S::reconcile(a,{0,2,3,3},x,by,x2,by2,r))return false;
 // Single corruption, then matching corruption across all four buffers.
 ++by[1];
 if(S::reconcile(a,{1,2,3,3},x,by,x2,by2,r))return false;
 ++x[1];++x2[1];++by2[1];
 return !S::reconcile(a,{1,2,3,3},x,by,x2,by2,r)&&
 r.id.record==2&&r.value[0]==28&&r.value[1]==23;
}
int main(){
 if(!oracle())return 1;
 if(!boundaries())return 2;
 if(!rejects())return 3;
 if(!GLONASS::UNICORN::SMURF::regression())return 4;
 if(!SC::arithmetic_regression())return 5;
 return 0;
}
