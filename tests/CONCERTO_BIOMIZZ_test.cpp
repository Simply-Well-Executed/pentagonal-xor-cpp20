// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_BIOMIZZ.hpp"
namespace C=GLONASS::CONCERTO::ACCOUNTING;
namespace A=C::A;
namespace R=C::R;
using Q=C::B::Q<4>;
int main(){
 C::SCOPE scope{1,2,3,4};
 C::ROW<4> rows[4]={{1,10,1,20,{}},{1,11,2,21,{}},{1,12,2,22,{}},{2,13,1,23,{}}};
 const unsigned amounts[]={100,120,120,30};
 A::ROW manifest[4]{};
 for(unsigned i=0;i<4;++i){
  if(R::make(false,amounts[i],1,rows[i].amount)!=R::STATE::EXACT||
 C::project(scope,rows[i],manifest[i])!=C::STATUS::EXACT)return 1;
 }
 A::H::Digest seal{};if(!A::digest(manifest,4,seal))return 2;
 Q observed{};if(R::make(false,150,1,observed)!=R::STATE::EXACT)return 3;
 C::REPORT<4> report{};
 if(C::reconcile(scope,rows,4,nullptr,observed,report)!=C::STATUS::HOLD||report.ranking.rows)return 4;
 if(C::reconcile(scope,rows,4,&seal,observed,report)!=C::STATUS::EXACT||
 !report.financial_present||report.ranking.current!=2||report.ranking.superseded!=2||!C::B::equal(report.total,observed))return 5;
 if(R::make(false,151,1,observed)!=R::STATE::EXACT||
 C::reconcile(scope,rows,4,&seal,observed,report)!=C::STATUS::REVIEW||
 !report.pigma.negative||report.pigma.numerator.limb[0]!=1)return 6;
 if(R::make(false,121,1,rows[2].amount)!=R::STATE::EXACT||
 C::reconcile(scope,rows,4,&seal,observed,report)!=C::STATUS::REJECTED)return 7;
 if(C::project(scope,rows[2],manifest[2])!=C::STATUS::EXACT||
 !A::digest(manifest,4,seal)||C::reconcile(scope,rows,4,&seal,observed,report)!=C::STATUS::REVIEW||
 report.ranking.review!=3||report.financial_present)return 8;
 scope.currency=5;
 if(C::reconcile(scope,rows,4,&seal,observed,report)!=C::STATUS::REJECTED)return 9;
 return C::RELEASE_HOLD&&!C::FRAUD_VERDICT&&!C::DURABLE?0:10;
}
