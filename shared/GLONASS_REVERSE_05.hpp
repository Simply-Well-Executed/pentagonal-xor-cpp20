// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_06.hpp"
namespace DAVINCI::REACTOR {
namespace B=DATUMODELNOFUN;
using I=long long;
using U=unsigned long long;
constexpr I LIMIT=1000000000LL;
struct JEWEL { I axis[9]{}; };
struct LONGA { I axis[9]{}; };
struct PRIMEJEWEL {
 I midpoint[9]{};
 I residual[9]{};
 static constexpr I denominator=2;
 bool valid=true;
};
constexpr bool BOUNDED(I v) noexcept {return v>=-LIMIT&&v<=LIMIT;}
constexpr PRIMEJEWEL FUSION(JEWEL j,LONGA l) noexcept {
 PRIMEJEWEL p{};
 for(unsigned i=0;i<9;++i){
  if(!BOUNDED(j.axis[i])||!BOUNDED(l.axis[i])){p.valid=false;return p;}
  p.midpoint[i]=j.axis[i]+l.axis[i];
  p.residual[i]=j.axis[i]-l.axis[i];
 }
 p.valid=true;return p;
}
struct HALVES { JEWEL jewel{}; LONGA longa{}; bool valid=false; };
constexpr HALVES UNFOLD(const PRIMEJEWEL& p) noexcept {
 HALVES h{};
 if(!p.valid)return h;
 for(unsigned i=0;i<9;++i){
  I m=p.midpoint[i],e=p.residual[i];
  if(m<-2*LIMIT||m>2*LIMIT||e<-2*LIMIT||e>2*LIMIT)return {};
  I j=m+e,l=m-e;
  if(j%2||l%2)return {};
  j/=2;l/=2;
  if(!BOUNDED(j)||!BOUNDED(l))return {};
  h.jewel.axis[i]=j;h.longa.axis[i]=l;
 }
 h.valid=true;return h;
}
struct ORB {
 U jewel_id{},longa_id{};
 PRIMEJEWEL prime{};
 bool valid=false;
};
constexpr ORB MAKE_ORB(U jid,U lid,JEWEL j,LONGA l) noexcept {
 if(!jid||!lid||jid==lid)return {};
 auto p=FUSION(j,l);
 return {jid,lid,p,p.valid};
}
constexpr bool VALID(const ORB& o) noexcept {
 return o.valid&&o.jewel_id&&o.longa_id&&o.jewel_id!=o.longa_id&&UNFOLD(o.prime).valid;
}
// Distinct lab and game consumers may read the same reversible descriptor.
// No inference of physical units or conserved quantities from geometry alone.
struct SNAPSHOT {
 U step{};
 ORB orb{};
 B::PRESENTATION presentation{};
 bool valid=false;
};
constexpr SNAPSHOT PRESENT(const B::BACKPLANE& b,const ORB& o,U frame,
 B::S::CAMERA camera,B::S::VISIBILITY visible={}) noexcept {
 SNAPSHOT s{};
 if(!VALID(o)||!B::VALID(b))return s;
 s.step=b.step;s.orb=o;s.presentation=B::PRESENT(b,frame,camera,visible);
 s.valid=s.presentation.valid;return s;
}
struct PREVIEW {
 unsigned fusion_percent;
 I rotation_degrees;
 unsigned spread_hundredths;
 bool wire,residual;
};
inline constexpr PREVIEW SELECTED_PREVIEW{100,-56,130,true,true};
constexpr bool fixtures() noexcept {
 if(!PRIMEJEWEL{}.valid||!UNFOLD(PRIMEJEWEL{}).valid)return false;
 constexpr JEWEL j{{1,-2,3,-4,5,-6,7,-8,LIMIT}};
 constexpr LONGA l{{0,3,-4,5,-6,7,-8,9,-LIMIT}};
 auto o=MAKE_ORB(1,2,j,l);
 if(!VALID(o)||o.prime.midpoint[0]!=1||o.prime.residual[0]!=1||
 o.prime.midpoint[8]!=0||o.prime.residual[8]!=2*LIMIT)return false;
 auto h=UNFOLD(o.prime);
 if(!h.valid)return false;
 for(unsigned i=0;i<9;++i)
  if(h.jewel.axis[i]!=j.axis[i]||h.longa.axis[i]!=l.axis[i])return false;
 auto bad=o.prime;bad.residual[0]=0;
 if(UNFOLD(bad).valid)return false;
 bad=o.prime;bad.midpoint[0]=2*LIMIT;bad.residual[0]=2*LIMIT;
 if(UNFOLD(bad).valid||MAKE_ORB(1,1,j,l).valid)return false;
 auto big=j;big.axis[0]=LIMIT+1;
 if(FUSION(big,l).valid)return false;
 constexpr AEREATH::INFINITI r{AEREATH::DIRECTION::NEGATIVE,5,123};
 constexpr AEREATH::HANDS hands{r,r};
 auto w=B::K::WRAP(AEREATH::BIND(SOURCE_SCENE,{},AEREATH::MOLD(r,hands)),1410);
 auto b=B::INIT(w,B::SELECTED_FIXTURE,343,1410);
 auto s=PRESENT(b,o,1,{{},11,22});
 return s.valid&&s.step==0&&b.step==0&&s.orb.jewel_id==1&&
 s.orb.longa_id==2&&s.presentation.acoustic.valid;
}
static_assert(fixtures());
}
// Nine paired channels retain eighteen scalar degrees of freedom.
// No physical reactor, nine-dimensional sphere mesh or energy model implied.
