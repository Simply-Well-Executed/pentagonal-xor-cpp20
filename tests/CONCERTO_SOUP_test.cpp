// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_SOUP.hpp"
namespace G=GLONASS::CONCERTO::GRAPHICS;
namespace C=GLONASS::CONCERTO;
namespace R=C::R;
bool eq(const G::Q& q,C::U n,C::U d=1){
 G::Q x{};return R::make(false,n,d,x)==R::STATE::EXACT&&!q.negative&&
 R::cmp(q.numerator,x.numerator)==0&&R::cmp(q.denominator,x.denominator)==0;
}
int main(){
 G::SOUP s{1,2,3*G::MUE,112,1};G::PHASE p{};
 if(G::phase(s,1,p)!=G::STATUS::EXACT||!eq(p.elapsed,1,112))return 1;
 if(G::phase(s,168,p)!=G::STATUS::EXACT||!eq(p.oif,1,2)||!eq(p.complement,1,2))return 2;
 if(G::phase(s,336,p)!=G::STATUS::EXACT||!p.reverse||!eq(p.oif,1))return 3;
 if(G::phase(s,672,p)!=G::STATUS::EXACT||p.reverse||!eq(p.oif,0))return 4;
 G::RASTER::FRAMEBUFFER raster{};G::H::Digest pixels{};
 if(!G::raster_digest(raster,pixels))return 5;
 G::FRAME f[3]={{1,2,0,10,1,20,G::FACE::D,G::NTZ::NATIVE,pixels},
 {1,2,0,11,2,21,G::FACE::D,G::NTZ::NATIVE,pixels},
 {1,2,1,12,1,22,G::FACE::P,G::NTZ::PREDICTED,pixels}};
 G::A::ROW rows[3]{};for(unsigned i=0;i<3;++i)if(!G::project(f[i],rows[i]))return 6;
 G::H::Digest seal{};if(!G::A::digest(rows,3,seal))return 7;
 G::REPORT report{};
 if(G::reconcile(f,3,nullptr,report)!=G::STATUS::HOLD||report.present)return 8;
 if(G::reconcile(f,3,&seal,report)!=G::STATUS::EXACT||!report.present||
 report.native!=1||report.predicted!=1||report.repeated||report.ranking.superseded!=1)return 9;
 f[2].zone=G::NTZ::NATIVE;
 if(G::reconcile(f,3,&seal,report)!=G::STATUS::REJECTED)return 10;
 return G::RELEASE_HOLD&&!G::OPTICAL_MEASURED&&!G::ENERGY_MEASURED?0:11;
}
