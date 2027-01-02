// SPDX-License-Identifier: 0BSD
#include "../shared/GLONASS/GLONASS_VERTEX23D_SPLENDID.hpp"
namespace S=GLONASS::VERTEX23D::SPLENDID;
int main(){
 S::PROFILE p{};
 if(!S::VALID(p)||p.phase!=54||p.raw_yaw!=9000054)return 1;
 if(!S::SELECT(S::STYLE::CHIBIFORM_FACE,p)||!S::VALID(p)||p.phase!=0||p.display_d!=2)return 2;
 if(!S::SELECT(S::STYLE::CHIBIFORM_SILHOUETTE,p)||!S::VALID(p)||p.phase!=12)return 3;
 unsigned face=0,sil=0;
 for(unsigned i=0;i<360;++i){if(S::FACE_OPTIMUM(i))++face;if(S::SILHOUETTE_OPTIMUM(i))++sil;}
 if(face!=23||sil!=4||S::FACE_OPTIMUM(54)||S::SILHOUETTE_OPTIMUM(54))return 4;
 if(S::SELECT(static_cast<S::STYLE>(0),p)||!S::VALID(p))return 5;
 p.phase=54;if(S::VALID(p))return 6;
 if(S::REALISM_GEO01.silhouette!=22*16+80*4+345||
 S::REALISM_GEO01.face!=28*16+101*4+427||
 S::CHIBIFORM_FACE_GEO01.silhouette!=10*16+58*4+227||
 S::CHIBIFORM_FACE_GEO01.face!=10*16+73*4+322)return 7;
 return 0;
}
