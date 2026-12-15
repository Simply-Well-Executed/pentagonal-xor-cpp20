// SPDX-License-Identifier: 0BSD
#include "../shared/SILVERLINE_ROSE.hpp"
namespace R=GLONASS::SILVERLINE::ROSE;
constexpr bool fixture(){
 R::TOPOLOGY<3> t{99,{{1,99,4},{2,99,0},{3,99,5}}};
 R::U v=0;
 if(!R::extent(t,v)||v!=9||!R::route(t,3,v)||v!=99)return false;
 if(R::route(t,99,v)||v!=99)return false;
 auto bad=t;bad.areas[1].id=1;if(R::extent(bad,v)||v!=99)return false;
 bad=t;bad.areas[1].executive=100;if(R::extent(bad,v))return false;
 bad=t;bad.areas[0].extent=~R::U(0);if(R::extent(bad,v))return false;
 bad=t;bad.areas[0].id=99;if(R::extent(bad,v))return false;
 return R::RELEASE_HOLD;
}
static_assert(fixture());
int main(){return fixture()?0:1;}
