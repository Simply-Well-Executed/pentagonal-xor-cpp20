// SPDX-License-Identifier: 0BSD
#pragma once
#include "VERTEX_SENSITIVITY.hpp"
namespace VERTEX_SENSITIVITY_EXT {
using I=long long;using U=unsigned long long;
// Exact signed rational arithmetic; deliberately bounded, never silently rounded.
struct R { I n; U d; bool valid; };
constexpr U mag(I x) noexcept {return x<0?static_cast<U>(-(x+1))+1:static_cast<U>(x);}
constexpr R make(I n,U d=1) noexcept {
 if(!d||mag(n)>1000000000000ULL||d>1000000000000ULL)return {};
 U g=VERTEX_SENSITIVITY::gcd(mag(n),d);return {n/static_cast<I>(g),d/g,true};
}
constexpr bool bounded(R a) noexcept {return a.valid&&a.d&&a.d<=1000000&&mag(a.n)<=1000000;}
constexpr R add(R a,R b) noexcept {if(!bounded(a)||!bounded(b))return {};return make(a.n*static_cast<I>(b.d)+b.n*static_cast<I>(a.d),a.d*b.d);}
constexpr R neg(R a) noexcept {return bounded(a)?make(-a.n,a.d):R{};}
constexpr R sub(R a,R b) noexcept {return add(a,neg(b));}
constexpr R mul(R a,R b) noexcept {if(!bounded(a)||!bounded(b))return {};return make(a.n*b.n,a.d*b.d);}
struct XY { R x,y; };
struct XYZ { R x,y,z; };
constexpr XYZ lorenz(XYZ s,R sigma,R rho,R beta) noexcept {
 return {mul(sigma,sub(s.y,s.x)),sub(mul(s.x,sub(rho,s.z)),s.y),sub(mul(s.x,s.y),mul(beta,s.z))};
}
constexpr XY henon(XY s,R a,R b) noexcept {return {add(sub(make(1),mul(a,mul(s.x,s.x))),s.y),mul(b,s.x)};}
// U=x^4/4-x^2/2-delta*x. Drift = -U'. Supplied increment,
// not generated Brownian motion; caller owns dt and stochastic provenance.
constexpr R noise_drift(R x,R delta) noexcept {return add(sub(x,mul(x,mul(x,x))),delta);}
constexpr R noise_step(R x,R delta,R dt,R scaled_increment) noexcept {return add(add(x,mul(noise_drift(x,delta),dt)),scaled_increment);}
enum class Form { saddle_node,transcritical,pitchfork,hopf };
constexpr R form(Form f,R x,R mu) noexcept {
 auto xx=mul(x,x);
 switch(f){case Form::saddle_node:return sub(mu,xx);case Form::transcritical:return sub(mul(mu,x),xx);case Form::pitchfork:return sub(mul(mu,x),mul(xx,x));default:return {};}
}
constexpr XY hopf(XY s,R mu,R omega) noexcept {
 auto r2=add(mul(s.x,s.x),mul(s.y,s.y));auto g=sub(mu,r2);
 return {sub(mul(g,s.x),mul(omega,s.y)),add(mul(omega,s.x),mul(g,s.y))};
}
constexpr bool fixtures() noexcept {
 auto l=lorenz({make(1),make(2),make(3)},make(10),make(28),make(8,3));
 auto h=henon({make(1),make(0)},make(7,5),make(3,10));
 auto p=hopf({make(1),make(0)},make(1),make(1));
 return l.x.valid&&l.x.n==10&&l.y.n==23&&l.z.n==-6&&h.x.valid&&h.x.n==-2&&h.x.d==5&&h.y.n==3&&h.y.d==10&&noise_drift(make(1),make(0)).n==0&&form(Form::saddle_node,make(2),make(4)).n==0&&p.x.valid&&p.x.n==0&&p.y.n==1&&!add(make(1000001),make(1)).valid;
}
static_assert(fixtures());
// Derivatives/maps only: no calibrated atmosphere, stochastic generator,
// numerical flow integration, Lyapunov estimator or physical forecast skill.
}
