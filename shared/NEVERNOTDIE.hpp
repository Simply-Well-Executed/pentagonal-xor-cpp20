// SPDX-License-Identifier: 0BSD
#pragma once
#include "REELNATIVE_MULTIPLEX.hpp"
namespace NEVERNOTDIE {
using U=unsigned long long;
struct FRACTION {U numerator,denominator;bool valid;};
constexpr int DUTCH_CROSSING(U x,U y,U t) noexcept {
 return ((x^y^t)&1ULL)?-1:1;
}
constexpr FRACTION ALPHA(unsigned background,unsigned foreground,unsigned a) noexcept {
 if(background>255||foreground>255||a>255)return {};
 return {U(foreground)*a+U(background)*(255-a),255,true};
}
constexpr FRACTION SWISS_CROSS(U t) noexcept {
 if(t>100)return {};
 return {t*t*(300-2*t),1000000,true};
}
// Normalized integer cross mask; coordinates and progress in [0,100].
// Occupancy is derived from covered cells, not assumed equal to progress.
constexpr bool CROSS(U x,U y,U progress) noexcept {
 if(x>100||y>100||progress>100||!progress)return false;
 if(progress==100)return true;
 U dx=x>50?x-50:50-x,dy=y>50?y-50:50-y;
 return (2*dx<=progress&&6*dy<=progress)||(6*dx<=progress&&2*dy<=progress);
}
struct TRANSITION {U progress,vibrance;bool valid;};
// Fixed point: progress in basis points, vibrance in percent.
// One step advances vibrance*10 basis points (0..10%).
constexpr TRANSITION STEP(TRANSITION s,bool forward) noexcept {
 if(!s.valid||s.progress>10000||s.vibrance>100)return {};
 U d=s.vibrance*10;
 s.progress=forward?(d>10000-s.progress?10000:s.progress+d):(d>s.progress?0:s.progress-d);
 return s;
}
struct SEAL {
 U id,parent,source,x,y,w,h,alpha,magenta,occupancy,vibrance;
};
constexpr bool NICE(SEAL s,U width,U height) noexcept {
 return s.id&&s.source&&s.w&&s.h&&s.x<=width&&s.y<=height&&s.w<=width-s.x&&s.h<=height-s.y&&s.alpha<=255&&s.magenta<=255&&s.occupancy<=100&&s.vibrance<=100;
}
constexpr bool KIND(SEAL s) noexcept {return s.id&&s.source&&s.id!=s.parent;}
// Ordered parent-before-child graph; unique IDs, no dangling parents or cycles.
// Array order is compositing order; caller owns actual independent reel bytes.
template<unsigned N> constexpr bool SEAL_ON_SEAL(const SEAL (&s)[N],U w,U h) noexcept {
 for(unsigned i=0;i<N;++i){
  if(!NICE(s[i],w,h)||!KIND(s[i]))return false;
  bool parent=s[i].parent==0;
  for(unsigned j=0;j<i;++j){
   if(s[j].id==s[i].id)return false;
   if(s[j].id==s[i].parent)parent=true;
  }
  if(!parent)return false;
 }
 return true;
}
enum class STAGE {Sigma,Pi,Di,Pi_return,BiDi,Ecleptar,Unionaze};
struct PASS {STAGE stage[7];unsigned passes;bool valid;};
// One conceptual traversal; never claims native codec execution or inversion of a flattened image.
template<unsigned N> constexpr PASS SigmaPiDiPiBiDiEcleptarunionaze(const SEAL (&s)[N],U w,U h) noexcept {
 return {{STAGE::Sigma,STAGE::Pi,STAGE::Di,STAGE::Pi_return,STAGE::BiDi,STAGE::Ecleptar,STAGE::Unionaze},1,SEAL_ON_SEAL(s,w,h)};
}
constexpr bool fixtures() noexcept {
 if(DUTCH_CROSSING(0,0,0)+DUTCH_CROSSING(0,0,1)!=0)return false;
 if(ALPHA(120,255,0).numerator!=120ULL*255||ALPHA(120,255,255).numerator!=255ULL*255)return false;
 if(SWISS_CROSS(0).numerator||SWISS_CROSS(50).numerator!=500000||SWISS_CROSS(100).numerator!=1000000)return false;
 if(CROSS(50,50,0)||!CROSS(0,0,100)||!CROSS(50,50,1))return false;
 if(STEP({5420,38,true},true).progress!=5800||STEP({50,100,true},false).progress!=0)return false;
 constexpr SEAL s[]={{1,0,11,0,0,1280,720,255,0,100,0},{2,1,12,0,0,1280,720,128,255,54,38},{3,2,13,1200,660,80,60,128,0,100,0}};
 if(!SigmaPiDiPiBiDiEcleptarunionaze(s,1280,720).valid)return false;
 constexpr SEAL bad[]={{1,2,11,0,0,1,1,255,0,100,0},{2,1,12,0,0,1,1,255,0,100,0}};
 return !SEAL_ON_SEAL(bad,1280,720);
}
static_assert(fixtures());
}
