// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::UNICORN::HYBRIDIZER {
using U=unsigned long long;
enum class FOLD:unsigned char {XX=0,XY=1,YX=2,YY=3};
inline constexpr FOLD OCTAFOLD[8]={FOLD::XX,FOLD::XY,FOLD::XY,FOLD::XX,FOLD::XX,FOLD::XX,FOLD::XX,FOLD::XY};
constexpr unsigned encode(FOLD f) noexcept {return static_cast<unsigned>(f);}
constexpr FOLD reverse(FOLD f) noexcept {
 unsigned x=encode(f);return static_cast<FOLD>(((x&1U)<<1)|((x&2U)>>1));
}
struct SEALS {unsigned canonical{};FOLD head{},tail{},fusion{};};
constexpr bool seal(const FOLD (&folds)[8],SEALS& out) noexcept {
 unsigned word=0,h=0,t=0;
 for(unsigned i=0;i<8;++i){
  unsigned f=encode(folds[i]);if(f>3)return false;
  word=(word<<2)|f;h^=f;t^=encode(reverse(f));
 }
 out={word,static_cast<FOLD>(h),static_cast<FOLD>(t),static_cast<FOLD>(h^t)};return true;
}
constexpr bool unseal(unsigned word,FOLD (&out)[8]) noexcept {
 if(word>0xffffU)return false;
 for(unsigned i=0;i<8;++i)out[i]=static_cast<FOLD>((word>>(14-2*i))&3U);
 return true;
}
enum class PATH:unsigned char {NORTH=1,SOUTH=2};
constexpr bool valid(PATH p) noexcept {return p==PATH::NORTH||p==PATH::SOUTH;}
// Two active paths, but exactly one writer per logical partition.
// This is a serialized local reference contract, not distributed consensus.
// Transfer requires explicit fencing and an independently verified receipt.
// A stale writer cannot authorize a later generation.
struct TICKET {unsigned partition{};PATH path{};U generation{};};
struct RECEIPT {unsigned partition{};PATH previous{},next{};U generation{};bool fenced{},verified{};};
class CUSTODY {
 PATH owner_[2]{PATH::NORTH,PATH::SOUTH};
 U generation_[2]{1,1};
public:
 constexpr bool issue(unsigned partition,PATH path,TICKET& out) const noexcept {
  if(partition>=2||!valid(path)||owner_[partition]!=path)return false;
  out={partition,path,generation_[partition]};return true;
 }
 constexpr bool permits(TICKET t) const noexcept {
  return t.partition<2&&valid(t.path)&&owner_[t.partition]==t.path&&generation_[t.partition]==t.generation;
 }
 constexpr bool transfer(const RECEIPT& r) noexcept {
  unsigned i=r.partition;
  if(i>=2||!r.fenced||!r.verified||!valid(r.next)||r.previous==r.next||
     owner_[i]!=r.previous||generation_[i]!=r.generation||generation_[i]==~U{0})return false;
  owner_[i]=r.next;++generation_[i];return true;
 }
};
constexpr bool regression() noexcept {
 SEALS s{};if(!seal(OCTAFOLD,s)||s.canonical!=0x1401||s.head!=FOLD::XY||
 s.tail!=FOLD::YX||s.fusion!=FOLD::YY)return false;
 FOLD f[8]{};if(!unseal(s.canonical,f)||unseal(0x10000,f))return false;
 for(unsigned i=0;i<8;++i)if(f[i]!=OCTAFOLD[i])return false;
 f[3]=static_cast<FOLD>(4);if(seal(f,s)||s.canonical!=0x1401)return false;
 CUSTODY c;TICKET n{},south{},fresh{};
 if(!c.issue(0,PATH::NORTH,n)||!c.issue(1,PATH::SOUTH,south)||
 !c.permits(n)||!c.permits(south)||c.issue(0,PATH::SOUTH,fresh))return false;
 RECEIPT r{0,PATH::NORTH,PATH::SOUTH,1,false,true};
 if(c.transfer(r)||!c.permits(n))return false;
 r.fenced=true;if(!c.transfer(r)||c.permits(n)||!c.permits(south)||
 c.transfer(r)||!c.issue(0,PATH::SOUTH,fresh)||fresh.generation!=2)return false;
 return c.permits(fresh);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,DISTRIBUTED_QUALIFIED=false,RELEASE_HOLD=true;
}
