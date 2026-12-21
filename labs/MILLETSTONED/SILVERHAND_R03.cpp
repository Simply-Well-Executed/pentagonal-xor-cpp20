// SPDX-License-Identifier: 0BSD
#include "ELEMENTARY_INTERVAL.hpp"
#include "Q62_R03.hpp"
#include "CALCI_CALCULUS.hpp"
#include "ZED_R02.hpp"
#include "CORE_POLARITY.hpp"
#include "../../shared/toolong_q62_core.hpp"
using namespace milletstoned;
using namespace milletstoned::lot14;
constexpr bool q62_fixtures(){
 long long v=123;Fraction f{};
 if(!q62_encode({1,2},v)||v!=static_cast<long long>(scale/2))return false;
 if(!q62_encode({-1,2},v)||v!=-static_cast<long long>(scale/2))return false;
 if(!q62_encode({1,3},v)||v!=1537228672809129301LL)return false;
 if(!q62_decode(v,f)||f.n!=v||f.d!=static_cast<long long>(scale))return false;
 // Exact halfway values are impossible for reduced 64-bit denominator
 // at Q62 except denominator 2^63, outside the supported input domain.
 if(!q62_encode({rational_max,static_cast<long long>(scale)},v)||v!=rational_max)return false;
 if(q62_encode({2,1},v)||v!=rational_max)return false;
 if(q62_encode({1,0},v)||v!=rational_max)return false;
 return swe::toolong_q62::sigma_sigma_sigma()&&coreao_polarity_witness();
}
static_assert(q62_fixtures());
int main(){
 if(!q62_fixtures())return 1;
 for(int i=-314;i<=314;++i){
 const double t=i/100.0;
 Interval s{},c{};
 if(!trig_enclosure(t,true,s)||!trig_enclosure(t,false,c))return 2;
 // Compare CALCI against independently enclosed truth plus an explicit
 // candidate evaluation tolerance; this is a test, not a proof of CALCI.
 const double a=sin_r02(t),b=cos_r02(t);
 if(a<s.lo-1e-13||a>s.hi+1e-13||b<c.lo-1e-13||b>c.hi+1e-13)return 3;
 if(!contains(add(mul(s,s),mul(c,c)),1.0))return 4;
 }
 const double roots[]={0,1e-300,1e-12,0.25,1,2,9,4e18};
 for(double x:roots){
 Interval q{};if(!sqrt_enclosure(x,q))return 5;
 const auto lo=mul({q.lo,q.lo},{q.lo,q.lo});
 const auto hi=mul({q.hi,q.hi},{q.hi,q.hi});
 if(lo.lo>x||hi.hi<x)return 6;
 }
 DirectedFrame f{};
 if(!zed_frame({0,0},{-3,-4},{-6,-5},f)||!qiii_frame(f)||f.twice_area!=-9)return 7;
 if(!zed_frame({0,0},{-6,-5},{-3,-4},f)||f.twice_area!=9)return 8;
 if(!zed_frame({0,0},{-3,-4},{-6,-8},f)||f.twice_area!=0)return 9;
 return 0;
}
