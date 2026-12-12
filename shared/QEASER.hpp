// SPDX-License-Identifier: 0BSD
#pragma once
#include "SUNGMICALIFORNIA.hpp"
#include "JUCHE.hpp"
namespace qeaser {
namespace C=SUNGMICALIFORNIA;
using C::STATUS;
inline constexpr bool RELEASE_HOLD=true;
// Five ordered intermediate witnesses, followed by document serialization.
// Render canonical recovered record as readable hexadecimal, not arbitrary
// caller-supplied text. This is an audit document, not a general PDF decoder.
struct receipt { unsigned completed; unsigned long bytes; STATUS status; };
constexpr receipt QEASER(const C::MPEGc& c,const C::J::RECORD& expected,
    const C::J::RECORD* left,const C::J::RECORD* right,const C::J::EVIDENCE& e,
    C::FLAT flat,char* scratch,unsigned long scratch_cap,
    char* output,unsigned long output_cap) {
    const auto star=C::fifth_prong(c,expected,left,right,e,flat);
    if(star.status!=STATUS::PASS) return {0,0,star.status};
    // PHAESER1: verified independent recovery.
    const auto recovered=C::S::RECOVER(c.i);
    if(recovered.status!=STATUS::PASS) return {0,0,recovered.status};
    // PHAESER2: canonical byte representation.
    const auto raw=C::J::ENCODE(recovered.value);
    if(raw.status!=STATUS::PASS) return {1,0,raw.status};
    // PHAESER3: reconstruct paired geometry.
    qeaesar::paired_face pair{};
    if(!C::unflatten(flat,pair)) return {2,0,STATUS::REJECTED};
    // PHAESER4: compose mirror and corrective mirror.
    qaeaser::fold f{},q{};
    if(!qeaesar::correction(pair,f)) return {3,0,STATUS::REJECTED};
    const qaeaser::fold route[]={f,f};
    if(!qaeaser::QUANTUM_QAEASER(5,route,2,q))
        return {3,0,STATUS::REJECTED};
    for(unsigned i=0;i<5;++i)
        if(q.source[i]!=i || q.negative[i] || q.offset[i])
            return {3,0,STATUS::REJECTED};
    // PHAESER5: printable lossless representation of canonical bytes.
    constexpr char hex[]="0123456789ABCDEF";
    constexpr unsigned rows=(C::M::N+15)/16;
    char text[rows][49]{};
    juche::line lines[rows+2]{};
    lines[0]={"QEASER - SUNGMICALIFORNIA canonical record",36,750};
    lines[1]={"Hexadecimal bytes in canonical order",36,730};
    for(unsigned i=0;i<C::M::N;++i) {
        const unsigned r=i/16,k=(i%16)*3;
        const unsigned v=raw.bytes.data[i];
        text[r][k]=hex[v>>4]; text[r][k+1]=hex[v&15];
        text[r][k+2]=' ';
    }
    for(unsigned r=0;r<rows;++r) lines[r+2]={text[r],36,700-16*r};
    unsigned long written=0;
    if(!juche::seal(lines,rows+2,scratch,scratch_cap,output,output_cap,written))
        return {5,0,STATUS::REJECTED};
    return {5,written,STATUS::PASS};
}
}
