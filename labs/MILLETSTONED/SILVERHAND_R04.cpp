// SPDX-License-Identifier: 0BSD
#include "DERIVATIVE_INTERVAL_R04.hpp"
#include "Q62_ARITHMETIC_R04.hpp"
#include "ZED_SCOPE_R04.hpp"
#include "CORE_POLARITY.hpp"
using namespace milletstoned;
using namespace milletstoned::lot15;
constexpr bool exact_cases(){
 long long z=0;const long long one=static_cast<long long>(qscale);
 if(!qmul(one,one,z)||z!=one)return false;
 if(!qmul(1,one/2,z)||z!=1)return false; // halfway rounds to odd
 if(!qmul(3,one/2,z)||z!=1)return false;
 if(!qmul(-3,one/2,z)||z!=-1)return false;
 if(!qdiv(1,one*1LL,z)||z!=1)return false;
 if(!qdiv(one/2,one,z)||z!=one/2)return false;
 if(!qadd(one/2,one/2,z)||z!=one)return false;
 if(!qsub(one,one/2,z)||z!=one/2)return false;
 if(qmul(rational_max,rational_max,z)||z!=one/2)return false;
 if(qadd(rational_max,1,z)||z!=one/2)return false;
 if(qdiv(one,0,z)||z!=one/2)return false;
 ScopedFrame f{};
 if(!scoped_frame({0,0},{-3,-4},{-6,-5},PhysicsScope::of_system,f)||!qiii_frame(f.geometry))return false;
 if(!scoped_frame({0,0},{3,4},{6,5},PhysicsScope::of_system,f)||f.scope!=PhysicsScope::of_system||f.geometry.earth_sector!=Sector::I)return false;
 return coreao_polarity_witness();
}
static_assert(exact_cases());
int main(){
 if(!exact_cases())return 1;
 const double roots[]={0,0x1p-1074,1e-300,1e-100,1,2,4,1e100,1e300};
 for(double x:roots){Interval a{};if(!scaled_root(x,a)||a.lo>a.hi)return 2;
 if(x>0&&a.hi-a.lo>1e-12*a.hi)return 3;}
 DerivativeBounds d{};
 if(!derivative_bounds(5,3,0,d)||!contains(d.distance,2)||!contains(d.first,0)||!contains(d.second,7.5))return 4;
 if(derivative_bounds(5,5,0,d))return 5;
 for(int i=-30;i<=30;++i){if(!derivative_bounds(5,3,i/10.0,d))return 6;
 if(d.distance.lo>d.distance.hi||d.first.lo>d.first.hi||d.second.lo>d.second.hi)return 7;}
 return 0;
}
