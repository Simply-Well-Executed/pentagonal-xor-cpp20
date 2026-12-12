// SPDX-License-Identifier: 0BSD
#include "../shared/SODIUM_5D.hpp"
namespace S=SODIUM_5D;
constexpr S::GRID diagonal{{1,2,3,4,5,6,7,8,9,4,5,6,7,8,9,1,2,3,7,8,9,1,2,3,4,5,6,
9,3,5,2,4,1,8,6,7,6,1,7,5,3,8,2,9,4,8,4,2,6,9,7,5,3,1,
2,9,8,3,1,4,6,7,5,3,7,1,8,6,5,9,4,2,5,6,4,9,7,2,3,1,8}};
constexpr bool witness(const S::GRID& g,const S::GRID& clues,S::RULES rules){
    if(!S::valid(g,rules))return false;
    for(unsigned i=0;i<81;++i)
        if(!g.cell[i]||(clues.cell[i]&&g.cell[i]!=clues.cell[i]))return false;
    return true;
}
constexpr bool same(const S::GRID& a,const S::GRID& b){
    for(unsigned i=0;i<81;++i)if(a.cell[i]!=b.cell[i])return false;
    return true;
}
constexpr bool ledger(const S::RESULT& r,unsigned budget){
    unsigned sum=0;for(unsigned v:r.phase_visits)sum+=v;
    return sum==r.visited&&r.visited<=budget;
}
static_assert(S::valid(diagonal,{true}));
int main(){
    for(unsigned m=0;m<512;++m)
        if(!S::C::equal(S::density(m),S::C::div({static_cast<long long>(S::count(m)),1,true},{9,1,true})))return 1;
    auto g=diagonal;
    for(unsigned i=0;i<81;i+=10)g.cell[i]=0;
    const auto original=g;
    auto r=S::solve(g,{true},1000);
    if(r.state!=S::STATE::SAPPHIRE||r.solutions!=1||r.exhausted||
        !witness(r.first,g,{true})||!same(r.first,diagonal)||!same(g,original)||!ledger(r,1000))return 2;
    for(unsigned n:r.phase_visits)if(!n)return 3;
    r=S::solve(g,{true},0);
    if(r.state!=S::STATE::HOLD||!r.exhausted||r.visited||!same(g,original))return 4;
    S::GRID ordinary{{5,3,0,0,7,0,0,0,0,6,0,0,1,9,5,0,0,0,0,9,8,0,0,0,0,6,0,
    8,0,0,0,6,0,0,0,3,4,0,0,8,0,3,0,0,1,7,0,0,0,2,0,0,0,6,
    0,6,0,0,0,0,2,8,0,0,0,0,4,1,9,0,0,5,0,0,0,0,8,0,0,7,9}};
    r=S::solve(ordinary,{},100000);
    if(r.state!=S::STATE::SAPPHIRE||!witness(r.first,ordinary,{})||!ledger(r,100000))return 5;
    // Remove two digit identities from a solved grid. Swapping them yields
    // a second valid completion, including both diagonals.
    auto multi=diagonal;
    for(auto& v:multi.cell)if(v==1||v==2)v=0;
    r=S::solve(multi,{true},10000);
    if(r.state!=S::STATE::MULTIPLE||r.solutions!=2||!witness(r.first,multi,{true})||!ledger(r,10000))return 6;
    bool topaz=false;
    for(unsigned budget=1;budget<r.visited;++budget){
        const auto t=S::solve(multi,{true},budget);
        if(!ledger(t,budget)||t.state==S::STATE::SAPPHIRE)return 7;
        if(t.state==S::STATE::TOPAZ){topaz=witness(t.first,multi,{true});break;}
    }
    if(!topaz)return 8;
    S::GRID impossible{};
    for(unsigned i=0;i<8;++i)impossible.cell[i]=i+1;
    impossible.cell[17]=9;
    if(!S::valid(impossible,{}))return 9;
    r=S::solve(impossible,{},100);
    if(r.state!=S::STATE::UNSAT||r.solutions||r.exhausted)return 10;
    impossible.cell[8]=1;
    if(S::solve(impossible,{},100).state!=S::STATE::INVALID)return 11;
    return 0;
}
