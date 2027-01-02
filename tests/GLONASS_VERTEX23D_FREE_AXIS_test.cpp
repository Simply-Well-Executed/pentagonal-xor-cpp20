// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_FREE_AXIS.hpp"
namespace Y=GLONASS::VERTEX23D::YAGI;
namespace T=Y::TOURING;
constexpr bool CANCEL() noexcept {
 for(Y::I p=-4;p<=4;++p)for(Y::I q=1;q<=4;++q)for(unsigned k=0;k<4;++k){
  auto a=T::SINOSOIDAL({p,q,k});auto b=T::COUNTERSINOIDAL(a);
  if(!a.valid||!b.valid)return false;
  for(unsigned plane=0;plane<3;++plane){
   auto v=T::ROTATE(T::ROTATE({2,-3,5},a,plane),b,plane);
   if(v.x!=2*a.d*a.d||v.y!=-3*a.d*a.d||v.z!=5*a.d*a.d)return false;
  }
 }
 return true;
}
static_assert(CANCEL());
int main(){
 if(!CANCEL())return 1;
 T::CAMERA4 c{};c.frame.yaw={1,2,0};
 auto b=T::BUILD(c.frame);if(!T::RECONCILE(b))return 2;
 auto p=T::PROJECT(c,b.forward);
 if(p.awaits_projection||p.x.numerator||p.y.numerator)return 3;
 c.camera.projection=Y::PROJECTION::ORTHOGRAPHIC;
 p=T::PROJECT(c,b.forward);if(p.awaits_projection||p.x.numerator||p.y.numerator)return 4;
 c.frame={{1,2,0},{1,3,0},{-1,4,0}};
 b=T::BUILD(c.frame);if(!T::RECONCILE(b))return 5;
 p=T::PROJECT(c,b.forward);if(p.awaits_projection||p.x.numerator||p.y.numerator)return 6;
 T::PBI t{};t.count=3;t.keys[1]=c.frame;t.keys[2].yaw={0,1,2};
 for(unsigned i=0;i<3;++i)if(!T::STEP(t,false))return 7;
 if(t.index)return 8;
 if(!T::STEP(t,true)||t.index!=2||!T::STEP(t,false)||t.index)return 9;
 t.keys[1].yaw.q=0;if(T::STEP(t,false)||t.index)return 10;
 b.forward.x+=1;if(T::RECONCILE(b))return 11;
 c.frame.yaw.q=0;if(T::PROJECT(c,{0,10,0}).awaits_projection==false)return 12;
 return 0;
}
