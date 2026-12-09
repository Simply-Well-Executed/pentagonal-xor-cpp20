// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOLEANSTAR_CALCI_THEORYMID_GOLD.hpp"
// Structured subset-sum preflight; no general SAT or rational oracle claim.
namespace BOOLEANSTAR::CALCI::THEORYMID::Preflight {
namespace I=Integrated;
namespace G=CALCI::GOLD;
using U=G::U;
enum class State:unsigned {hold,exact,unsat,invalid,contradicted};
enum class Source:unsigned {none,gcd,geometric,unit_binomial,enumeration};
struct Result {
    State state{State::hold};Source source{Source::none};U count{};
    U gcd_steps{},recognition_tests{},arithmetic_steps{},enumeration_nodes{};
    bool symbolic_attempted{},symbolic_complete{};I::Receipt symbolic{};
};
constexpr U gcd(U a,U b,U& steps) noexcept {
    while(b){U r=a%b;a=b;b=r;++steps;}return a;
}
constexpr bool binomial(unsigned n,unsigned k,U& out,Result& r) noexcept {
    if(k>n){out=0;return true;}
    if(k>n-k)k=n-k;
    U v=1;
    for(unsigned i=1;i<=k;++i){
        U a=U(n)-k+i,b=i,g=gcd(a,b,r.gcd_steps);
        a/=g;b/=g;g=gcd(v,b,r.gcd_steps);v/=g;b/=g;
        r.arithmetic_steps+=4;
        if(b!=1||(a&&v>~U(0)/a))return false;
        v*=a;++r.arithmetic_steps;
    }
    out=v;return true;
}
constexpr void finish(Result& r,U count,Source s) noexcept {
    r.count=count;r.source=s;r.state=count?State::exact:State::unsat;
}
inline Result subset(const U* weights,unsigned n,U target,Route route,Point p,bool allow_exhaustive=false) noexcept {
    Result r{};
    if(!weights||!n||!THEORYMID::valid(route)||!route.depth||!THEORYMID::valid(p)){
        r.state=State::invalid;return r;
    }
    if(n>64)return r;
    U divisor=0;unsigned zeros=0;bool unit=true;
    for(unsigned i=0;i<n;++i){
        ++r.recognition_tests;divisor=gcd(divisor,weights[i],r.gcd_steps);
        if(!weights[i])++zeros;
        if(weights[i]!=1)unit=false;
    }
    // Run symbolic schedule even for easy cases, to retain route evidence.
    r.symbolic_attempted=true;
    r.symbolic_complete=I::run(weights,n,route,p,r.symbolic)==G::Status::exact;
    if(divisor&&target%divisor){finish(r,0,Source::gcd);return r;}
    if(!divisor){
        if(target){finish(r,0,Source::gcd);return r;}
        if(n<64)finish(r,U(1)<<n,Source::gcd);
        return r;
    }
    if(r.symbolic_complete){
        auto c=G::extract(r.symbolic.canonical,target);
        if(c.status==G::Status::exact){finish(r,c.value,Source::geometric);return r;}
    }
    if(unit){
        U count=0;
        if(target>n){finish(r,0,Source::unit_binomial);return r;}
        if(binomial(n,unsigned(target),count,r))finish(r,count,Source::unit_binomial);
        return r;
    }
    // Bounded exhaustive fallback with target-limited sums, no overflow.
    if(!allow_exhaustive||n>24)return r;
    U hits=0;
    for(U mask=0;mask<(U(1)<<n);++mask){
        U remaining=target;bool valid=true;++r.enumeration_nodes;
        for(unsigned i=0;i<n;++i){
            ++r.recognition_tests;
            if((mask>>i)&1u){
                if(weights[i]>remaining){valid=false;break;}
                remaining-=weights[i];++r.arithmetic_steps;
            }
        }
        if(valid&&!remaining)++hits;
    }
    finish(r,hits,Source::enumeration);return r;
}
}
