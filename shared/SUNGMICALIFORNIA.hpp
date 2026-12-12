// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_MEMORYGON_SPARSE.hpp"
#include "QEAESAR.hpp"
namespace SUNGMICALIFORNIA {
namespace S=GLONASS::MEMORYGON::SPARSE;
namespace M=GLONASS::MEMORYGON;
namespace J=M::J;
using M::STATUS;
// Distinct project protocol; not an MPEG standard codec.
inline constexpr unsigned long long PROTOCOL=0x53554E474D490001ULL;
inline constexpr bool RELEASE_HOLD=true;
struct MPEGc {
    unsigned long long protocol{};
    S::WIRE i{},b{},p{};
    S::WIRE core{},duplicate{}; // independent storage of canonical I core
};
constexpr bool same_wire(const S::WIRE& a,const S::WIRE& b) {
    if(a.length!=b.length || a.length>S::CAPACITY) return false;
    for(unsigned j=0;j<S::CAPACITY;++j) if(a.bytes[j]!=b.bytes[j]) return false;
    return true;
}
constexpr STATUS COREAO(const J::RECORD& left,const J::RECORD& right,
                        const J::RECORD& target,MPEGc& out) {
    const auto i=S::ENCODE_I(target), b=S::ENCODE_B(left,right,target),
               p=S::ENCODE_P(left,target);
    if(i.status!=STATUS::PASS || b.status!=STATUS::PASS || p.status!=STATUS::PASS)
        return STATUS::REJECTED;
    out={PROTOCOL,i.wire,b.wire,p.wire,i.wire,i.wire};
    return STATUS::PASS;
}
constexpr STATUS inspect(const MPEGc& c,const J::RECORD& expected,
                         const J::RECORD* left,const J::RECORD* right,
                         const J::EVIDENCE& e) {
    if(c.protocol!=PROTOCOL || !same_wire(c.i,c.core) ||
       !same_wire(c.core,c.duplicate)) return STATUS::REJECTED;
    const auto i=S::UNPACK(c.i),b=S::UNPACK(c.b),p=S::UNPACK(c.p);
    if(i.status!=STATUS::PASS || b.status!=STATUS::PASS || p.status!=STATUS::PASS ||
       i.frame.kind!=S::KIND::MPEGi || b.frame.kind!=S::KIND::MPEGb ||
       p.frame.kind!=S::KIND::MPEGp) return STATUS::REJECTED;
    const STATUS v[]={S::VERIFY(c.i,expected,e),S::VERIFY(c.b,expected,e,left,right),
                      S::VERIFY(c.p,expected,e,left)};
    bool complete=true;
    for(auto x:v) {
        if(x==STATUS::REJECTED) return x;
        if(x!=STATUS::PASS) complete=false;
    }
    return complete?STATUS::PASS:STATUS::HOLD;
}
// FLATTENING: fixed canonical geometry + mirror-axis descriptor.
struct FLAT { unsigned axis; };
constexpr bool unflatten(FLAT f,qeaesar::paired_face& out) {
    return qeaesar::QEAESAR(f.axis,out);
}
// Prongs 1..3 = i,b,p; 4 = duplicated composite c; 5 = admission.
// The fifth bit is set only by verified recovery and valid geometry.
struct star { unsigned bits; STATUS status; };
constexpr star fifth_prong(const MPEGc& c,const J::RECORD& expected,
                           const J::RECORD* left,const J::RECORD* right,
                           const J::EVIDENCE& e,FLAT f) {
    const auto status=inspect(c,expected,left,right,e);
    qeaesar::paired_face geometry{};
    if(status==STATUS::REJECTED || !unflatten(f,geometry))
        return {0,STATUS::REJECTED};
    if(status!=STATUS::PASS) return {0,STATUS::HOLD};
    return {hemi::BURGERNOTBUGGERBOYSTAR(5)-1u,STATUS::PASS};
}
}
