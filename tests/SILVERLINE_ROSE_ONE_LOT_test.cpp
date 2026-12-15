// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_ROSE_ONE_LOT.hpp"
namespace R=GLONASS::SILVERLINE::ROSE;
namespace O=R::ONE_LOT;
namespace L=O::L;
int main(){
 R::TOPOLOGY<O::COUNT> t{};t.executive=900;
 O::BINDING b[O::COUNT]{};
 for(unsigned j=0;j<O::COUNT;++j){
  t.areas[j]={R::U(j)+100,900,1};
  // Deliberately reverse binding order; canonical partition identity stays fixed.
  const auto& p=L::roster[O::COUNT-1-j];
  b[j]={t.areas[j].id,p.pr,p.lot};
 }
 O::ROUTE route{};
 if(!O::resolve(t,b,451,0,route)||route.partition!=0||
 route.area!=135||route.executive!=900)return 1;
 if(!O::resolve(t,b,449,0,route)||route.partition!=35||route.area!=100)return 2;
 O::Q::GIT_ID heads[O::COUNT]{};
 heads[0].bytes[0]=1;
 L::REVIEW::WITNESS w{451,0,heads[0],{}};w.receipt.bytes[0]=2;
 O::REPORT report{};
 if(!O::reconcile(t,b,heads,&w,1,report)||report.evidence.matched!=1||
 report.evidence.missing!=35||report.verified!=0||
 report.open+report.partial+report.hold!=36)return 3;
 b[1]=b[0];
 if(O::reconcile(t,b,heads,&w,1,report)||report.evidence.matched!=1)return 4;
 if(O::resolve(t,b,451,0,route)||route.partition!=35)return 5;
 return O::RELEASE_HOLD?0:6;
}
