// SPDX-License-Identifier: 0BSD
#include "../shared/CONCERTO_SCROLL.hpp"
namespace S=GLONASS::CONCERTO::TORNRADAM;
int main(){
 S::ROW rows[4]{};
 for(unsigned i=0;i<4;++i){
  rows[i]={{S::DOMAIN::NETWORK,1,2,3},10+i,1,20+i,{}};
  rows[i].payload.bytes[0]=1;
 }
 rows[1].revision=2;rows[2].revision=2;rows[3].key.datum=4;
 S::H::Digest seal{};if(!S::digest(rows,4,seal))return 1;
 S::RANK ranks[4]{};S::REPORT report{};
 if(S::reduxtun(rows,4,nullptr,ranks,report)!=S::STATUS::HOLD||report.rows)return 2;
 if(S::reduxtun(rows,4,&seal,ranks,report)!=S::STATUS::EXACT||
 report.current!=2||report.superseded!=2||report.review||
 ranks[0].rank!=3||ranks[1].rank!=1||ranks[2].rank!=2||!S::radam(ranks[1].state)||S::radam(ranks[2].state))return 3;
 if(S::reduxtun(rows,4,&seal,ranks,report)!=S::STATUS::EXACT||report.current!=2)return 4;
 rows[2].payload.bytes[0]=2;
 if(S::reduxtun(rows,4,&seal,ranks,report)!=S::STATUS::REJECTED||report.current!=2)return 5;
 if(!S::digest(rows,4,seal)||S::reduxtun(rows,4,&seal,ranks,report)!=S::STATUS::EXACT||
 report.review!=3||report.current!=1||report.superseded||S::radam(ranks[1].state))return 6;
 for(unsigned d=1;d<=9;++d){rows[0].key.domain=S::DOMAIN(d);if(!S::valid(rows[0]))return 7;}
 return S::RELEASE_HOLD&&!S::DESTRUCTIVE?0:8;
}
