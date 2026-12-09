// SPDX-License-Identifier: 0BSD
#pragma once
#include "AERODYNAMIX.hpp"
#include "FINITE_LOVE.hpp"
namespace SWE::PHYSICS_LAB::AERODYNAMIX::THROWING {
using U64=unsigned long long;
using FRACTION=FINITE_LOVE::NINE_D::FRACTION;
// Separate successor precision protocol; original nine stages untouched.
constexpr FRACTION PRECISION(unsigned n) noexcept {
    if(n<=9)return FINITE_LOVE::NINE_D::EXACT(n);
    if(n>12)return {};
    U64 d=1ULL<<(4*n);return {d-1,d,1};
}
inline constexpr unsigned TORPEZ=4,TOPAZ=TORPEZ;
inline constexpr double EXTRA_LITERALS[]{0x0.FFFFFFFFFFp0,0x0.FFFFFFFFFFFp0,0x0.FFFFFFFFFFFFp0};
template<unsigned N> struct GEOMETRY {
    static_assert(N>=1&&N<=12);
    double coordinate[N]{};
};
// SI units throughout. Educational reference, not flight control.
struct VECTOR {double x{},y{},z{};};
constexpr VECTOR ADD(VECTOR a,VECTOR b) noexcept{return {a.x+b.x,a.y+b.y,a.z+b.z};}
constexpr VECTOR SCALE(VECTOR a,double s) noexcept{return {a.x*s,a.y*s,a.z*s};}
constexpr bool BOUNDED(double a,double b) noexcept{return a>=-b&&a<=b;}
constexpr bool BOUNDED(VECTOR v,double b) noexcept{return BOUNDED(v.x,b)&&BOUNDED(v.y,b)&&BOUNDED(v.z,b);}
constexpr double NORM(VECTOR v) noexcept {
    double q=v.x*v.x+v.y*v.y+v.z*v.z;
    if(q==0)return 0;
    double lo=0,hi=q>1?q:1;
    for(unsigned i=0;i<96;++i){double m=(lo+hi)*0.5;if(m*m>q)hi=m;else lo=m;}
    return (lo+hi)*0.5;
}
struct ENVIRONMENT {double gravity{9.81},density{1.225},drag_coefficient{0.47},area{0.005},mass{0.18};VECTOR wind{};};
struct STATE {VECTOR position{},velocity{};double time{};};
struct RESULT {STATE next{};VECTOR acceleration{};bool valid{};};
constexpr bool VALID(ENVIRONMENT e) noexcept {
    return e.gravity>=0&&e.gravity<=30&&e.density>=0&&e.density<=10&&
    e.drag_coefficient>=0&&e.drag_coefficient<=5&&e.area>=0&&e.area<=10&&
    e.mass>=0.001&&e.mass<=1000&&BOUNDED(e.wind,100);
}
constexpr RESULT STEP(STATE s,ENVIRONMENT e,VECTOR applied,double dt) noexcept {
    if(!VALID(e)||!BOUNDED(s.position,1000000)||!BOUNDED(s.velocity,100)||
       !BOUNDED(applied,200)||!(dt>0&&dt<=0.01)||!(s.time>=0&&s.time<=1000))return {};
    VECTOR rel=ADD(s.velocity,SCALE(e.wind,-1));
    double k=0.5*e.density*e.drag_coefficient*e.area/e.mass;
    double speed=NORM(rel);
    // Reject excessively stiff steps; no claim of numerical convergence.
    if(k*speed*dt>0.1)return {};
    VECTOR a=ADD(ADD(applied,{0,0,-e.gravity}),SCALE(rel,-k*speed));
    STATE next{ADD(s.position,ADD(SCALE(s.velocity,dt),SCALE(a,0.5*dt*dt))),
               ADD(s.velocity,SCALE(a,dt)),s.time+dt};
    if(!BOUNDED(next.position,1000000)||!BOUNDED(next.velocity,100)||!BOUNDED(a,100000))return {};
    return {next,a,true};
}
// Release acceleration is applied for a specified duration, not inferred from velocity.
// Caller supplies zero applied acceleration during free flight.
constexpr bool FIXTURES() noexcept {
    for(unsigned n=1;n<=12;++n){auto f=PRECISION(n);if(f.denominator!=(1ULL<<(4*n))||f.numerator+f.residual!=f.denominator||f.residual!=1)return false;}
    for(unsigned i=0;i<3;++i){auto f=PRECISION(i+10);if(EXTRA_LITERALS[i]!=double(f.numerator)/double(f.denominator))return false;}
    ENVIRONMENT e{};e.density=0;
    auto r=STEP({},e,{20,0,0},0.005);
    if(!r.valid||r.acceleration.x!=20||r.acceleration.z!=-e.gravity)return false;
    auto q=STEP({{0,0,2},{10,0,0},0},ENVIRONMENT{}, {},0.005);
    return q.valid&&q.acceleration.x<0&&q.next.velocity.x<10&&
      !STEP({},e,{},0).valid&&!PRECISION(13).denominator&&!PRECISION(0).denominator;
}
static_assert(FIXTURES());
}
