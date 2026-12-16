// SPDX-License-Identifier: 0BSD
#include "../shared/BIOMEASUREMENTS_P.hpp"
namespace P=GLONASS::BIOMEASUREMENTS_P;
namespace R=P::R;
constexpr bool fixture(){
 P::PUBLISHING<4> a{{1,2,3},4,5,6};P::Q<4> residual{};
 if(R::make(false,100,1,a.expected)!=R::STATE::EXACT||
 R::make(false,100,1,a.observed)!=R::STATE::EXACT||
 P::reconcile(a,residual)!=P::STATUS::EXACT||!R::zero(residual.numerator))return false;
 if(R::make(false,101,1,a.observed)!=R::STATE::EXACT||
 P::reconcile(a,residual)!=P::STATUS::REVIEW||!residual.negative)return false;
 P::NARRATIVE<4> n{{1,2,3},4,5,6};
 if(R::make(false,329,10,n.nominal)!=R::STATE::EXACT||P::narrative(n)!=P::STATUS::EXACT)return false;
 if(R::make(false,33,1,n.nominal)!=R::STATE::EXACT||P::narrative(n)!=P::STATUS::REVIEW)return false;
 P::Q<4> loss{},score{},expected{};int cmp=0;
 if(P::precision(loss,score)!=P::STATUS::EXACT||R::make(false,100,1,expected)!=R::STATE::EXACT||
 !P::compare(score,expected,cmp)||cmp)return false;
 if(R::make(false,101,1,loss)!=R::STATE::EXACT||P::precision(loss,score)!=P::STATUS::REJECTED)return false;
 if(P::base(0)!=P::BASE::NATURAL||P::base(1)!=P::BASE::DECIMAL||P::base(2)!=P::BASE::NATURAL)return false;
 P::STATISTIC<4> s{{1,2,3},4,5,6,7,0,0,P::RELATION::EQUAL};
 if(R::make(false,1,20,s.p)!=R::STATE::EXACT||P::admit(s)!=P::STATUS::EXACT)return false;
 s.adjusted=true;if(P::admit(s)!=P::STATUS::HOLD)return false;
 s.family=8;s.method=9;if(P::admit(s)!=P::STATUS::EXACT)return false;
 if(R::make(false,11,10,s.p)!=R::STATE::EXACT||P::admit(s)!=P::STATUS::REJECTED)return false;
 return !P::FRAUD_VERDICT&&!P::DIAGNOSIS&&!P::LOG_CALIBRATED&&P::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
