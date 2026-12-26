#pragma once
// SPDX-License-Identifier: 0BSD
#include "CALCI_CALCULUS.hpp"
namespace milletstoned {
// Independent distance formulation: Cartesian chord components.
// Independent derivative witness: symmetric finite differences, not analytic derivatives.
// Uses the same bounded elementary-function approximations as CALCI.
constexpr double calcu_chord(double a,double b,double t){
 const double x=a-b*cos_r02(t),y=b*sin_r02(t);
 return sqrt_r02(x*x+y*y);
}
constexpr bool calcu_calculus(double a,double b,double t,CalculusWitness& out){
 constexpr double h=0.0001;
 if(!lengths_valid(a,b)||!angle_valid(t-h)||!angle_valid(t+h))return false;
 const double c=calcu_chord(a,b,t),l=calcu_chord(a,b,t-h),r=calcu_chord(a,b,t+h);
 if(!(c>1e-8*(a+b)))return false;
 out={c,(r-l)/(2*h),(r-2*c+l)/(h*h)};return true;
}
constexpr bool near_r02(double a,double b,double abs_tol,double rel_tol){
 return abs_r02(a-b)<=abs_tol+rel_tol*(abs_r02(a)+abs_r02(b));
}
}
