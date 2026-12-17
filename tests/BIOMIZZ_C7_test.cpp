// SPDX-License-Identifier: 0BSD
#include "../shared/biomizz.hpp"
#include "../shared/biomizz_c7.h"
#include "../shared/CONCERTO_DOGMA.hpp"
namespace B=GLONASS::BIOMIZZ;
namespace D=GLONASS::CONCERTO::DOGMA;
int main(){
 static_assert(sizeof(biomizz_u)==8);
 biomizz_u x[]={1,2,3},s=0;biomizz_q q{};biomizz_residual r{};
 B::Q<4> a[3]{},v{};for(unsigned i=0;i<3;++i)
 if(B::R::make(false,x[i],1,a[i])!=B::R::STATE::EXACT)return 1;
 if(biomizz_sigma(x,3,&s)!=BIOMIZZ_EXACT||s!=6||B::sigma(a,3,v)!=B::STATUS::EXACT||v.numerator.limb[0]!=s)return 2;
 if(biomizz_pi(x,3,&s)!=BIOMIZZ_EXACT||s!=6||B::pi(a,3,v)!=B::STATUS::EXACT||v.numerator.limb[0]!=s)return 3;
 B::MOMENTS<4> m{};if(biomizz_mean(x,3,&q)!=BIOMIZZ_EXACT||q.n!=2||q.d!=1||
 B::moments(a,3,m)!=B::STATUS::EXACT||!B::equal(m.mean,a[1]))return 4;
 if(biomizz_experience(1,2,&q)!=BIOMIZZ_EXACT||q.n!=1||q.d!=2||
 B::experience(a[0],a[1],v)!=B::STATUS::EXACT||v.numerator.limb[0]!=q.n||v.denominator.limb[0]!=q.d)return 5;
 if(biomizz_pigma(1,2,&r)!=BIOMIZZ_REVIEW||!r.negative||r.magnitude!=1)return 6;
 if(biomizz_precision(50,&s)!=BIOMIZZ_EXACT||s!=50||biomizz_p_admit({1,20})!=BIOMIZZ_EXACT||
 biomizz_p_admit({2,1})!=BIOMIZZ_REJECTED)return 7;
 biomizz_u bad[]={~biomizz_u(0),2};if(biomizz_sigma(bad,2,&s)!=BIOMIZZ_HOLD||s!=50||
 biomizz_pi(bad,2,&s)!=BIOMIZZ_HOLD||s!=50)return 8;
 D::ACCOUNT d{};if(!D::account(3,928,100,d)||d.archive_bytes!=2236||!D::verify(d))return 9;
 ++d.archive_bytes;if(D::verify(d)||D::account(1,1,~D::U(0),d))return 10;
 return D::RELEASE_HOLD&&B::RELEASE_HOLD&&BIOMIZZ_C7_RELEASE_HOLD?0:11;
}
