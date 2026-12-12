// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_05.hpp"
// SILVERTHREAD DYNASTIC ORB9D: caller-selected display routes, not ethnicity,
// genetic ancestry, historical borders, or a geographic classification oracle.
namespace GLONASS::DYNASTIC_ORB {
namespace R=::DAVINCI::REACTOR;
enum class REGION : unsigned { UNKNOWN, EUROPE, MIDDLE_EAST_SUBSAHARAN_AFRICA, ASIA };
enum class EVIDENCE : unsigned { UNKNOWN, PROPOSED, VERIFIED, CONTRADICTED };
enum class RELATION : unsigned { PARENT, MARRIAGE, HALF_SIBLING };
constexpr REGION region(unsigned slot) noexcept {
    if(slot>=1&&slot<=7)return REGION::EUROPE;
    if(slot==8)return REGION::MIDDLE_EAST_SUBSAHARAN_AFRICA;
    if(slot==9||slot==10)return REGION::ASIA;
    return REGION::UNKNOWN;
}
// Nine channels: longitude/latitude in millionths of a degree, radial
// display layer, year, generation, house ID, person ID, source ID, evidence.
// Geographic coordinates describe a selected historical place, not a person.
struct NODE {
    R::I longitude{},latitude{},layer{},year{},generation{},house{},person{},source{};
    EVIDENCE evidence=EVIDENCE::UNKNOWN;
    unsigned slot{};
    bool location_known=false;
};
constexpr bool valid(const NODE& n) noexcept {
    return region(n.slot)!=REGION::UNKNOWN && n.person>0 && n.source>0 &&
        n.house>=0 && n.layer>=0 && n.generation>=0 &&
        n.longitude>=-180000000 && n.longitude<=180000000 &&
        n.latitude>=-90000000 && n.latitude<=90000000 &&
        (n.location_known || (!n.longitude&&!n.latitude)) &&
        unsigned(n.evidence)<=unsigned(EVIDENCE::CONTRADICTED) &&
        R::BOUNDED(n.layer)&&R::BOUNDED(n.year)&&R::BOUNDED(n.generation)&&
        R::BOUNDED(n.house)&&R::BOUNDED(n.person)&&R::BOUNDED(n.source);
}
constexpr R::JEWEL channels(const NODE& n) noexcept {
    return {{n.longitude,n.latitude,n.layer,n.year,n.generation,n.house,
             n.person,n.source,static_cast<R::I>(n.evidence)}};
}
// Reuse the existing exact midpoint/residual ORB; preserve metadata outside
// the projection and never infer a relationship from shared geography.
struct PAIR {
    NODE first{},second{};
    R::ORB orb{};
    bool valid=false;
};
constexpr PAIR pair(const NODE& a,const NODE& b) noexcept {
    if(!valid(a)||!valid(b)||a.person==b.person)return {};
    const auto j=channels(a),k=channels(b);
    R::LONGA l{};
    for(unsigned i=0;i<9;++i)l.axis[i]=k.axis[i];
    const auto o=R::MAKE_ORB(static_cast<R::U>(a.person),static_cast<R::U>(b.person),j,l);
    return {a,b,o,R::VALID(o)};
}
constexpr bool verify(const PAIR& p) noexcept {
    if(!p.valid||!valid(p.first)||!valid(p.second)||!R::VALID(p.orb)||
       p.orb.jewel_id!=static_cast<R::U>(p.first.person)||
       p.orb.longa_id!=static_cast<R::U>(p.second.person))return false;
    const auto h=R::UNFOLD(p.orb.prime);
    const auto a=channels(p.first),b=channels(p.second);
    if(!h.valid)return false;
    for(unsigned i=0;i<9;++i)
        if(h.jewel.axis[i]!=a.axis[i]||h.longa.axis[i]!=b.axis[i])return false;
    return true;
}
struct EDGE { R::I from{},to{},source{}; RELATION relation{}; EVIDENCE evidence{}; };
// Fixed-capacity C++20 template; no allocation or network acquisition.
// Each edge is a claim, never a transitive ancestry inference.
template<unsigned N,unsigned M> struct GRID {
    static_assert(N>0&&N<=1024&&M>0&&M<=4096);
    NODE nodes[N]{};
    EDGE edges[M]{};
    unsigned count{},links{};
    constexpr bool add(const NODE& n) noexcept {
        if(count>=N||!valid(n))return false;
        for(unsigned i=0;i<count;++i)if(nodes[i].person==n.person)return false;
        nodes[count++]=n;return true;
    }
    constexpr bool connect(const EDGE& e) noexcept {
        if(count>N||links>=M||e.from==e.to||e.source<=0||!R::BOUNDED(e.source)||
           unsigned(e.relation)>unsigned(RELATION::HALF_SIBLING)||
           unsigned(e.evidence)>unsigned(EVIDENCE::CONTRADICTED))return false;
        bool a=false,b=false;
        for(unsigned i=0;i<count;++i){a|=nodes[i].person==e.from;b|=nodes[i].person==e.to;}
        if(!a||!b)return false;
        for(unsigned i=0;i<links;++i){
            const auto& x=edges[i];
            if(x.from==e.from&&x.to==e.to&&x.source==e.source&&
               x.relation==e.relation&&x.evidence==e.evidence)return false;
        }
        edges[links++]=e;return true;
    }
};
inline constexpr bool RELEASE_HOLD=true;
}
