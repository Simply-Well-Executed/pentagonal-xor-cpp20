// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY_MEMBERSHIP_R06.hpp"
#include "../GLONASS_UNICORN_HAODA.hpp"
namespace SWE::sociology::VARIANCE_EYE {
namespace M=membership_r06;
namespace H=GLONASS::UNICORN::HAODA;
using U=unsigned long long;
static_assert(sizeof(U)==8);
enum class Evidence:unsigned {unknown,yes,no};
enum class Entitlement:unsigned {unresolved,not_member,restricted,not_barred_by_article19};
struct Article19 final {Evidence member{},arrears_threshold{},exception{};};
constexpr bool valid(Evidence e) noexcept {return e<=Evidence::no;}
constexpr Entitlement entitlement(Article19 a) noexcept {
    if(!valid(a.member)||!valid(a.arrears_threshold)||!valid(a.exception))
        return Entitlement::unresolved;
    if(a.member==Evidence::no)return Entitlement::not_member;
    if(a.member!=Evidence::yes)return Entitlement::unresolved;
    if(a.arrears_threshold==Evidence::no||a.exception==Evidence::yes)
        return Entitlement::not_barred_by_article19;
    if(a.arrears_threshold==Evidence::yes&&a.exception==Evidence::no)
        return Entitlement::restricted;
    return Entitlement::unresolved;
}
// Article 91 assistance is a separately witnessed edge; not an input to entitlement.
struct Assistance91 final {unsigned organ{},agency{},subject{},instrument{},effective_date{};};
constexpr bool structural(Assistance91 a) noexcept {
    return a.organ&&a.agency&&a.subject&&a.instrument&&a.effective_date;
}
static_assert(entitlement({Evidence::yes,Evidence::yes,Evidence::no})==Entitlement::restricted);
static_assert(entitlement({Evidence::yes,Evidence::yes,Evidence::yes})==Entitlement::not_barred_by_article19);
static_assert(entitlement({Evidence::yes,Evidence::unknown,Evidence::no})==Entitlement::unresolved);
static_assert(entitlement({Evidence::yes,Evidence::no,Evidence::unknown})==Entitlement::not_barred_by_article19);
static_assert(entitlement({Evidence::unknown,Evidence::no,Evidence::yes})==Entitlement::unresolved);
static_assert(entitlement({Evidence::no,Evidence::yes,Evidence::yes})==Entitlement::not_member);
static_assert(!structural({1,2,3,0,20261216}));

// HYPERNOVA x3: three exact variance witnesses for the same binary coding.
// YES=1, NO=0. Abstentions and non-voting preserved outside numeric sample.
// No invented 114-axis roster or inference of pressure from dispersion.
struct Rational final {U numerator{},denominator{};};
constexpr bool same(Rational a,Rational b) noexcept {
    // Internal bounds: denominator <=193^2, numerator <=193^2.
    return a.denominator&&b.denominator&&a.numerator<=37249u&&b.numerator<=37249u&&
        a.denominator<=37249u&&b.denominator<=37249u&&
        a.numerator*b.denominator==b.numerator*a.denominator;
}
struct Witness final {Rational moments{},pairs{},centered{},complement{};unsigned yes{},no{},abstain{},non_voting{};bool valid{};};
constexpr bool expressed(char v) noexcept {return v=='Y'||v=='N';}
template<unsigned N>
constexpr Witness hypernova(const M::Ballot (&r)[N]) noexcept {
    static_assert(N>=1u&&N<=193u);
    Witness w{};U sum=0,square=0,n=0;
    // HYPERNOVA 1: moments, E(X^2)-E(X)^2.
    for(unsigned i=0;i<N;++i){
        switch(r[i].vote){
        case 'Y':++w.yes;++n;++sum;++square;break;
        case 'N':++w.no;++n;break;
        case 'A':++w.abstain;break;
        case 'X':++w.non_voting;break;
        default:return {};
        }
    }
    if(!n)return w;
    w.moments={n*square-sum*sum,n*n};
    // HYPERNOVA 2: sum squared differences over unordered expressed pairs / n^2.
    U pairs=0;
    for(unsigned i=0;i<N;++i)if(expressed(r[i].vote))
        for(unsigned j=0;j<i;++j)if(expressed(r[j].vote)&&r[i].vote!=r[j].vote)++pairs;
    w.pairs={pairs,n*n};
    // HYPERNOVA 3: directly sum squared scaled deviations and complement.
    U center=0,reverse=0;
    for(unsigned i=0;i<N;++i)if(expressed(r[i].vote)){
        const U d=r[i].vote=='Y'?n-sum:sum;
        const U complement_sum=n-sum;
        const U e=r[i].vote=='N'?n-complement_sum:complement_sum;
        center+=d*d;reverse+=e*e;
    }
    // Each centered numerator is divisible by n for binary population data.
    if(center%n||reverse%n)return w;
    w.centered={center/n,n*n};w.complement={reverse/n,n*n};
    w.valid=same(w.moments,w.pairs)&&same(w.pairs,w.centered)&&same(w.centered,w.complement);
    return w;
}
// HAODA existing reversible page compare/inflate; preserve all four states.
// Local positional encoding, identity remains in the immutable named roster.
// Page metadata binds count; parity alone is not authentication.
constexpr U code(char v) noexcept {return v=='Y'?1u:v=='N'?2u:v=='A'?3u:v=='X'?4u:0u;}
template<unsigned N>
constexpr bool haoda(const M::Ballot (&r)[N]) noexcept {
    static_assert(N>=1u&&N<=193u);
    H::PAGE original{},opposite{},readback{},restored{};
    original.word[0]=N;opposite.word[0]=N;
    for(unsigned i=0;i<N;++i){
        const U v=code(r[i].vote);if(!v)return false;
        original.word[i+1]=v;opposite.word[i+1]=v==1u?2u:v==2u?1u:v;
    }
    H::DIFF forward{},back{};
    const H::ID a{91,1},b{91,2},c{91,3};
    return H::compare(a,b,original,opposite,forward)&&
        H::inflate(a,b,original,forward,readback)&&H::equal(readback,opposite)&&
        H::compare(b,c,readback,original,back)&&
        H::inflate(b,c,readback,back,restored)&&H::equal(restored,original);
}
constexpr M::Ballot balanced[]={{"A",'Y'},{"B",'N'},{"C",'A'},{"D",'X'}};
constexpr M::Ballot same_votes[]={{"A",'Y'},{"B",'Y'}};
constexpr M::Ballot empty[]={{"A",'A'},{"B",'X'}};
constexpr M::Ballot bad[]={{"A",'?'}};
static_assert(hypernova(balanced).valid&&same(hypernova(balanced).moments,{1,4}));
static_assert(hypernova(same_votes).valid&&same(hypernova(same_votes).moments,{0,1}));
static_assert(!hypernova(empty).valid&&!hypernova(bad).valid);
// Real corpus pairwise loop and HAODA roundtrip run in dedicated native fixture.
inline constexpr bool PROJECTION_AUTHORIZED=false,NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
