// SPDX-License-Identifier: 0BSD
#include "../shared/ZODIARA_RESPONDEO.hpp"
namespace Z=GLONASS::ZODIARA;
namespace Q=Z::QUAERO;
namespace R=Z::RESPONDEO;
template<unsigned N> constexpr bool run(const char (&s)[N],const Q::SNAPSHOT<5>& db,
 unsigned hits,unsigned unknown,unsigned prefix,unsigned examined) noexcept {
 Z::KERNEL k{};Q::ANSWER<5> a{};
 if(Z::compile(s,N-1,k)!=Z::STATUS::READY||!db.execute(k,a)||
 a.count!=hits||a.unknown!=unknown||a.prefix_dimensions!=prefix||a.examined!=examined||
 a.route!=(prefix?Q::ROUTE::PREFIX:Q::ROUTE::SCAN)||!R::verify(db,k,a))return false;
 return true;
}
constexpr bool fixture(){
 const Z::S::ROW rows[]={
 {{9,7,6,12,17},1,1,1,-500,-490,1,true},
 {{8,7,6,10,18},2,1,2,0,0,0,false},
 {{9,7,7,10,11},1,2,3,0,0,0,false},
 {{9,8,6,10,19},1,1,4,-500,-480,2,true},
 {{1,1,1,10,0},1,1,5,-1,1,1,true}};
 Q::SNAPSHOT<5> db{};
 if(!db.load(12,1,rows,5)||db.load(12,2,rows,5))return false;
 if(!run("QUAERO ALL",db,5,0,0,5)||
 !run("QUAERO QUIS PERSON=9",db,3,0,1,3)||
 !run("QUAERO NEXUS EDGE=7 AND QUIS PERSON=9",db,2,0,2,2)||
 !run("QUAERO QUIS PERSON=9 AND NEXUS EDGE=7 AND VERITAS SOURCE=6 AND TEMPUS TICK=12 AND LOCUS ADDRESS=17",db,1,0,5,1)||
 !run("QUAERO VERITAS SOURCE=6",db,3,0,0,5)||
 !run("QUAERO QUIS PERSON=9 OR QUIS PERSON=8",db,4,0,0,5)||
 !run("QUAERO QUIS PERSON=9 AND (NEXUS EDGE=7 OR LOCUS ADDRESS=19)",db,3,0,1,3)||
 !run("QUAERO QUIS PERSON=9 AND QUIS PERSON=8",db,0,0,0,5)||
 !run("QUAERO QUIS PERSON=99",db,0,0,1,0)||
 !run("QUAERO QUIS PERSON=9 AND NOT TEMPUS VALID_FROM=-500",db,0,1,1,3)||
 !run("QUAERO TEMPUS VALID_FROM=UNKNOWN",db,2,0,0,5)||
 !run("QUAERO NOT LOCUS SPATIAL=1",db,1,2,0,5))return false;
 Z::KERNEL k{};constexpr char query[]="QUAERO QUIS PERSON=9";
 if(Z::compile(query,sizeof(query)-1,k)!=Z::STATUS::READY)return false;
 Q::ANSWER<5> a{};if(!db.execute(k,a)||!R::verify(db,k,a))return false;
 auto bad=a;--bad.count;if(R::verify(db,k,bad))return false;
 bad=a;bad.hit[0]=bad.hit[1];if(R::verify(db,k,bad))return false;
 bad=a;++bad.hit[0].row.core.source;if(R::verify(db,k,bad))return false;
 bad=a;++bad.hit[0].slot;if(R::verify(db,k,bad))return false;
 bad=a;++bad.revision;if(R::verify(db,k,bad))return false;
 bad=a;bad.route=Q::ROUTE::SCAN;if(R::verify(db,k,bad))return false;
 bad=a;++bad.unknown;if(R::verify(db,k,bad))return false;
 Z::KERNEL other{};constexpr char alt[]="QUAERO QUIS PERSON=8";
 if(Z::compile(alt,sizeof(alt)-1,other)!=Z::STATUS::READY||R::verify(db,other,a))return false;
 // Invalid kernel does not overwrite a prior answer.
 k.node[k.root].value=8;
 if(db.execute(k,a)||a.count!=3||a.query.node[a.query.root].value!=9)return false;
 Z::TRUTH guard=Z::TRUTH::TRUE_VALUE;
 if(Z::PENTASTAR::LOCUS(a.query.node[a.query.root],rows[0],guard)||guard!=Z::TRUTH::TRUE_VALUE)return false;
 Q::SNAPSHOT<5> wrong{};if(!wrong.load(13,1,rows,5)||R::verify(wrong,a.query,a))return false;
 return true;
}
int main(){return fixture()?0:1;}
