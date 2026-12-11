// SPDX-License-Identifier: 0BSD
#include "../shared/YINYANG.hpp"
namespace {
namespace Y=GLONASS::YINYANG;namespace T=GLONASS::TIMECULTURA;
using Q=Y::Q<4>;
constexpr Q q(Y::U n,Y::U d=1)noexcept{Q x{};Y::R::make(false,n,d,x);return x;}
constexpr bool eq(const Q&a,const Q&b)noexcept{int c=0;return Y::T::compare(a,b,c)&&c==0;}
constexpr bool allocations()noexcept{
 T::ALLOCATION<4>a{};a.subject=1;a.source=2;a.protocol=3;a.revision=4;
 a.hours[0]=q(8);a.hours[1]=q(8);a.hours[2]=q(4);a.hours[3]=q(2);
 if(T::residual(a)!=T::STATUS::EXACT||!eq(a.hours[4],q(2))||T::validate(a)!=T::STATUS::EXACT)return false;
 Q days[5]{},f{};
 if(T::day_equivalents(a,{T::L::CLOCK::CIESTA,1,3},days)!=T::STATUS::EXACT||
 !eq(days[0],q(128))||!eq(days[2],q(64)))return false;
 if(T::sleep_reference(5,f)!=T::STATUS::EXACT||!eq(f,q(5,24))||
 T::sleep_reference(6,f)!=T::STATUS::EXACT||!eq(f,q(1,4))||
 T::sleep_reference(8,f)!=T::STATUS::EXACT||!eq(f,q(1,3)))return false;
 a.hours[4]=q(3);if(T::validate(a)!=T::STATUS::REJECTED)return false;
 a.hours[1]=q(20);return T::residual(a)==T::STATUS::REJECTED;
}
struct VERIFY {
 constexpr bool verify(const Y::PROFILE<4>&p)const noexcept{return p.authorization==p.revision+100&&p.phase==p.source;}
};
bool traffic()noexcept{
 Y::T::SCOPE scope{1,2,3,4};Y::PROFILE<4>p[2]{};
 for(unsigned i=0;i<2;++i){p[i].scope=scope;p[i].subject=i+1;p[i].revision=1;p[i].authorization=101;
 p[i].source=1;p[i].phase=1;p[i].arrivals[0]=q(100);}
 Y::DEMAND<4>d{};Y::CAPACITY<4>c{};Y::REPORT<4>r{};
 Y::H::FORECAST<4>f[Y::SLOTS]{};
 for(unsigned i=0;i<Y::SLOTS;++i){f[i].scope=scope;f[i].target=Y::U(i)*300;f[i].as_of=0;f[i].samples=3;
 f[i].capacity={q(90),q(100),q(110)};}
 if(Y::capacity(f,Y::SLOTS,scope,0,9,c)!=Y::STATUS::EXACT)return false;
 if(Y::aggregate(p,2,scope,0,VERIFY{},d)!=Y::STATUS::EXACT||!eq(d.total,q(200))||!eq(d.peak,q(200)))return false;
 if(Y::project(d,c,q(0),r)!=Y::STATUS::EXACT||!eq(r.mean_departures,q(200))||!eq(r.peak_queue,q(110))||
 r.certain_overload!=1||r.possible_overload!=1||!eq(r.mean_ending,q(0)))return false;
 // New explicitly authorized profile; aggregator never changes a phase.
 p[1].phase=2;p[1].source=2;
 if(Y::aggregate(p,2,scope,0,VERIFY{},d)!=Y::STATUS::EXACT||!eq(d.total,q(200))||!eq(d.peak,q(100)))return false;
 if(Y::project(d,c,q(0),r)!=Y::STATUS::EXACT||!eq(r.mean_departures,q(200))||
 !eq(r.peak_queue,q(20))||r.certain_overload||r.possible_overload!=2)return false;
 p[1].authorization=0;if(Y::aggregate(p,2,scope,0,VERIFY{},d)!=Y::STATUS::HOLD)return false;
 p[1].authorization=101;p[1].subject=1;
 if(Y::aggregate(p,2,scope,0,VERIFY{},d)!=Y::STATUS::REJECTED)return false;
 c.source[0]=0;if(Y::project(d,c,q(0),r)!=Y::STATUS::HOLD)return false;
 return Y::capacity(f,Y::SLOTS-1,scope,0,9,c)==Y::STATUS::HOLD;
}
static_assert(allocations());
static_assert(Y::RELEASE_HOLD&&T::RELEASE_HOLD);
}
int main(){return allocations()&&traffic()?0:1;}
