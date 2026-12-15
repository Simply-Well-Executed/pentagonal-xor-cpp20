// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_ONE_LOT_REVIEW.hpp"
namespace L=GLONASS::SILVERLINE::ONE_LOT;
namespace R=L::REVIEW;
int main(){
 R::Q::GIT_ID heads[L::N+1]{};
 heads[0].bytes[0]=1;heads[1].bytes[0]=2;
 R::WITNESS w[2]{};w[0]={451,0,heads[0],{}};w[0].receipt.bytes[0]=3;
 w[1]={451,1,heads[0],w[0].receipt};
 R::REPORT r{};
 if(!R::review(heads,w,2,r)||r.planned!=36||r.matched!=1||
 r.contradicted!=1||r.missing!=34)return 1;
 w[1]=w[0];if(R::review(heads,w,2,r)||r.matched!=1)return 2;
 return R::RELEASE_HOLD?0:3;
}
