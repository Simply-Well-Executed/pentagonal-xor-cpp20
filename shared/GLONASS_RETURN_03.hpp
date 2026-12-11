// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::RETURN_03 {
using I=long long;
// Shared positive denominator preserves both signed coordinates.
// Bounded rational representation; fail closed before overflow.
constexpr I LIMIT=1000000000LL;
struct POINT { I x,y,d; bool valid; };
struct COEFFICIENT { I a,b,d; }; // a/d and b/d
constexpr bool bounded(I x) noexcept {return x>=-LIMIT&&x<=LIMIT;}
constexpr I abs_i(I x) noexcept {return x<0?-x:x;}
constexpr I gcd(I a,I b) noexcept {
 while(b){I r=a%b;a=b;b=r;}return a;
}
constexpr POINT canonical(I x,I y,I d) noexcept {
 if(d<=0||d>2000000000000000000LL||
 x<-2000000000000000000LL||x>2000000000000000000LL||
 y<-2000000000000000000LL||y>2000000000000000000LL)return {};
 I g=gcd(gcd(abs_i(x),abs_i(y)),d);
 x/=g;y/=g;d/=g;
 if(!bounded(x)||!bounded(y)||d>LIMIT)return {};
 return {x,y,d,true};
}
constexpr bool admissible(POINT p) noexcept {
 return p.valid&&bounded(p.x)&&bounded(p.y)&&p.d>0&&p.d<=LIMIT;
}
constexpr bool admissible(COEFFICIENT c) noexcept {
 return c.d>0&&c.d<=1000&&c.a>0&&c.a<=c.d&&
 c.b>=-1000&&c.b<=1000;
}
// Forward: a/d * (x - b/d*y, y + b/d*x).
// Products below 2e15 for admissible operands.
constexpr POINT STEP(POINT p,COEFFICIENT c) noexcept {
 if(!admissible(p)||!admissible(c))return {};
 return canonical(c.a*(c.d*p.x-c.b*p.y),
 c.a*(c.b*p.x+c.d*p.y),p.d*c.d*c.d);
}
// Reverse uses d^2/[a*(d^2+b^2)] times the adjugate matrix.
// Admissible products are bounded by 2e18, within signed long long.
constexpr POINT REVERSE(POINT p,COEFFICIENT c) noexcept {
 if(!admissible(p)||!admissible(c))return {};
 return canonical(c.d*c.d*(c.d*p.x+c.b*p.y),
 c.d*c.d*(c.d*p.y-c.b*p.x),p.d*c.a*(c.d*c.d+c.b*c.b));
}
constexpr bool same(POINT p,POINT q) noexcept {
 return admissible(p)&&admissible(q)&&p.x*q.d==q.x*p.d&&p.y*q.d==q.y*p.d;
}
enum class RADIAL { INVALID, CONTRACT, CONSTANT, EXPAND };
constexpr RADIAL REGIME(COEFFICIENT c) noexcept {
 if(!admissible(c))return RADIAL::INVALID;
 I lhs=c.a*c.a*(c.d*c.d+c.b*c.b);
 I rhs=c.d*c.d*c.d*c.d;
 return lhs<rhs?RADIAL::CONTRACT:lhs==rhs?RADIAL::CONSTANT:RADIAL::EXPAND;
}
// Implicit line L*x+M*y+K=0; retains vertical segments.
// Use homogeneous cross product of endpoints. Bounds on line products:
// each term <=1e18, difference <=2e18.
struct SEGMENT { POINT from,to; I L,M,K; bool valid; };
constexpr SEGMENT LINE(POINT p,POINT q) noexcept {
 if(!admissible(p)||!admissible(q)||same(p,q))return {};
 return {p,q,p.y*q.d-p.d*q.y,p.d*q.x-p.x*q.d,
 p.x*q.y-p.y*q.x,true};
}
constexpr bool fixtures() noexcept {
 constexpr POINT p{1,0,1,true};
 constexpr COEFFICIENT c{92,23,100};
 auto q=STEP(p,c);
 if(!same(q,{2300,529,2500,true})||!same(REVERSE(q,c),p))return false;
 if(!same(STEP(q,c),{5010159,2433400,6250000,true}))return false;
 constexpr POINT signed_seed{-3,7,11,true};
 auto signed_next=STEP(signed_seed,c);
 if(!same(signed_next,{-10603,14513,27500,true})||
 !same(REVERSE(signed_next,c),signed_seed))return false;
 constexpr COEFFICIENT right{97,-23,100};
 if(!same(STEP(p,right),{9700,-2231,10000,true})||
 !same(REVERSE(STEP(p,right),right),p))return false;
 if(!same(STEP(REVERSE(p,c),c),p))return false;
 if(!same(STEP({LIMIT,0,1,true},{97,50,100}),{970000000,485000000,1,true}))return false;
 if(REGIME(c)!=RADIAL::CONTRACT||REGIME({97,23,100})!=RADIAL::CONTRACT||
 REGIME({97,50,100})!=RADIAL::EXPAND||REGIME({100,0,100})!=RADIAL::CONSTANT)return false;
 auto v=LINE({1,0,1,true},{1,1,1,true});
 if(!v.valid||v.M!=0||v.L!=-1||v.K!=1)return false;
 auto s=LINE(p,q);
 if(!s.valid||s.L!=-529||s.M!=-200||s.K!=529)return false;
 return !LINE(p,p).valid&&!STEP(p,{0,23,100}).valid&&
 !STEP({LIMIT,1,1,true},{97,50,100}).valid&&
 !STEP({0,0,0,true},c).valid;
}
static_assert(fixtures());
}
// Bounded exact arithmetic; invalid result is capacity/domain failure,
// not a rounded coordinate. No trigonometric or rendering dependency.
