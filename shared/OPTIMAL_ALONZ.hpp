// SPDX-License-Identifier: 0BSD
#pragma once
#include "THAIZARKEEPERS.hpp"
namespace DAVINCI::OPTIMAL::ALONZ {
using U=unsigned long long;using I=long long;
inline constexpr U GOLD_NUM=1618034,GOLD_DEN=1000000;
enum class REASON { NONE, DOMAIN_INVALID, ARITHMETIC_OVERFLOW, DEFICIT, INCOMPLETE };
struct BOOK { U opening{},incoming{},outgoing{},closing{},primary{},secondary{}; REASON reason=REASON::INCOMPLETE; bool conjunction=true; };
constexpr BOOK BALANCE(U opening,U incoming,U outgoing) noexcept {
 BOOK b{opening,incoming,outgoing};
 if(incoming>~U(0)-opening){b.reason=REASON::ARITHMETIC_OVERFLOW;b.conjunction=false;return b;}
 U total=opening+incoming;
 if(outgoing>total){b.reason=REASON::DEFICIT;b.conjunction=false;return b;}
 b.closing=total-outgoing;
 // Complementary allocation using 1/phi approximation; ties to odd.
 U q=b.closing/GOLD_NUM,r=b.closing%GOLD_NUM;
 U product=r*GOLD_DEN;
 b.primary=q*GOLD_DEN+product/GOLD_NUM;
 U rem=product%GOLD_NUM;
 if(rem*2>GOLD_NUM||(rem*2==GOLD_NUM&&b.primary%2==0))++b.primary;
 b.secondary=b.closing-b.primary;b.reason=REASON::NONE;return b;
}
enum class CELL { VISIBLE, RESERVE, DORMANT };
enum class HEADING { NORTH,EAST,SOUTH,WEST };
struct CONFIG { I origin_x{},origin_y{}; unsigned width=25,height=17,radius=3; HEADING heading=HEADING::NORTH; bool reserve=true; };
struct GRID {
 CONFIG source{};
 I camera_x{},camera_y{};
 CELL cell[1024]{};
 unsigned visible{},reserve{},dormant{},total{};
 bool conjunction=true,complete=false;
 REASON reason=REASON::INCOMPLETE;
};
constexpr bool VALID(CONFIG c) noexcept {
 return c.origin_x>=-1000000&&c.origin_x<=1000000&&c.origin_y>=-1000000&&c.origin_y<=1000000&&
 c.width>=1&&c.width<=32&&c.height>=1&&c.height<=32&&c.radius>=1&&c.radius<=32&&
 static_cast<unsigned>(c.heading)<=3;
}
constexpr GRID MAP(CONFIG c,I x,I y) noexcept {
 GRID g{};g.source=c;g.camera_x=x;g.camera_y=y;
 if(!VALID(c)||x<-1000000||x>1000000||y<-1000000||y>1000000){
  g.reason=REASON::DOMAIN_INVALID;g.conjunction=false;return g;
 }
 g.total=c.width*c.height;
 for(unsigned j=0;j<c.height;++j)for(unsigned i=0;i<c.width;++i){
  I dx=c.origin_x+I(i)-x,dy=c.origin_y+I(j)-y;
  I front=0;
  switch(c.heading){case HEADING::NORTH:front=-dy;break;case HEADING::EAST:front=dx;break;
  case HEADING::SOUTH:front=dy;break;case HEADING::WEST:front=-dx;break;}
  U d=U(dx*dx+dy*dy);
  U rad=U(c.radius)*c.radius;
  // 120-degree full cone; exact squared comparisons, including center.
  bool visible=d<=rad&&front>=0&&4*U(front*front)>=d;
  // Bound first so the scaled comparison cannot overflow.
  bool reserve=c.reserve&&d<=4*rad&&d*GOLD_DEN*GOLD_DEN<=rad*GOLD_NUM*GOLD_NUM;
  CELL s=visible?CELL::VISIBLE:reserve?CELL::RESERVE:CELL::DORMANT;
  g.cell[j*c.width+i]=s;
  if(s==CELL::VISIBLE)++g.visible;else if(s==CELL::RESERVE)++g.reserve;else ++g.dormant;
 }
 g.complete=true;g.conjunction=g.visible+g.reserve+g.dormant==g.total;
 g.reason=g.conjunction?REASON::NONE:REASON::DOMAIN_INVALID;return g;
}
constexpr bool fixtures() noexcept {
 auto b=BALANCE(445,167,36);
 if(b.reason!=REASON::NONE||b.closing!=576||b.primary!=356||b.secondary!=220)return false;
 if(BALANCE(~U(0),1,0).reason!=REASON::ARITHMETIC_OVERFLOW||BALANCE(1,0,2).reason!=REASON::DEFICIT)return false;
 auto g=MAP({},12,8);
 if(!g.complete||!g.conjunction||g.total!=425||g.cell[8*25+12]!=CELL::VISIBLE||
 g.cell[0]!=CELL::DORMANT)return false;
 auto c=g.source;c.reserve=false;auto q=MAP(c,12,8);
 return q.complete&&q.reserve==0&&q.visible==g.visible&&q.dormant==g.dormant+g.reserve;
}
static_assert(fixtures());
}
// Visibility candidates only. No occlusion proof, GPU calls or state deletion.
