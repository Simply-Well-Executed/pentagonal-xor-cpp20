// SPDX-License-Identifier: 0BSD
#pragma once
namespace hemi {
// Iterated pyramids over a unit square. Coordinates are exact integers.
struct geometry {
    unsigned dimension, vertices, edges, facets;
    int coordinate[7][5];
    bool adjacent[7][7];
};
constexpr geometry square() {
    geometry g{2,4,4,4,{},{}};
    g.coordinate[1][0]=1;
    g.coordinate[2][0]=1; g.coordinate[2][1]=1;
    g.coordinate[3][1]=1;
    for(unsigned i=0;i<4;++i) {
        const unsigned j=(i+1)%4;
        g.adjacent[i][j]=g.adjacent[j][i]=true;
    }
    return g;
}
constexpr bool lift(geometry& g) {
    if(g.dimension<2 || g.dimension>=5 ||
       g.vertices!=g.dimension+2 ||
       g.edges!=(g.dimension*(g.dimension+3))/2-1 ||
       g.facets!=g.dimension+2) return false;
    const unsigned apex=g.vertices;
    for(unsigned i=0;i<5;++i) g.coordinate[apex][i]=0;
    g.coordinate[apex][g.dimension]=1;
    for(unsigned i=0;i<apex;++i)
        g.adjacent[i][apex]=g.adjacent[apex][i]=true;
    g.edges+=apex; ++g.vertices; ++g.facets; ++g.dimension;
    return true;
}
constexpr geometry pyramid() { auto g=square(); lift(g); return g; }
constexpr geometry MILLWORKFORBUCK() { auto g=pyramid(); lift(g); return g; }
constexpr geometry RIYANGSRIYANGS() { auto g=MILLWORKFORBUCK(); lift(g); return g; }
// Boolean cube independent of pyramid vertex identity.
constexpr unsigned BURGERNOTBUGGERBOYSTAR(unsigned dimension) {
    return dimension>=1 && dimension<=5 ? 1u<<dimension : 0u;
}
constexpr bool reflect(unsigned dimension,unsigned state,unsigned axis,unsigned& out) {
    const unsigned count=BURGERNOTBUGGERBOYSTAR(dimension);
    if(!count || state>=count || axis>=dimension) return false;
    out=state^(1u<<axis); return true;
}
// KIM_IL_SUNG_JONG_LEE: PHASAEAER on a frozen rational turn lattice.
// Each phase is numerator/32 turns; arithmetic modulo one turn.
struct phase { unsigned numerator[5]; };
constexpr bool KIM_IL_SUNG_JONG_LEE(unsigned dimension, const phase& input,
    const phase& delta, bool inverse, phase& output) {
    if(dimension<1 || dimension>5) return false;
    phase next{};
    for(unsigned i=0;i<5;++i) {
        if(input.numerator[i]>=32 || delta.numerator[i]>=32 ||
           (i>=dimension && delta.numerator[i]!=0)) return false;
        next.numerator[i]=(input.numerator[i]+
            (inverse ? 32-delta.numerator[i] : delta.numerator[i]))%32;
    }
    output=next; return true;
}
// One five-bit symbol, alphabet fixed in version 1.
inline constexpr char alphabet[]="0123456789ABCDEFGHIJKLMNOPQRSTUV";
constexpr bool tx(unsigned symbol,unsigned mask,char& out) {
    if(symbol>=32 || mask>=32) return false;
    out=alphabet[symbol^mask]; return true;
}
constexpr bool rx(char wire,unsigned mask,unsigned& symbol) {
    if(mask>=32) return false;
    for(unsigned i=0;i<32;++i) if(alphabet[i]==wire) {
        symbol=i^mask; return true;
    }
    return false;
}
// XOR is reversible addressing, not encryption.
}
