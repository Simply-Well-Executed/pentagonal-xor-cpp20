// SPDX-License-Identifier: 0BSD
#include "../shared/AERODYNE_CONVERGENCE_239.hpp"
namespace T=SWE::PHYSICS_LAB::AERODYNAMIX::THROWING;
namespace C=T::CONVERGENCE;
int main(){
 auto study=C::STUDY();if(!study.valid||!study.convergent)return 1;
 // Synthetic independent force balance: k=.02 per metre.
 constexpr C::OBSERVATION fit[]{{1,{10,0,0},{},{-2,0,-9.81},{},9.81},
 {2,{0,5,0},{},{0,-0.5,-9.81},{},9.81}};
 constexpr C::OBSERVATION test[]{{3,{3,4,0},{},{-0.3,-0.4,-9.81},{},9.81},
 {4,{12,0,0},{2,0,0},{1,0,-9.81},{3,0,0},9.81}};
 auto f=C::CALIBRATE(fit);auto h=C::HOLDOUT(fit,test);
 if(!f.valid||!h.valid||C::ABS(f.k-.02)>1e-12||h.rmse_squared>1e-22)return 2;
 if(C::HOLDOUT(fit,fit).valid)return 3;
 auto e=T::ENVIRONMENT{};e.density=0;
 auto r=C::FORCE_STEP({},e,{{3.78,0,0}},.005);
 if(!r.valid||C::ABS(r.acceleration.x-21)>1e-12)return 4;
 // Selected user scenario: 21 m/s^2, .35 s, 53 degrees, 2.1 m.
 // Direction constants approximate sin/cos; force fixed during release.
 constexpr C::FISSILE force{{3.78*0.6018150231520483,0,3.78*0.7986355100472928}};
 auto a=C::PROPAGATE({{0,0,2.1},{},0},T::ENVIRONMENT{},force,70,.005);
 auto b=C::PROPAGATE({{0,0,2.1},{},0},T::ENVIRONMENT{},force,140,.0025);
 auto c=C::PROPAGATE({{0,0,2.1},{},0},T::ENVIRONMENT{},force,280,.00125);
 if(!a.valid||!b.valid||!c.valid)return 5;
 if(!(T::NORM(T::ADD(b.end.velocity,T::SCALE(c.end.velocity,-1)))<
 T::NORM(T::ADD(a.end.velocity,T::SCALE(b.end.velocity,-1)))))return 6;
 auto i=C::INTERPOLATE({},{{16,0,0}},1);if(i.newtons.x!=15)return 7;
 return 0;
}
