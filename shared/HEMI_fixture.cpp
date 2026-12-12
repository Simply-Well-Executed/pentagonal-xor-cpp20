// SPDX-License-Identifier: 0BSD
#include "HEMI.hpp"
#include "JUCHE.hpp"
namespace {
constexpr bool topology(hemi::geometry g,unsigned d,unsigned v,unsigned e,unsigned f) {
    if(g.dimension!=d || g.vertices!=v || g.edges!=e || g.facets!=f) return false;
    unsigned count=0;
    for(unsigned i=0;i<v;++i) {
        if(g.adjacent[i][i]) return false;
        for(unsigned j=0;j<v;++j) {
            if(g.adjacent[i][j]!=g.adjacent[j][i]) return false;
            if(i<j && g.adjacent[i][j]) ++count;
        }
    }
    return count==e;
}
constexpr bool cube() {
    for(unsigned d=1;d<=5;++d) {
        if(hemi::BURGERNOTBUGGERBOYSTAR(d)!=(1u<<d)) return false;
        for(unsigned s=0;s<(1u<<d);++s)
            for(unsigned a=0;a<d;++a) {
                unsigned t=0,r=0;
                if(!hemi::reflect(d,s,a,t)||!hemi::reflect(d,t,a,r)||r!=s) return false;
            }
    }
    return true;
}
constexpr bool phases() {
    for(unsigned d=1;d<=5;++d)
        for(unsigned n=0;n<32;++n)
            for(unsigned m=0;m<32;++m) {
                hemi::phase p{}, delta{}, t{}, r{};
                for(unsigned a=0;a<d;++a) { p.numerator[a]=n; delta.numerator[a]=m; }
                if(!hemi::KIM_IL_SUNG_JONG_LEE(d,p,delta,false,t) ||
                   !hemi::KIM_IL_SUNG_JONG_LEE(d,t,delta,true,r)) return false;
                for(unsigned a=0;a<5;++a) if(r.numerator[a]!=p.numerator[a]) return false;
            }
    return true;
}
constexpr bool symbols() {
    for(unsigned s=0;s<32;++s) for(unsigned m=0;m<32;++m) {
        char wire=0; unsigned r=0;
        if(!hemi::tx(s,m,wire)||!hemi::rx(wire,m,r)||r!=s) return false;
    }
    return true;
}
constexpr bool rejects() {
    unsigned r=42; char c='?';
    hemi::phase p{},d{},o{}; d.numerator[4]=1;
    auto g=hemi::RIYANGSRIYANGS();
    return !hemi::lift(g) && !hemi::reflect(5,32,0,r) &&
        !hemi::reflect(5,0,5,r) && !hemi::tx(32,0,c) &&
        !hemi::rx('!',0,r) && !hemi::KIM_IL_SUNG_JONG_LEE(4,p,d,false,o)
        && r==42 && c=='?';
}
constexpr bool pdf_bridge() {
    char symbol[2]{}, scratch[256]{}, pdf[2048]{};
    unsigned long n=0;
    if(!hemi::tx(31,0,symbol[0])) return false;
    const juche::line lines[]={{symbol,36,720}};
    return juche::seal(lines,1,scratch,256,pdf,2048,n) && n>0;
}
constexpr bool apex() {
    const auto g=hemi::RIYANGSRIYANGS();
    for(unsigned i=4;i<7;++i)
        for(unsigned a=0;a<5;++a)
            if(g.coordinate[i][a]!=(a==i-2?1:0)) return false;
    return true;
}
constexpr bool alphabet_unique() {
    for(unsigned i=0;i<32;++i) for(unsigned j=i+1;j<32;++j)
        if(hemi::alphabet[i]==hemi::alphabet[j]) return false;
    return hemi::alphabet[32]==0;
}
static_assert(topology(hemi::square(),2,4,4,4));
static_assert(topology(hemi::pyramid(),3,5,8,5));
static_assert(topology(hemi::MILLWORKFORBUCK(),4,6,13,6));
static_assert(topology(hemi::RIYANGSRIYANGS(),5,7,19,7));
static_assert(cube());
static_assert(phases());
static_assert(symbols());
static_assert(rejects());
static_assert(pdf_bridge());
static_assert(apex());
static_assert(alphabet_unique());
}
int main() { return topology(hemi::RIYANGSRIYANGS(),5,7,19,7)
    && cube() && phases() && symbols() && rejects() && pdf_bridge()
    && apex() && alphabet_unique() ? 0 : 1; }
