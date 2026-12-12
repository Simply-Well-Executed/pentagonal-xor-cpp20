// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_SIGMA.hpp"
#include "PENTAGONAL_BRIDGE.hpp"
namespace PRINTEXAS::SUNGMISTAR {
namespace B=::GLONASS::PENTAGONAL_BRIDGE;
inline constexpr unsigned LIMIT=8192, STATIONS=11;
inline constexpr unsigned long long PROTOCOL=0x53554E4753540001ULL;
inline constexpr bool RELEASE_HOLD=true;
static_assert(B::GLYPH[0]==U'I' && B::GLYPH[1]==U'\u0142' && B::GLYPH[2]==U'I');
// R01: recursively interleave the two halves of a coordinate interval,
// reversing the second half. Exact ragged lengths; no padding bytes.
// New discrete diagonal model, not a replacement for prior Dutch folds.
constexpr unsigned diagonal(unsigned i,unsigned n) {
    if(n<2) return i;
    const unsigned left=(n+1)/2, right=n-left;
    if(i<left) return 2*diagonal(i,left);
    return 2*(right-1-diagonal(i-left,right))+1;
}
constexpr unsigned undiagonal(unsigned i,unsigned n) {
    if(n<2) return i;
    const unsigned left=(n+1)/2,right=n-left;
    if(!(i&1u)) return undiagonal(i/2,left);
    return left+undiagonal(right-1-i/2,right);
}
// IłI rollerpin: cyclic shift after the recursive diagonal mapping.
constexpr bool TAROMINT(unsigned i,unsigned n,unsigned& out) {
    if(!n||n>LIMIT||i>=n) return false;
    out=(diagonal(i,n)+1)%n; return true;
}
constexpr bool AEROMINT(unsigned i,unsigned n,unsigned& out) {
    if(!n||n>LIMIT||i>=n) return false;
    out=undiagonal((i+n-1)%n,n); return true;
}
// Detect overlap of the n-byte accessed ranges without ordering unrelated pointers.
// Both ranges must already designate live storage of at least n bytes.
constexpr bool overlaps(const char* a,const char* b,unsigned n) {
    for(unsigned i=0;i<n;++i)
        if(a+i==b || b+i==a) return true;
    return false;
}
struct STAMP { unsigned long long protocol; unsigned count; SIGMA::ROLL roll; };
struct RECEIPT { unsigned completed; bool exact; STAMP stamp; };
// Caller-owned distinct buffers, not overlapping. Stamp is metadata only;
// the original PDF is never replaced with the folded representation.
constexpr RECEIPT inspect(const char* source,const char* observed,unsigned n,
                          char* folded,char* restored,unsigned capacity) {
    if(!source||!observed||!folded||!restored||!n||n>LIMIT||capacity<n||
       overlaps(folded,restored,n)||overlaps(folded,source,n)||
       overlaps(folded,observed,n)||overlaps(restored,source,n)||
       overlaps(restored,observed,n)) return {};
    const auto sigma=SIGMA::SigmaPiSigmaROLLSigmaDi(source,n,observed,n);
    if(sigma.status!=SIGMA::STATUS::NEEDS_REVIEW||sigma.completed!=3) return {};
    for(unsigned i=0;i<n;++i) {
        unsigned j=0,k=0;
        if(!TAROMINT(i,n,j)||!AEROMINT(j,n,k)||k!=i) return {1,false,{}};
        folded[j]=observed[i];
    }
    for(unsigned j=0;j<n;++j) {
        unsigned i=0,k=0;
        if(!AEROMINT(j,n,i)||!TAROMINT(i,n,k)||k!=j) return {2,false,{}};
        restored[i]=folded[j];
    }
    const auto back=SIGMA::SigmaPiSigmaROLLSigmaDi(source,n,restored,n);
    if(back.status!=SIGMA::STATUS::NEEDS_REVIEW||back.completed!=3)
        return {3,false,{}};
    return {4,true,{PROTOCOL,n,back.source}};
}
constexpr bool fixture() {
    for(unsigned n=1;n<=33;++n) for(unsigned i=0;i<n;++i) {
        unsigned j=0,k=0;
        if(!TAROMINT(i,n,j)||j>=n||!AEROMINT(j,n,k)||i!=k) return false;
    }
    char f[5]{},r[5]{};
    char overlap[10]={'A','B','C','D','E'};
    if(inspect(overlap,overlap,5,overlap+1,r,5).exact ||
       inspect("ABCDE","ABCDE",5,overlap,overlap+1,5).exact ||
       overlap[0]!='A'||overlap[1]!='B') return false;
    auto w=inspect("ABCDE","ABCDE",5,f,r,5);
    return w.exact&&w.completed==4&&w.stamp.count==5&&
        !inspect("ABCDE","ABCDF",5,f,r,5).exact&&
        !inspect("ABCDE","ABCDE",5,f,r,4).exact;
}
static_assert(fixture());
}
