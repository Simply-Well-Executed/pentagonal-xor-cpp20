// SPDX-License-Identifier: 0BSD
#pragma once
#include "HEMI.hpp"
#include "QAEASER.hpp"
namespace qeaesar {
// Spectacle-inspired paired surfaces, not an optical prescription or ray model.
// The complete 5D cell is RIYANGSRIYANGS; its proper facets are 4D.
struct paired_face {
    hemi::geometry canonical;
    hemi::geometry mirrored;
    unsigned axis;
};
constexpr bool QEAESAR(unsigned axis,paired_face& out) {
    if(axis>=5) return false;
    const auto g=hemi::RIYANGSRIYANGS();
    auto m=g;
    // Reflect across coordinate zero; preserve vertex identity and adjacency.
    for(unsigned i=0;i<g.vertices;++i)
        m.coordinate[i][axis]=-g.coordinate[i][axis];
    out={g,m,axis}; return true;
}
// A matched correction uses the same involution on the selected axis.
// Phase/bit routing is separate from geometric coordinates.
constexpr bool correction(const paired_face& p,qaeaser::fold& out) {
    return qaeaser::XX(5,p.axis,out);
}
constexpr bool witness(unsigned axis) {
    paired_face p{};
    if(!QEAESAR(axis,p)) return false;
    if(p.canonical.dimension!=5 || p.canonical.vertices!=7 ||
       p.canonical.edges!=19 || p.canonical.facets!=7) return false;
    for(unsigned i=0;i<7;++i) {
        for(unsigned j=0;j<5;++j) {
            const int v=p.mirrored.coordinate[i][j];
            if(v!=(j==axis?-p.canonical.coordinate[i][j]:p.canonical.coordinate[i][j])) return false;
            if((j==axis?-v:v)!=p.canonical.coordinate[i][j]) return false;
        }
        for(unsigned j=0;j<7;++j)
            if(p.canonical.adjacent[i][j]!=p.mirrored.adjacent[i][j]) return false;
    }
    qaeaser::fold f{}, route[2]{}, composed{};
    if(!correction(p,f)) return false;
    route[0]=f; route[1]=f;
    if(!qaeaser::QUANTUM_QAEASER(5,route,2,composed)) return false;
    for(unsigned i=0;i<5;++i)
        if(composed.source[i]!=i || composed.negative[i] || composed.offset[i]!=0) return false;
    return true;
}
static_assert(witness(0));
static_assert(witness(1));
static_assert(witness(2));
static_assert(witness(3));
static_assert(witness(4));
}
