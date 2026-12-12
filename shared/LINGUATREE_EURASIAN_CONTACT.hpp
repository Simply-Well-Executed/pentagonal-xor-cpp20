// SPDX-License-Identifier: 0BSD
#pragma once
#include "LINGUATREE.hpp"
namespace LINGUATREE::EURASIAN_CONTACT {
inline constexpr bool RELEASE_HOLD=true;
// Original seed IDs remain unchanged. Local extension IDs are explicit.
inline constexpr NODE extra[]{
    {30,FAMILY::TURKIC,"Uzbek"},
    {31,FAMILY::URALIC,"Livonian"}
};
constexpr const NODE* lookup(unsigned id){
    if(const auto* n=LINGUATREE::find(id))return n;
    for(const auto& n:extra)if(n.id==id)return &n;
    return nullptr;
}
struct SOURCE { unsigned id; const char* url; };
inline constexpr SOURCE sources[]{
    {1,"https://tsj.enu.kz/index.php/new/article/view/551"},
    {2,"https://www.iranicaonline.org/articles/central-asia-xiv/"},
    {3,"https://ojs.utlib.ee/index.php/jeful/article/view/jeful.2014.5.2.06"},
    {4,"https://ojs.utlib.ee/index.php/jeful/article/view/jeful.2014.5.1.05"}
};
struct CONTACT { unsigned donor,recipient,source; EDGE kind; };
// Directed language-level summaries; not claims about every dialect or speaker.
inline constexpr CONTACT documented[]{
    {9,7,1,EDGE::BORROWING},
    {30,26,2,EDGE::CONTACT},
    {31,4,3,EDGE::CONTACT},
    {5,4,3,EDGE::CONTACT},
    {4,31,4,EDGE::CONTACT}
};
constexpr bool valid(CONTACT c){
    if(!lookup(c.donor)||!lookup(c.recipient)||c.donor==c.recipient)return false;
    if(c.kind!=EDGE::CONTACT&&c.kind!=EDGE::BORROWING)return false;
    for(const auto& s:sources)if(s.id==c.source)return true;
    return false;
}
// Display coordinates only: user-proposed staggered corridor.
// No numerical similarity, ancestry or contact-strength interpretation.
struct PLACEMENT { unsigned id, column,row; };
inline constexpr PLACEMENT exploratory[]{
    {7,2,0},{9,2,1},{1,1,0},{2,1,1},{3,1,2},{4,1,3},{26,1,4},{6,0,0},{8,0,1}
};
constexpr bool fixture(){
    for(const auto& c:documented)if(!valid(c))return false;
    for(const auto& p:exploratory)if(!lookup(p.id))return false;
    return lookup(7)->family==FAMILY::TURKIC&&
        lookup(9)->family==FAMILY::MONGOLIC&&
        !valid({9,7,1,EDGE::DESCENT})&&
        !valid({9,7,99,EDGE::CONTACT});
}
static_assert(fixture());
// Links are bibliography metadata only; no network operations.
// Source resolution is structural, not automatic verification of scholarly claims.
// Other proposed corridor links require evidence; absence is not disproof.
}
