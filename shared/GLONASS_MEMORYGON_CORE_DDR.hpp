// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_J3W5LA.hpp"
// MEMORYGON CORE_DDR R01: original project-specific reversible reference model.
// No PostgreSQL, MPEG, biological or cryptographic implementation imported.
namespace GLONASS::MEMORYGON {
namespace J = GLONASS::J3W5LA;
using INDEXIDTAG=J::CUSTODY;
using BYTES=J::BYTES;
using STATUS=J::STATUS;
inline constexpr unsigned N=113;
inline constexpr unsigned STATIONS=11;
inline constexpr unsigned THRICE[STATIONS]={1,3,3,2,3,2,2,1,3,2,1};
inline constexpr J::U64 TRANSFORM_PROTOCOL=0x4D474F4E00000001ULL;
inline constexpr bool RELEASE_HOLD=true;
static_assert(J::SIZE==N);
enum class DDR : unsigned { DATUM=1, DATA=2, R_PRIME=3 };
constexpr unsigned DEPTH_SUM() noexcept {
 unsigned sum=0;for(unsigned d:THRICE)sum+=d;return sum;
}
static_assert(DEPTH_SUM()==23);
struct COORDINATES { unsigned source_at[N]{}; };
// Exact integer approximation to nearest golden section, frozen for R01.
// For n=2..113 this agrees with nearest n/phi; no floating point.
constexpr unsigned GOLDEN_LEFT(unsigned n) noexcept {
 return n>=2&&n<=N?(618u*n+500u)/1000u:0u;
}
constexpr COORDINATES CALCI() noexcept {
 COORDINATES m{};
 for(unsigned i=0;i<N;++i)m.source_at[i]=i<57?2*i:2*(i-57)+1;
 return m;
}
constexpr bool TELOMARE(const COORDINATES& m) noexcept {
 bool seen[N]{};
 for(unsigned i=0;i<N;++i){
  const unsigned p=m.source_at[i];
  if(p>=N||seen[p])return false;
  seen[p]=true;
 }
 return true;
}
// Fold a segment by reversing its right golden subsection, then recursively
// folding both children. Bounds checked even if called directly.
constexpr bool FOLD(COORDINATES& m,unsigned first,unsigned count,unsigned depth) noexcept {
 if(first>N||count>N-first||depth>3)return false;
 if(depth==0||count<2)return true;
 const unsigned left=GOLDEN_LEFT(count),right=count-left;
 if(left==0||right==0)return false;
 for(unsigned i=0;i<right/2;++i){
  const unsigned a=first+left+i,b=first+count-1-i;
  const unsigned t=m.source_at[a];m.source_at[a]=m.source_at[b];m.source_at[b]=t;
 }
 return FOLD(m,first,left,depth-1)&&FOLD(m,first+left,right,depth-1);
}
constexpr bool TORQUE_PRIME(COORDINATES& m,unsigned depth) noexcept {
 if(depth<1||depth>3)return false;
 COORDINATES next{};
 for(unsigned i=0;i<N;++i)next.source_at[(i+depth)%N]=m.source_at[i];
 m=next;return true;
}
struct MAP_RESULT { COORDINATES map{}; STATUS status{STATUS::REJECTED}; };
constexpr MAP_RESULT THRICE_MAP() noexcept {
 auto m=CALCI();if(!TELOMARE(m))return {};
 for(unsigned depth:THRICE){
  if(!FOLD(m,0,N,depth)||!TORQUE_PRIME(m,depth)||!TELOMARE(m))return {};
 }
 return {m,STATUS::PASS};
}
constexpr bool SAME_BYTES(const BYTES& a,const BYTES& b) noexcept {
 bool same=true;
 for(unsigned i=0;i<N;++i)if(a.data[i]!=b.data[i])same=false;
 return same;
}
constexpr bool SUCCESSOR(INDEXIDTAG core,INDEXIDTAG data) noexcept {
 return J::VALID(core)&&J::VALID(data)&&core.source==data.source
 &&core.protocol==data.protocol&&data.revision>core.revision;
}
// COREAO is the immutable external canonical reference in this adapter.
// Not a replacement for repository COREAO workflow or its 255 receipts.
struct FRAME {
 J::U64 transform_protocol{};
 INDEXIDTAG core{},target{};
 BYTES r_prime{};
};
struct FORWARD_RESULT { FRAME frame{}; STATUS status{STATUS::REJECTED}; };
constexpr FORWARD_RESULT FORWARD(const J::RECORD& core,const J::RECORD& data) noexcept {
 if(!SUCCESSOR(core.custody,data.custody))return {};
 const auto c=J::ENCODE(core),d=J::ENCODE(data);
 if(c.status!=STATUS::PASS||d.status!=STATUS::PASS)return {};
 const auto map=THRICE_MAP();if(map.status!=STATUS::PASS)return {};
 FRAME f{TRANSFORM_PROTOCOL,core.custody,data.custody,{}};
 for(unsigned i=0;i<N;++i){
  const unsigned p=map.map.source_at[i];
  f.r_prime.data[i]=static_cast<J::U8>(c.bytes.data[p]^d.bytes.data[p]);
 }
 return {f,STATUS::PASS};
}
struct RECOVERY { J::RECORD value{}; STATUS status{STATUS::REJECTED}; };
// Structural recovery alone is not authenticated or independent verification.
constexpr RECOVERY RECOVER_UNVERIFIED(const J::RECORD& core,const FRAME& f) noexcept {
 if(f.transform_protocol!=TRANSFORM_PROTOCOL||!J::SAME(core.custody,f.core)
 ||!SUCCESSOR(f.core,f.target))return {};
 const auto c=J::ENCODE(core);if(c.status!=STATUS::PASS)return {};
 const auto map=THRICE_MAP();if(map.status!=STATUS::PASS)return {};
 BYTES raw{};
 for(unsigned i=0;i<N;++i){
  const unsigned p=map.map.source_at[i];
  raw.data[p]=static_cast<J::U8>(f.r_prime.data[i]^c.bytes.data[p]);
 }
 const auto d=J::DECODE(raw);
 if(d.status!=STATUS::PASS||!J::SAME(d.value.custody,f.target))return {};
 const auto canonical=J::ENCODE(d.value);
 if(canonical.status!=STATUS::PASS||!SAME_BYTES(canonical.bytes,raw))return {};
 return {d.value,STATUS::PASS};
}
// CONVEX_MIRRORING: require externally supplied exact expected target.
// Known structural/content contradictions precede missing witness flags.
// Evidence flags remain external claims, not authenticated attestations.
constexpr STATUS VERIFY(const J::RECORD& core,const J::RECORD& expected,
                        const FRAME& f,const J::EVIDENCE& evidence) noexcept {
 if(!J::VALID(expected)||!J::SAME(expected.custody,f.target))return STATUS::REJECTED;
 const auto r=RECOVER_UNVERIFIED(core,f);
 if(r.status!=STATUS::PASS||!J::SAME(r.value,expected))return STATUS::REJECTED;
 return J::PENTAGONAL_XAND(evidence);
}
} // namespace GLONASS::MEMORYGON
