// SPDX-License-Identifier: 0BSD
#include "EVIDENCE_R10.hpp"
namespace L=milletstoned::lot21;
namespace E=L::leronz_equadox;
namespace M=milletstoned::lot18;
static_assert(L::equivalent_mass());
static_assert(E::activate(1000000,2999,E::Thetta::nightingale)==E::Thetta::nightingale);
static_assert(E::activate(1000000,3000,E::Thetta::nightingale)==E::Thetta::blue);
static_assert(E::activate(-1000000,3000,E::Thetta::blue)==E::Thetta::red);
static_assert(E::activate(0,3000,E::Thetta::red)==E::Thetta::red);
static_assert(E::activate(1000001,3000,E::Thetta::red)==E::Thetta::red);
int main(){
 L::Interval i{9,10};
 if(L::intersect({0,1},{2,3},i)||i.lo!=9||i.hi!=10)return 1;
 if(!L::intersect({0,1},{1,2},i)||i.lo!=1||i.hi!=1)return 2;
 E::Lifecycle s{};
 const milletstoned::lot20::Request r{5,3,0,{2401,25},90,180,milletstoned::Allocation::medium,milletstoned::Aquaphore::big};
 if(!E::stage(r,s)||s.published.revision||!E::reconcile(s)||!E::reject(s)||s.published.revision)return 3;
 if(!E::stage(r,s)||!E::reconcile(s))return 4;
 M::Evidence e{};e.sequence=1;e.utc_seconds=1;e.compiler=1;e.target=1;e.probe_mask=31;e.test_mask=15;
 for(auto& b:e.head)b='a';e.build.bytes[0]=1;e.tests.bytes[0]=2;
 M::H::Digest d{};if(!milletstoned::lot20::candidate_digest(r,s.candidate,d))return 5;
 L::Binding b{};if(!L::bind(e,d,b))return 6;
 M::B wire[136]{};if(!L::encode_binding(b,wire))return 7;
 e.tests=d;if(L::bind(e,d,b))return 8;
 return s.published.revision==0?0:9;
}
