// SPDX-License-Identifier: 0BSD
#pragma once
#include "HUMANISM_COREAO.hpp"
namespace SWE::TRYST {
using SOURCE=HUMANISM_COREAO::SOURCE;
inline constexpr SOURCE SOURCES[]{
 {1,"https://pubmed.ncbi.nlm.nih.gov/9599440/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/31390934/"},
 {1,"https://pubmed.ncbi.nlm.nih.gov/17352602/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/11392867/"},
 {2,"https://pubmed.ncbi.nlm.nih.gov/23921674/"},
 {2,"https://doi.org/10.1146/annurev-psych-010416-044038"},
 {3,"https://www.apa.org/research-practice/conduct-research/self-determination-theory.html"},
 {3,"https://selfdeterminationtheory.org/topics/application-relationships/"},
 {3,"https://doi.org/10.1111/pere.12429"}
};
static_assert(HUMANISM_COREAO::BLEND(SOURCES));
inline constexpr char SERIALIZED[]="TRYST/COREAO|NINZA>MINZA>RECIPROCITY";
inline constexpr char ROUTE[]="IDENTIFY>OFFER>ENUMERATE>CONSENT>COUPLE>REVIEW>RELEASE";
inline constexpr char PROVENANCE[]="shared/GAMETES_BIG_BANG.hpp|fa84785d9132082b8daa2a6b221d487b19956162\nshared/SUPERTOOLONG.hpp|4fa3d56d73d3dc64a817dd8e6d954a455efab9de\nshared/TISSUES_FAMILY_SYSTEMS.hpp|b1d7aff6c335cd855e5d8f3b2062ab69521e5e3c";
using U=unsigned long long;
enum class CHOICE : unsigned char { UNKNOWN, YES, NO, WITHDRAWN };
enum class ROLE : unsigned char { NINZA_YING, NINZA_YANG, MINZA_YING, MINZA_YANG };
struct PORT { U identity; ROLE role; };
struct PAIR { PORT left,right; };
struct MATCHING { PAIR pair[2]; };
struct CATALOG { PORT original[4]; PAIR edges[6]; MATCHING matching[3]; bool valid; };
// Complete unordered pairs and disjoint perfect matchings on four distinct
// symbolic ports. No ranking, forced relationship, or biological crossing.
constexpr CATALOG ENUMERATE(const PORT (&p)[4]) noexcept {
 CATALOG c{{p[0],p[1],p[2],p[3]},{},{},false};
 for(unsigned i=0;i<4;++i){
  if(!p[i].identity||static_cast<unsigned>(p[i].role)>3)return c;
  for(unsigned j=0;j<i;++j)
   if(p[i].identity==p[j].identity||p[i].role==p[j].role)return c;
 }
 unsigned k=0;
 for(unsigned i=0;i<4;++i)for(unsigned j=i+1;j<4;++j)c.edges[k++]={p[i],p[j]};
 c.matching[0]={{ {p[0],p[1]}, {p[2],p[3]} }};
 c.matching[1]={{ {p[0],p[2]}, {p[1],p[3]} }};
 c.matching[2]={{ {p[0],p[3]}, {p[1],p[2]} }};
 c.valid=true;return c;
}
struct OFFER { PAIR pair; U revision; CHOICE left,right; };
constexpr bool VALID_PAIR(PAIR p) noexcept {
 return p.left.identity&&p.right.identity&&p.left.identity!=p.right.identity&&
 static_cast<unsigned>(p.left.role)<4&&static_cast<unsigned>(p.right.role)<4&&p.left.role!=p.right.role;
}
constexpr bool COUPLED(OFFER o) noexcept {
 return VALID_PAIR(o.pair)&&o.revision&&o.left==CHOICE::YES&&o.right==CHOICE::YES;
}
constexpr OFFER TWIST(OFFER o) noexcept {
 return {{o.pair.right,o.pair.left},o.revision,o.right,o.left};
}
constexpr OFFER RELEASE(OFFER o,bool left) noexcept {
 if(left)o.left=CHOICE::WITHDRAWN;else o.right=CHOICE::WITHDRAWN;
 return o;
}
// Reoffer must never inherit consent.
constexpr OFFER REOFFER(OFFER o,U revision) noexcept {
 return {o.pair,revision&&revision!=o.revision?revision:0,CHOICE::UNKNOWN,CHOICE::UNKNOWN};
}
inline constexpr PORT FIXTURE[]{{1,ROLE::NINZA_YING},{2,ROLE::NINZA_YANG},{3,ROLE::MINZA_YING},{4,ROLE::MINZA_YANG}};
inline constexpr auto ALL=ENUMERATE(FIXTURE);
static_assert(ALL.valid&&ALL.edges[5].left.identity==3&&ALL.edges[5].right.identity==4);
static_assert(ALL.matching[2].pair[0].right.identity==4);
inline constexpr OFFER EXAMPLE{{FIXTURE[0],FIXTURE[3]},1,CHOICE::YES,CHOICE::YES};
static_assert(COUPLED(EXAMPLE));
static_assert(TWIST(TWIST(EXAMPLE)).pair.left.identity==1);
static_assert(!COUPLED(RELEASE(EXAMPLE,true)));
static_assert(!COUPLED(RELEASE(EXAMPLE,false)));
static_assert(!COUPLED(REOFFER(EXAMPLE,2)));
static_assert(!COUPLED({EXAMPLE.pair,1,CHOICE::YES,CHOICE::UNKNOWN}));
inline constexpr bool PERSON_IS_PORT=false;
inline constexpr bool RELATIONSHIP_IS_MANDATORY=false;
inline constexpr bool PAIRING_PREDICTS_COMPATIBILITY=false;
inline constexpr bool INDEPENDENT_QUALIFICATION=false;
}
