// SPDX-License-Identifier: 0BSD
#pragma once
// GOLD/ROUTE/1: experimental symbolic adapters, not replacements for
// maintained geometric DUTCH_FOLD or CHECKER. Formal power series over Z.
namespace BOOLEANSTAR::CALCI::GOLD {
using U=unsigned long long;
enum class Op:unsigned {fold,dutch,checker};
enum class Status:unsigned {invalid,hold,exact};
struct Route {Op steps[5]{};unsigned depth{},rank{};};
constexpr unsigned power3(unsigned n) noexcept {unsigned p=1;while(n--)p*=3;return p;}
constexpr bool route(unsigned depth,unsigned rank,Route& out) noexcept {
    if(!depth||depth>5||rank>=power3(depth))return false;
    Route r{};r.depth=depth;r.rank=rank;
    for(unsigned i=depth;i;--i){r.steps[i-1]=static_cast<Op>(rank%3);rank/=3;}
    out=r;return true;
}
struct Term {U exponent{};int multiplicity{};};
struct Ledger {Term terms[128]{};unsigned count{};};
struct Metrics {U comparisons{},writes{},cancellations{},merges{},peak_terms{};};
constexpr bool insert(Ledger& l,Term t,Metrics& m) noexcept {
    if(!t.exponent||!t.multiplicity)return false;
    unsigned i=0;
    for(;i<l.count;++i){++m.comparisons;if(l.terms[i].exponent>=t.exponent)break;}
    if(i<l.count&&l.terms[i].exponent==t.exponent){
        int old=l.terms[i].multiplicity;
        if((old<0)!=(t.multiplicity<0)){
            unsigned a=unsigned(old<0?-old:old),b=unsigned(t.multiplicity<0?-t.multiplicity:t.multiplicity);
            m.cancellations+=a<b?a:b;
        }
        int sum=old+t.multiplicity;
        if(sum){l.terms[i].multiplicity=sum;++m.writes;}
        else{for(unsigned j=i+1;j<l.count;++j){l.terms[j-1]=l.terms[j];++m.writes;}--l.count;}
        return true;
    }
    if(l.count>=128)return false;
    for(unsigned j=l.count;j>i;--j){l.terms[j]=l.terms[j-1];++m.writes;}
    l.terms[i]=t;++l.count;++m.writes;
    if(l.count>m.peak_terms)m.peak_terms=l.count;
    return true;
}
constexpr bool same(const Ledger& a,const Ledger& b) noexcept {
    if(a.count!=b.count)return false;
    for(unsigned i=0;i<a.count;++i)
        if(a.terms[i].exponent!=b.terms[i].exponent||a.terms[i].multiplicity!=b.terms[i].multiplicity)return false;
    return true;
}
// Each route level is a stable partition of current ledger indices,
// followed by pair/triple reduction. Every operand is consumed exactly once.
constexpr unsigned order(Op op,unsigned n,unsigned k) noexcept {
    if(op==Op::fold)return k;
    if(op==Op::checker){
        unsigned evens=(n+1)/2;
        return k<evens?2*k:2*(k-evens)+1;
    }
    // Dutch adapter: three residue lanes in order 0,1,2.
    for(unsigned r=0;r<3;++r){
        unsigned len=n>r?(n-1-r)/3+1:0;
        if(k<len)return r+3*k;k-=len;
    }
    return n;
}
struct Receipt {Ledger canonical{};Metrics metrics{};Route route_id{};unsigned remaining{};};
constexpr Status run(const U* weights,unsigned n,Route r,Receipt& out) noexcept {
    Route expected{};
    if(!weights||!n||n>64||!route(r.depth,r.rank,expected))return Status::invalid;
    for(unsigned i=0;i<r.depth;++i)if(r.steps[i]!=expected.steps[i])return Status::invalid;
    Ledger bank[64]{};Metrics m{};
    for(unsigned i=0;i<n;++i){
        if(!weights[i]||weights[i]>~U(0)/2)return Status::hold;
        if(!insert(bank[i],{weights[i],-1},m)||!insert(bank[i],{2*weights[i],1},m))return Status::hold;
    }
    unsigned count=n;
    for(unsigned level=0;level<r.depth;++level){
        Ledger next[64]{};unsigned dest=0;unsigned group=r.steps[level]==Op::dutch?3:2;
        for(unsigned k=0;k<count;){
            unsigned members=0;
            for(;members<group&&k<count;++members,++k){
                unsigned src=order(r.steps[level],count,k);
                if(src>=count)return Status::invalid;
                for(unsigned t=0;t<bank[src].count;++t)
                    if(!insert(next[dest],bank[src].terms[t],m))return Status::hold;
            }
            m.merges+=members-1;++dest;
        }
        for(unsigned i=0;i<dest;++i)bank[i]=next[i];
        count=dest;
    }
    // Canonical readout is separate from the selected route depth.
    Ledger final{};
    for(unsigned i=0;i<count;++i)
        for(unsigned j=0;j<bank[i].count;++j)
            if(!insert(final,bank[i].terms[j],m))return Status::hold;
    out={final,m,r,count};return Status::exact;
}
struct Coefficient {U value{};Status status{Status::hold};};
// Only admit a single geometric quotient (1-x^top)/(1-x^base).
constexpr Coefficient extract(const Ledger& l,U target) noexcept {
    if(l.count!=2||l.terms[0].multiplicity!=-1||l.terms[1].multiplicity!=1)return {};
    U base=l.terms[0].exponent,top=l.terms[1].exponent;
    if(!base||top<=base||top%base)return {};
    return {target<top&&target%base==0?1ULL:0ULL,Status::exact};
}
}
