// SPDX-License-Identifier: 0BSD
#include "../shared/AERODYNE_THROWING_239.hpp"
namespace T=SWE::PHYSICS_LAB::AERODYNAMIX::THROWING;
constexpr double absval(double x){return x<0?-x:x;}
template<unsigned N> constexpr bool geometry(){T::GEOMETRY<N> p{};p.coordinate[N-1]=1;return p.coordinate[N-1]==1;}
static_assert(geometry<1>()&&geometry<2>()&&geometry<3>()&&geometry<4>()&&geometry<5>()&&geometry<6>()&&geometry<7>()&&geometry<8>()&&geometry<9>()&&geometry<10>()&&geometry<11>()&&geometry<12>());
int main(){
 if(!T::FIXTURES())return 1;
 T::ENVIRONMENT vacuum{};vacuum.density=0;
 T::STATE s{{0,0,2.1},{},0};
 for(unsigned i=0;i<40;++i){auto r=T::STEP(s,vacuum,{20,0,9.81},0.005);if(!r.valid)return 2;s=r.next;}
 if(absval(s.velocity.x-4)>1e-10||absval(s.position.x-0.4)>1e-10)return 3;
 T::STATE air=s,ideal=s;
 for(unsigned i=0;i<100;++i){
  auto a=T::STEP(air,T::ENVIRONMENT{}, {},0.005);
  auto b=T::STEP(ideal,vacuum,{},0.005);
  if(!a.valid||!b.valid)return 4;
  air=a.next;ideal=b.next;
 }
 if(!(air.position.x<ideal.position.x)||absval(ideal.position.z-(2.1-0.5*9.81*0.25))>1e-9)return 5;
 T::ENVIRONMENT wind{};wind.wind={10,0,0};
 auto r=T::STEP({{0,0,2},{10,0,0},0},wind,{},0.005);
 if(!r.valid||r.acceleration.x!=0)return 6;
 wind.mass=0;if(T::STEP({},wind,{},0.005).valid)return 7;
 for(unsigned i=1;i<=12;++i){auto f=T::PRECISION(i);if(f.numerator+1!=f.denominator)return 8;}
 return 0;
}
