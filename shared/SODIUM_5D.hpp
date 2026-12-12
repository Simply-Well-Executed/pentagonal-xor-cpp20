// SPDX-License-Identifier: 0BSD
#pragma once
#include "../include/SUPERMATHALONGA.hpp"
namespace SODIUM_5D {
namespace C=::BOOLEANSTAR::CALCI;
inline constexpr bool RELEASE_HOLD=true;
enum class FACE:unsigned { CELL=1,ROW,COLUMN,BOX,DIAGONAL };
enum class STATE { INVALID,UNSAT,HOLD,TOPAZ,MULTIPLE,SAPPHIRE };
struct GRID { unsigned cell[81]{}; };
struct RULES { bool diagonal=false; };
constexpr unsigned box(unsigned i){return (i/27)*3+(i%9)/3;}
constexpr bool peer(unsigned i,unsigned j,RULES r){
    if(i==j)return false;
    return i/9==j/9||i%9==j%9||box(i)==box(j)||
        (r.diagonal&&((i/9==i%9&&j/9==j%9)||
                      (i/9+i%9==8&&j/9+j%9==8)));
}
constexpr bool valid(const GRID& g,RULES r){
    for(unsigned i=0;i<81;++i){
        if(g.cell[i]>9)return false;
        if(g.cell[i])for(unsigned j=0;j<i;++j)
            if(g.cell[i]==g.cell[j]&&peer(i,j,r))return false;
    }
    return true;
}
constexpr unsigned mask(const GRID& g,unsigned i,RULES r){
    if(i>=81||g.cell[i]>9)return 0;
    if(g.cell[i])return 1u<<(g.cell[i]-1);
    unsigned m=511;
    for(unsigned j=0;j<81;++j)
        if(g.cell[j]&&g.cell[j]<=9&&peer(i,j,r))m&=~(1u<<(g.cell[j]-1));
    return m;
}
constexpr unsigned count(unsigned m){
    unsigned n=0;for(unsigned k=0;k<9;++k)n+=(m>>k)&1u;return n;
}
constexpr C::Q density(unsigned m){return C::div({static_cast<long long>(count(m)),1,true},{9,1,true});}
struct RESULT {
    STATE state=STATE::HOLD;
    GRID first{};
    unsigned solutions{},visited{};
    bool exhausted=false;
    unsigned phase_visits[5]{};
};
// PHAESAR phases rotate candidate traversal, never alter canonical digits.
// One bounded DFS; stop after two witnesses. No uniqueness claim on timeout.
constexpr void search(GRID& g,RULES rules,unsigned budget,unsigned depth,RESULT& out){
    if(out.solutions>=2||out.exhausted)return;
    if(out.visited>=budget){out.exhausted=true;return;}
    ++out.visited;
    const unsigned phase=depth%5;
    ++out.phase_visits[phase];
    unsigned best=81,bits=0,least=10;
    for(unsigned i=0;i<81;++i)if(!g.cell[i]){
        const unsigned m=mask(g,i,rules),n=count(m);
        if(!n)return;
        if(n<least){best=i;bits=m;least=n;}
    }
    if(best==81){
        if(!valid(g,rules))return;
        if(!out.solutions)out.first=g;
        ++out.solutions;return;
    }
    for(unsigned k=0;k<9;++k){
        const unsigned d=(k+phase)%9;
        if(!(bits&(1u<<d)))continue;
        g.cell[best]=d+1;
        search(g,rules,budget,depth+1,out);
        g.cell[best]=0;
        if(out.exhausted||out.solutions>=2)return;
    }
}
constexpr RESULT solve(const GRID& source,RULES rules,unsigned budget){
    RESULT out{};
    if(!valid(source,rules)){out.state=STATE::INVALID;return out;}
    GRID work=source;search(work,rules,budget,0,out);
    if(out.solutions>=2)out.state=STATE::MULTIPLE;
    else if(out.exhausted)out.state=out.solutions?STATE::TOPAZ:STATE::HOLD;
    else out.state=out.solutions?STATE::SAPPHIRE:STATE::UNSAT;
    return out;
}
constexpr bool fixture(){
    GRID g{{5,3,4,6,7,8,9,1,2,6,7,2,1,9,5,3,4,8,1,9,8,3,4,2,5,6,7,
        8,5,9,7,6,1,4,2,3,4,2,6,8,5,3,7,9,1,7,1,3,9,2,4,8,5,6,
        9,6,1,5,3,7,2,8,4,2,8,7,4,1,9,6,3,5,3,4,5,2,8,6,1,7,9}};
    g.cell[0]=0;
    if(!C::equal(density(mask(g,0,{})),{1,9,true}))return false;
    const auto a=solve(g,{},10);
    if(a.state!=STATE::SAPPHIRE||a.first.cell[0]!=5||g.cell[0])return false;
    if(solve(g,{true},10).state!=STATE::INVALID)return false;
    if(solve(g,{},0).state!=STATE::HOLD)return false;
    g.cell[0]=3;
    return solve(g,{},10).state==STATE::INVALID;
}
static_assert(fixture());
// Four tetrahedral constraint faces plus optional fifth diagonal family.
// SAPPHIRE means unique solution in this bounded model, not native qualification.
// QAEASER/QEASER integration remains a separate station.
}
