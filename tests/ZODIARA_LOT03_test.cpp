// SPDX-License-Identifier: 0BSD
#include "../shared/ZODIARA.hpp"
namespace Z=GLONASS::ZODIARA;
namespace H=Z::HANZI;
namespace P=Z::HANZEYE;
using T=Z::TRUTH;
template<unsigned N> constexpr Z::STATUS compile(const char (&s)[N],Z::KERNEL& k) noexcept{return Z::compile(s,N-1,k);}
constexpr bool fixture(){
 Z::KERNEL k{};
 Z::S::ROW r{{9,7,6,10,17},1,2,3,-500,-490,4,true};
 if(compile("QUAERO QUIS PERSON=9 OR QUIS PERSON=8 AND LOCUS ADDRESS=0",k)!=Z::STATUS::READY||
 Z::evaluate(k,r)!=T::TRUE_VALUE||!Z::verify(k))return false;
 if(compile("QUAERO (QUIS PERSON=9 OR QUIS PERSON=8) AND LOCUS ADDRESS=0",k)!=Z::STATUS::READY||
 Z::evaluate(k,r)!=T::FALSE_VALUE)return false;
 if(compile("QUAERO QUIS CLASS=1 AND NEXUS EDGE=7 AND VERITAS SOURCE=6 AND VERITAS VERSION=2 AND VERITAS TRANSACTION=3 AND TEMPUS TICK=10 AND TEMPUS VALID_FROM=-500 AND TEMPUS VALID_UNTIL=-490 AND LOCUS SPATIAL=4 AND LOCUS ADDRESS=17 AND QUIS PERSON=9",k)!=Z::STATUS::READY||
 Z::evaluate(k,r)!=T::TRUE_VALUE)return false;
 if(compile("QUAERO NOT TEMPUS VALID_FROM=-500",k)!=Z::STATUS::READY||Z::evaluate(k,r)!=T::FALSE_VALUE)return false;
 r.interval_known=false;r.valid_from=0;r.valid_until=0;r.spatial=0;
 if(Z::evaluate(k,r)!=T::UNKNOWN)return false;
 if(compile("QUAERO TEMPUS VALID_FROM=UNKNOWN AND LOCUS SPATIAL=UNKNOWN",k)!=Z::STATUS::READY||Z::evaluate(k,r)!=T::TRUE_VALUE)return false;
 if(compile("QUAERO TEMPUS VALID_FROM=0",k)!=Z::STATUS::READY||Z::evaluate(k,r)!=T::UNKNOWN)return false;
 if(compile("QUAERO ALL",k)!=Z::STATUS::READY||Z::evaluate(k,r)!=T::TRUE_VALUE)return false;
 // Failure must preserve the previously compiled kernel.
 if(compile("QUAERO QUIS PERSON=0",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO QUIS PERSON=4294967296",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO TEMPUS TICK=18446744073709551616",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO TEMPUS TICK=-1",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO TEMPUS VALID_FROM=-1000001",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO LOCUS SPATIAL=0",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO NEXUS EDGE=UNKNOWN",k)!=Z::STATUS::SEMANTIC||
 compile("QUAERO QUIS SOURCE=6",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO (ALL",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO ALL ALL",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO QUIS PERSON=09",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO TEMPUS VALID_FROM=-0",k)!=Z::STATUS::SYNTAX||
 compile("QUAERO ALL; DELETE",k)!=Z::STATUS::SYNTAX||
 !Z::verify(k)||Z::evaluate(k,r)!=T::TRUE_VALUE)return false;
 if(compile("QUAERO TEMPUS TICK=18446744073709551615",k)!=Z::STATUS::READY)return false;
 r.core.tick=~Z::U{0};if(Z::evaluate(k,r)!=T::TRUE_VALUE)return false;
 k.node[k.root].value=0;if(Z::verify(k)||Z::evaluate(k,r)!=T::UNKNOWN)return false;
 return true;
}
constexpr bool bounds(){
 H::STREAM s{};s.count=42;
 const char bad[]={'Q','\0','A'};
 if(H::lex(bad,3,s)||s.count!=42)return false;
 char many[129]{};for(auto& c:many)c='(';
 if(H::lex(many,129,s)||s.count!=42)return false;
 P::TREE t{};t.count=42;
 constexpr char deep[]="QUAERO NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT NOT ALL";
 if(P::parse(deep,sizeof(deep)-1,t)||t.count!=42)return false;
 return true;
}
static_assert(fixture());
static_assert(bounds());
int main(){return fixture()&&bounds()?0:1;}
