// SPDX-License-Identifier: 0BSD
#include "ZED_R02.hpp"
#include "CALCU_CALCULUS.hpp"
#include "EXACT_RATIONAL_R02.hpp"
#include "CORE_POLARITY.hpp"
using namespace milletstoned;
constexpr bool exact_witnesses(){
 DirectedFrame f{};Fraction r{7,1};
 if(!zed_frame({10,10},{7,6},{4,5},f)||!qiii_frame(f)||f.twice_area!=-9)return false;
 if(sector({0,0})!=Sector::origin||sector({0,-1})!=Sector::negative_y||
 sector({-1,0})!=Sector::negative_x||sector({1,0})!=Sector::positive_x||
 sector({0,1})!=Sector::positive_y||sector({1,1})!=Sector::I||
 sector({-1,1})!=Sector::II||sector({1,-1})!=Sector::IV)return false;
 if(!divide_r02({49,5},{5,49},r)||r.n!=2401||r.d!=25)return false;
 if(!normalize_r02({-6,-8},r)||r.n!=3||r.d!=4)return false;
 if(!multiply_r02({rational_max,2},{2,rational_max},r)||r.n!=1||r.d!=1)return false;
 if(multiply_r02({rational_max,1},{2,1},r)||r.n!=1||r.d!=1)return false;
 if(divide_r02({1,1},{0,1},r)||r.n!=1||r.d!=1)return false;
 return coreao_polarity_witness();
}
static_assert(exact_witnesses());
int main(){
 if(!exact_witnesses())return 1;
 const double angles[]={-2.5,-1.0,0.0,0.7,1.5707963267948966,2.5};
 for(double t:angles){
 CalculusWitness a{},b{};
 if(!calci_calculus(5,3,t,a)||!calcu_calculus(5,3,t,b))return 2;
 if(!near_r02(a.distance,b.distance,1e-10,1e-10)||
 !near_r02(a.first,b.first,1e-6,1e-6)||
 !near_r02(a.second,b.second,1e-5,1e-6))return 3;
 }
 CalculusWitness c{};
 if(calci_calculus(5,5,0,c)||calci_calculus(-1,3,0,c))return 4;
 if(!calci_calculus(5,3,0,c)||!near_r02(c.distance,2,1e-12,0)||
 !near_r02(c.first,0,1e-12,0)||!near_r02(c.second,7.5,1e-12,0))return 5;
 return 0;
}
