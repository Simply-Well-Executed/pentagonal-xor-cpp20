// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_SIDECHANNEL.hpp"
#include "GLONASS_RADIANT_OCTAPLEX.hpp"
namespace GLONASS::RADIANT::SMURF {
namespace SC=::GLONASS::SIDECHANNEL;
using U=SC::U;
inline constexpr U MAX_TICK=4096;
// Bounded independent additive oracle, not a native raster worker.
// SC01 retains its original full unsigned logical-time domain.
constexpr bool add(U a,U b,U& out) noexcept {
 if(b>~U{0}-a)return false;
 out=a+b;return true;
}
template<unsigned K> constexpr bool differences(const SC::ARRAY_ABC<K>& a,U t,U (&out)[K]) noexcept {
 static_assert(K>=1&&K<=256);
 if(t>MAX_TICK)return false;
 U staged[K]{};
 for(unsigned i=0;i<K;++i){
  U v=a.C[i],d=U(a.A[i])+a.B[i],dd=2ULL*a.A[i];
  for(U n=0;n<t;++n){
   if(!add(v,d,v))return false;
   if(n+1<t&&!add(d,dd,d))return false;
  }
  staged[i]=v;
 }
 for(unsigned i=0;i<K;++i)out[i]=staged[i];
 return true;
}
struct Identity {U source{},record{},generation{},tick{};};
constexpr bool valid(Identity id) noexcept {
 return id.source&&id.record&&id.generation&&id.tick<=MAX_TICK;
}
template<unsigned K> struct Report {
 Identity id{};U value[K]{};
};
// Four distinct caller-owned observations plus independent recomputation.
// Equality does not prove independent execution or authenticated custody.
template<unsigned K> constexpr bool reconcile(const SC::ARRAY_ABC<K>& coefficients,Identity id,
 const U (&x1)[K],const U (&by1)[K],const U (&x2)[K],const U (&by2)[K],Report<K>& out) noexcept {
 static_assert(K>=1&&K<=256);
 if(!valid(id)||&x1==&by1||&x1==&x2||&x1==&by2||
 &by1==&x2||&by1==&by2||&x2==&by2)return false;
 U oracle[K]{},horner[K]{};
 if(!differences(coefficients,id.tick,oracle)||!SC::quadratic(coefficients,id.tick,horner))return false;
 Report<K> v{};v.id=id;
 for(unsigned i=0;i<K;++i){
  if(oracle[i]!=horner[i]||x1[i]!=oracle[i]||by1[i]!=oracle[i]||
     x2[i]!=oracle[i]||by2[i]!=oracle[i])return false;
  v.value[i]=oracle[i];
 }
 out=v;return true;
}
// Diagnostic only. No CLEAN or MAIN state mutation; no native dispatch.
inline constexpr bool NATIVE_QUALIFIED=false,COMMON_MODE_INDEPENDENCE=false,
 AUTHENTICATED=false,PUBLICATION_AUTHORIZED=false,RELEASE_HOLD=true;
}
