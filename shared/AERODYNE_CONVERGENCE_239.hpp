// SPDX-License-Identifier: 0BSD
#pragma once
#include "AERODYNE_THROWING_239.hpp"
namespace SWE::PHYSICS_LAB::AERODYNAMIX::THROWING::CONVERGENCE {
constexpr double ABS(double x) noexcept{return x<0?-x:x;}
constexpr double DOT(VECTOR a,VECTOR b) noexcept{return a.x*b.x+a.y*b.y+a.z*b.z;}
// FISSILE is project terminology for a variable applied force in newtons,
// not nuclear fission. No infinite or nonfinite physical forces admitted.
struct FISSILE { VECTOR newtons{}; };
constexpr RESULT FORCE_STEP(STATE s,ENVIRONMENT e,FISSILE f,double dt) noexcept {
 if(!VALID(e)||!BOUNDED(f.newtons,200000))return {};
 return STEP(s,e,SCALE(f.newtons,1/e.mass),dt);
}
// Linear interpolation between independently supplied force endpoints.
// Fraction is an exact binary coordinate; evaluated force is binary64.
constexpr FISSILE INTERPOLATE(FISSILE a,FISSILE b,unsigned n) noexcept {
 auto f=PRECISION(n);
 if(!f.denominator||!BOUNDED(a.newtons,200000)||!BOUNDED(b.newtons,200000))return {};
 double t=double(f.numerator)/double(f.denominator);
 return {ADD(SCALE(a.newtons,1-t),SCALE(b.newtons,t))};
}
struct RUN {STATE end{};bool valid{};};
constexpr RUN PROPAGATE(STATE s,ENVIRONMENT e,FISSILE f,unsigned steps,double dt) noexcept {
 if(!steps||steps>200000||!(dt>0&&dt<=0.01))return {};
 for(unsigned i=0;i<steps;++i){auto r=FORCE_STEP(s,e,f,dt);if(!r.valid)return {};s=r.next;}
 return {s,true};
}
// Independent closed-form speed for 1D still-air quadratic drag,
// zero gravity and zero applied force: v(t)=v0/(1+k*v0*t).
constexpr double EXACT_SPEED(double v0,double k,double t) noexcept {
 return v0/(1+k*v0*t);
}
struct LEVEL {double dt{},speed{},error{};bool valid{};};
struct REPORT {LEVEL levels[5]{};bool valid{},convergent{};};
constexpr REPORT STUDY() noexcept {
 REPORT r{};
 ENVIRONMENT e{0,1,0.4,0.1,1,{}};
 constexpr double exact=10.0/1.2; // k=.02, v0=10, t=1
 for(unsigned i=0;i<5;++i){
  unsigned steps=100u<<i;double dt=1.0/steps;
  auto run=PROPAGATE({{}, {10,0,0},0},e,{},steps,dt);
  if(!run.valid)return r;
  r.levels[i]={dt,run.end.velocity.x,ABS(run.end.velocity.x-exact),true};
 }
 r.valid=true;r.convergent=true;
 for(unsigned i=1;i<5;++i){
  double a=r.levels[i-1].error,b=r.levels[i].error;
  if(!(b>0&&b<a&&a/b>1.8&&a/b<2.2))r.convergent=false;
 }
 return r;
}
// Calibration uses observed net acceleration minus known applied and gravity.
// source IDs must be disjoint across fit and holdout. Caller-provided provenance
// is not authentication or proof of physical measurement.
struct OBSERVATION {U64 id{};VECTOR velocity{},wind{},net{},applied{};double gravity{};};
constexpr bool VALID_OBS(OBSERVATION o) noexcept {
 return o.id&&BOUNDED(o.velocity,100)&&BOUNDED(o.wind,100)&&BOUNDED(o.net,10000)&&
 BOUNDED(o.applied,200)&&o.gravity>=0&&o.gravity<=30;
}
constexpr VECTOR BASIS(OBSERVATION o) noexcept{
 auto u=ADD(o.velocity,SCALE(o.wind,-1));return SCALE(u,-NORM(u));
}
constexpr VECTOR TARGET(OBSERVATION o) noexcept{return ADD(ADD(o.net,SCALE(o.applied,-1)),{0,0,o.gravity});}
struct FIT {double k{},rmse_squared{};bool valid{};};
template<unsigned N> constexpr FIT CALIBRATE(const OBSERVATION (&o)[N]) noexcept {
 if constexpr(N<2||N>100)return {};
 double xy=0,xx=0;
 for(unsigned i=0;i<N;++i){
  if(!VALID_OBS(o[i]))return {};
  for(unsigned j=0;j<i;++j)if(o[i].id==o[j].id)return {};
  auto b=BASIS(o[i]);xy+=DOT(b,TARGET(o[i]));xx+=DOT(b,b);
 }
 if(!(xx>1e-12))return {};
 double k=xy/xx;if(!(k>=0&&k<=250000))return {};
 double err=0;
 for(auto v:o){auto d=ADD(TARGET(v),SCALE(BASIS(v),-k));err+=DOT(d,d);}
 return {k,err/(3*N),true};
}
template<unsigned N,unsigned M> constexpr FIT HOLDOUT(const OBSERVATION (&fit)[N],const OBSERVATION (&test)[M]) noexcept {
 if constexpr(M<1||M>100)return {};
 auto f=CALIBRATE(fit);if(!f.valid)return {};
 double err=0;
 for(unsigned i=0;i<M;++i){
  if(!VALID_OBS(test[i]))return {};
  for(auto v:fit)if(v.id==test[i].id)return {};
  for(unsigned j=0;j<i;++j)if(test[j].id==test[i].id)return {};
  auto d=ADD(TARGET(test[i]),SCALE(BASIS(test[i]),-f.k));err+=DOT(d,d);
 }
 return {f.k,err/(3*M),true};
}
}
