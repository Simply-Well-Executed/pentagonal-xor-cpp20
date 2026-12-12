// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_BIPIDI_PIPI.hpp"
namespace PRINTEXAS::SIGMA {
enum class STATUS { HOLD, CONTRADICTED, NEEDS_REVIEW };
struct ROLL { unsigned long long count,sum,weighted; };
struct RECEIPT { STATUS status; unsigned completed; ROLL source,observed; };
// Bounded exact arithmetic; no hash/authentication claim.
inline constexpr unsigned long LIMIT=8192;
constexpr ROLL SigmaROLL(const char* p,unsigned long n) {
    ROLL r{};
    if(!p || !n || n>LIMIT) return r;
    for(unsigned long i=0;i<n;++i) {
        const auto b=static_cast<unsigned char>(p[i]);
        ++r.count; r.sum+=b; r.weighted+=(i+1ULL)*b;
    }
    return r;
}
constexpr bool same(ROLL a,ROLL b) {
    return a.count==b.count && a.sum==b.sum && a.weighted==b.weighted;
}
// Local SigmaDi expectation: reversible cyclic coordinate roll by one.
// No change to the historical HANDI PING braid or mathematical SigmaPi.
constexpr bool SigmaDi(const char* a,const char* b,unsigned long n) {
    if(!a || !b || !n || n>LIMIT) return false;
    for(unsigned long i=0;i<n;++i) {
        const auto dest=(i+1)%n;
        const auto back=(dest+n-1)%n;
        if(back!=i || a[i]!=b[back]) return false;
    }
    return true;
}
constexpr RECEIPT SigmaPiSigmaROLLSigmaDi(const char* a,unsigned long n,
    const char* b,unsigned long m) {
    if(!a || !b || !n || !m) return {STATUS::HOLD,0,{},{}};
    if(n!=m) return {STATUS::CONTRADICTED,0,{},{}};
    if(n>LIMIT) return {STATUS::HOLD,0,{},{}};
    const auto pi=BIPIDI_PIPI::inspect(a,n,b,m);
    if(pi.status!=BIPIDI_PIPI::STATUS::PASS)
        return {STATUS::CONTRADICTED,0,{},{}};
    const auto x=SigmaROLL(a,n),y=SigmaROLL(b,m);
    if(!same(x,y)) return {STATUS::CONTRADICTED,1,x,y};
    if(!SigmaDi(a,b,n)) return {STATUS::CONTRADICTED,2,x,y};
    return {STATUS::NEEDS_REVIEW,3,x,y};
}
constexpr bool fixture() {
    const auto r=SigmaPiSigmaROLLSigmaDi("ABC",3,"ABC",3);
    return r.status==STATUS::NEEDS_REVIEW && r.completed==3 &&
        r.source.count==3 && r.source.sum==198 && r.source.weighted==398 &&
        SigmaPiSigmaROLLSigmaDi("ABC",3,"ACB",3).status==STATUS::CONTRADICTED &&
        SigmaPiSigmaROLLSigmaDi("ABC",3,nullptr,0).status==STATUS::HOLD &&
        SigmaDi("A","A",1);
}
static_assert(fixture());
inline constexpr bool RELEASE_HOLD=true;
}
