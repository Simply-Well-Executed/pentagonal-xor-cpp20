#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned {
// Dimensionless angle in radians, bounded to [-pi,pi]. Lengths in common units.
// Approximate double evaluation, not exact rational or a physical acceleration.
constexpr double pi_r02=3.1415926535897932384626433832795;
constexpr double abs_r02(double x){return x<0?-x:x;}
constexpr bool angle_valid(double t){return t>=-pi_r02&&t<=pi_r02;}
constexpr double sin_r02(double t){
 double term=t,sum=t;
 for(int k=1;k<=16;++k){term*=(-t*t)/((2*k)*(2*k+1));sum+=term;}
 return sum;
}
constexpr double cos_r02(double t){
 double term=1,sum=1;
 for(int k=1;k<=16;++k){term*=(-t*t)/((2*k-1)*(2*k));sum+=term;}
 return sum;
}
constexpr double sqrt_r02(double x){
 if(x==0)return 0;
 double y=x>1?x:1;
 for(int i=0;i<100;++i)y=(y+x/y)*0.5;
 return y;
}
constexpr bool lengths_valid(double a,double b){
 return a>=1e-6&&a<=1e9&&b>=1e-6&&b<=1e9;
}
struct CalculusWitness { double distance,first,second; };
constexpr bool calci_calculus(double a,double b,double t,CalculusWitness& out){
 if(!lengths_valid(a,b)||!angle_valid(t))return false;
 // Stable half-angle form of law of cosines.
 const double h=sin_r02(t*0.5),delta=a-b;
 const double c=sqrt_r02(delta*delta+4*a*b*h*h);
 // Reject near singular geometry, relative to scale; do not divide by zero.
 if(!(c>1e-8*(a+b)))return false;
 const double p=a*b*sin_r02(t)/c;
 const double q=(a*b*cos_r02(t)-p*p)/c;
 out={c,p,q};return true;
}
}
