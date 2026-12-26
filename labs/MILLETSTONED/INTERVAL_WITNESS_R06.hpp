#pragma once
// SPDX-License-Identifier: 0BSD
#include "DERIVATIVE_R05.hpp"
namespace milletstoned::lot17 {
using lot14::Interval;
using lot14::contains;
// Independent dyadic exact references (integer numerators, denominator 16).
// This verifies selected primitive operations without the polynomial algorithm.
constexpr bool dyadic_witnesses(){
 for(int a=-16;a<=16;++a)for(int b=-16;b<=16;++b){
 const double x=a/16.0,y=b/16.0;
 if(!contains(lot14::add({x,x},{y,y}),(a+b)/16.0))return false;
 if(!contains(lot14::mul({x,x},{y,y}),a*b/256.0))return false;
 const Interval s=lot16::square({x<y?x:y,x<y?y:x});
 for(int k=(a<b?a:b);k<=(a<b?b:a);++k)
 if(!contains(s,k*k/256.0))return false;
 }
 return true;
}
// Exact powers of two supply independent square-root witnesses.
inline bool root_witnesses(){
 double root=1;
 for(int i=0;i<500;++i)root*=0.5;
 for(int i=-500;i<=498;++i){
 Interval q{};if(!lot15::scaled_root(root*root,q)||!contains(q,root))return false;
 root*=2;
 }
 return true;
}
// At theta zero and unequal positive lengths, c=|a-b|, c'=0,
// c''=ab/|a-b|. Use integer cross-multiplication via dyadic cases.
constexpr bool derivative_witness(){
 lot16::Bounds b{};
 return lot16::derivative_r05(5,3,0,b)&&contains(b.distance,2)&&
 contains(b.first,0)&&contains(b.second,7.5);
}
}
