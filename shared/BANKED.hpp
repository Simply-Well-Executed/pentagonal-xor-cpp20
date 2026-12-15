// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::ORTICULA::BANKED {
using U=unsigned long long;
inline constexpr U MIN=1,MAX=4096;
inline constexpr U METADATA_HEADER=56,METADATA_MEMBER=272;
inline constexpr U PAYLOAD_HEADER=48,PAYLOAD_MEMBER=80;
constexpr bool valid(U n) noexcept{return n>=MIN&&n<=MAX;}
struct EXTENT {U metadata{},manifest{},combined{};};
constexpr bool measure(U n,EXTENT& out) noexcept {
 if(!valid(n))return false;
 const U m=METADATA_HEADER+METADATA_MEMBER*n;
 const U p=PAYLOAD_HEADER+PAYLOAD_MEMBER*n;
 out={m,p,m+p};return true;
}
template<unsigned N> struct CAPACITY {
 static_assert(N<MAX);
 static constexpr U MEMBERS=U(N)+1;
 static constexpr U METADATA=METADATA_HEADER+METADATA_MEMBER*MEMBERS;
 static constexpr U MANIFEST=PAYLOAD_HEADER+PAYLOAD_MEMBER*MEMBERS;
 static constexpr U COMBINED=METADATA+MANIFEST;
};
static_assert(CAPACITY<0>::COMBINED==456);
static_assert(CAPACITY<4095>::METADATA==1114168);
static_assert(CAPACITY<4095>::MANIFEST==327728);
static_assert(CAPACITY<4095>::COMBINED==1441896);
constexpr bool boundary() noexcept {
 EXTENT e{1,2,3};
 if(measure(0,e)||measure(MAX+1,e)||measure(~U(0),e)||
 e.metadata!=1||e.manifest!=2||e.combined!=3)return false;
 return measure(MAX,e)&&e.combined==CAPACITY<4095>::COMBINED;
}
static_assert(boundary());
// Computational capacity, not physical spine thickness or raw payload size.
inline constexpr bool RELEASE_HOLD=true;
}
