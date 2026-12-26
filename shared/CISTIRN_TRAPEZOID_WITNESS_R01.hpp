// SPDX-License-Identifier: 0BSD
#pragma once
// Exploratory display witness only. Not CLEO QL30, a physics solver, or a
// canonical coordinate transform. Retain the two original golden points.
namespace SWE::CISTIRN::TRAPEZOID_R01 {
using I=long long;
static_assert(sizeof(I)==8);
inline constexpr I SCALE=20, LIMIT=1000000;
struct POINT { I x{},y{}; }; // exact multiples of 1/20, Cartesian y upward
struct SHAPE { POINT upper_left{},upper_right{},base_left{},base_right{}; };
struct AREA { I numerator{},denominator{1}; };
constexpr bool bounded(POINT p) noexcept {
 return p.x>=1&&p.x<=LIMIT&&p.y>=-LIMIT&&p.y<=LIMIT;
}
constexpr bool same(POINT a,POINT b) noexcept {return a.x==b.x&&a.y==b.y;}
constexpr bool valid(const SHAPE& s) noexcept {
 const auto a=s.upper_left,b=s.upper_right,c=s.base_left,d=s.base_right;
 if(!bounded(a)||!bounded(b)||!bounded(c)||!bounded(d))return false;
 return a.y==b.y&&c.y==d.y&&a.y>0&&c.y<0&&
        c.x<a.x&&a.x<b.x&&b.x<d.x;
}
// For the bounded domain, widths <= 2*LIMIT and height <= 2*LIMIT;
// doubled area numerator <= 8*LIMIT^2, safely within signed 64-bit.
constexpr bool area(const SHAPE& s,AREA& out) noexcept {
 if(!valid(s))return false;
 const I w0=s.upper_right.x-s.upper_left.x;
 const I w1=s.base_right.x-s.base_left.x;
 const I height=s.upper_left.y-s.base_left.y;
 out={(w0+w1)*height,2*SCALE*SCALE};return true;
}
constexpr I cross(POINT a,POINT b) noexcept {return a.x*b.y-a.y*b.x;}
constexpr bool shoelace(const SHAPE& s,AREA& out) noexcept {
 if(!valid(s))return false;
 const POINT p[]={s.base_left,s.base_right,s.upper_right,s.upper_left};
 I twice=0;
 for(unsigned i=0;i<4;++i)twice+=cross(p[i],p[(i+1)%4]);
 out={twice,2*SCALE*SCALE};return true;
}
// f(x)=x/(1+x*x); verify by integer cross multiplication, not division.
constexpr bool on_curve(POINT p) noexcept {
 if(!bounded(p))return false;
 return p.y*(SCALE*SCALE+p.x*p.x)==SCALE*SCALE*p.x;
}
inline constexpr SHAPE GOLDEN{{10,8},{40,8},{5,-20},{45,-20}};
constexpr bool fixture() noexcept {
 AREA a{},b{};
 if(!on_curve(GOLDEN.upper_left)||!on_curve(GOLDEN.upper_right)||
    !area(GOLDEN,a)||!shoelace(GOLDEN,b)||
    a.numerator!=1960||a.denominator!=800||
    a.numerator!=b.numerator||a.denominator!=b.denominator)return false;
 auto bad=GOLDEN;bad.base_left.x=0;
 if(area(bad,a)||a.numerator!=1960||a.denominator!=800)return false;
 bad=GOLDEN;bad.base_right.y=-19;
 if(shoelace(bad,b)||b.numerator!=1960||b.denominator!=800)return false;
 bad=GOLDEN;bad.upper_right.x=bad.upper_left.x;
 if(area(bad,a)||a.numerator!=1960||a.denominator!=800)return false;
 return same(GOLDEN.upper_left,{10,8})&&same(GOLDEN.upper_right,{40,8});
}
static_assert(fixture());
inline constexpr bool NATIVE_QUALIFIED=false, RELEASE_HOLD=true;
}
