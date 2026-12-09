// SPDX-License-Identifier: 0BSD
#pragma once
// Exact integer coefficients (rational denominator 1). Experimental bounded
// subset-sum and 3-SAT comparison, not a polynomial-time NP solver.
namespace BOOLEANSTAR::CALCI::Complexity {
using U=unsigned long long;
enum class Status:unsigned {invalid,hold,complete};
struct Metrics {U additions{},multiplications{},tests{},bit_add_upper{},bit_mul_upper{},peak_cells{};};
constexpr unsigned bits(U a) noexcept {unsigned n=1;while(a>>=1)++n;return n;}
constexpr bool plus(U a,U b,U& c,Metrics& m) noexcept {
    if(b>~U(0)-a)return false;
    ++m.additions;m.bit_add_upper+=1+(bits(a)>bits(b)?bits(a):bits(b));c=a+b;return true;
}
constexpr bool times(U a,U b,U& c,Metrics& m) noexcept {
    if(a&&b>~U(0)/a)return false;
    ++m.multiplications;m.bit_mul_upper+=U(bits(a))*bits(b);c=a*b;return true;
}
struct Result {U count{};Metrics metrics{};};
template<unsigned Cap=256> constexpr Status coefficient(const unsigned* a,unsigned n,unsigned target,Result& out) noexcept {
    static_assert(Cap>0);
    if(!a||!n||n>32||target>=Cap)return Status::invalid;
    U bank[32][Cap]{};unsigned degree[32]{};Metrics m{};m.peak_cells=U(33)*Cap;
    for(unsigned i=0;i<n;++i){
        bank[i][0]=1;if(a[i]<=target){++bank[i][a[i]];degree[i]=a[i];}
    }
    unsigned count=n;
    while(count>1){
        unsigned next=0;
        for(unsigned i=0;i<count;i+=2){
            if(i+1==count){for(unsigned j=0;j<=target;++j)bank[next][j]=bank[i][j];degree[next++]=degree[i];continue;}
            U scratch[Cap]{};
            for(unsigned j=0;j<=degree[i];++j)
            for(unsigned k=0;k<=degree[i+1]&&k<=target-j;++k){
                ++m.tests;if(!bank[i][j]||!bank[i+1][k])continue;
                U p=0;if(!times(bank[i][j],bank[i+1][k],p,m)||!plus(scratch[j+k],p,scratch[j+k],m))return Status::hold;
            }
            const unsigned d=degree[i]>target-degree[i+1]?target:degree[i]+degree[i+1];
            for(unsigned j=0;j<=target;++j)bank[next][j]=scratch[j];degree[next++]=d;
        }
        count=next;
    }
    out={bank[0][target],m};return Status::complete;
}
constexpr Status exhaustive(const unsigned* a,unsigned n,unsigned target,Result& out) noexcept {
    if(!a||!n||n>24)return Status::invalid;
    Metrics m{};m.peak_cells=2;U hits=0;
    for(U mask=0;mask<(U(1)<<n);++mask){
        U sum=0;for(unsigned i=0;i<n;++i){++m.tests;if((mask>>i)&1)if(!plus(sum,a[i],sum,m))return Status::hold;}
        ++m.tests;if(sum==target&&!plus(hits,1,hits,m))return Status::hold;
    }
    out={hits,m};return Status::complete;
}
// Signed literals use 1-based variable IDs; 0 is invalid.
struct Clause {int lit[3]{};};
constexpr bool valid(const Clause* c,unsigned n,unsigned vars) noexcept {
    if(!c||!n||!vars||vars>20)return false;
    for(unsigned j=0;j<n;++j)for(int l:c[j].lit)if(!l||l>int(vars)||l< -int(vars))return false;
    return true;
}
constexpr bool literal(int l,U mask) noexcept {
    unsigned i=unsigned(l<0?-l:l)-1;return (((mask>>i)&1)!=0)==(l>0);
}
// Balanced conjunction of independent clause predicates for each assignment.
constexpr Status sat_fold(const Clause* c,unsigned n,unsigned vars,Result& out) noexcept {
    if(!valid(c,n,vars)||n>32)return Status::invalid;
    Metrics m{};m.peak_cells=32;U hits=0;
    for(U mask=0;mask<(U(1)<<vars);++mask){
        bool bank[32]{};
        for(unsigned j=0;j<n;++j){bool v=false;for(int l:c[j].lit){++m.tests;v|=literal(l,mask);}bank[j]=v;}
        unsigned k=n;while(k>1){unsigned w=0;for(unsigned i=0;i<k;i+=2){if(i+1<k){++m.tests;bank[w++]=bank[i]&&bank[i+1];}else bank[w++]=bank[i];}k=w;}
        if(bank[0]&&!plus(hits,1,hits,m))return Status::hold;
    }
    out={hits,m};return Status::complete;
}
// Independent clause evaluation uses signed literal lookup by division.
constexpr Status sat_reference(const Clause* c,unsigned n,unsigned vars,Result& out) noexcept {
    if(!valid(c,n,vars))return Status::invalid;
    Metrics m{};m.peak_cells=1;U hits=0;
    for(U assignment=0;assignment<(U(1)<<vars);++assignment){
        bool ok=true;
        for(unsigned j=0;j<n;++j){
            unsigned true_count=0;for(int l:c[j].lit){unsigned id=unsigned(l<0?-l:l);bool value=(assignment/(U(1)<<(id-1)))%2!=0;++m.tests;if(l>0?value:!value)++true_count;}
            if(!true_count){ok=false;break;}
        }
        if(ok&&!plus(hits,1,hits,m))return Status::hold;
    }
    out={hits,m};return Status::complete;
}
}
