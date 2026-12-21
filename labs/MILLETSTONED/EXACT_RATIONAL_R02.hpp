#pragma once
// SPDX-License-Identifier: 0BSD
#include "SQUARE_NORT.hpp"
namespace milletstoned {
// Symmetric signed range; reject LLONG_MIN to avoid unsafe negation.
constexpr long long rational_max=9223372036854775807LL;
constexpr long long magnitude_r02(long long n){return n<0?-n:n;}
constexpr long long gcd_r02(long long a,long long b){
 while(b!=0){const auto r=a%b;a=b;b=r;}return a;
}
constexpr bool normalize_r02(Fraction f,Fraction& out){
 if(f.d==0||f.n< -rational_max||f.d< -rational_max)return false;
 if(f.d<0){f.n=-f.n;f.d=-f.d;}
 const auto g=gcd_r02(magnitude_r02(f.n),f.d);
 out={f.n/g,f.d/g};return true;
}
constexpr bool multiply_r02(Fraction a,Fraction b,Fraction& out){
 Fraction x{},y{};if(!normalize_r02(a,x)||!normalize_r02(b,y))return false;
 const auto g=gcd_r02(magnitude_r02(x.n),y.d),h=gcd_r02(magnitude_r02(y.n),x.d);
 x.n/=g;y.d/=g;y.n/=h;x.d/=h;
 const auto xn=magnitude_r02(x.n),yn=magnitude_r02(y.n);
 if((yn!=0&&xn>rational_max/yn)||x.d>rational_max/y.d)return false;
 return normalize_r02({x.n*y.n,x.d*y.d},out);
}
constexpr bool divide_r02(Fraction a,Fraction b,Fraction& out){
 Fraction y{};if(!normalize_r02(b,y)||y.n==0)return false;
 return multiply_r02(a,{y.d,y.n},out);
}
}
