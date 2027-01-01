// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_UNICORN_PENTIBIT_FRAME.hpp"
#include "GLONASS_MEMORYGON_UNIFIED.hpp"
namespace GLONASS::UNICORN::DURABLE_PREFIX {
namespace F=PENTIBIT_FRAME;
using U=F::U;
inline constexpr unsigned PAGE=4096,HEADER=64,SIZE=HEADER+PAGE+8,SLOTS=4;
struct ID {U writer{},generation{},route{},base{},next{},sequence{},transaction{};};
struct RECORD {unsigned char bytes[SIZE]{};};
struct STATE {U revision{},sequence{},transaction{};F::H::PAGE page{};};
constexpr bool valid(ID i) noexcept {
 return i.writer&&i.generation&&i.route&&i.base&&i.next>i.base&&i.sequence&&i.transaction;
}
// CRC64-ECMA, accidental corruption detection only; not authentication.
constexpr U crc(const unsigned char* p,unsigned n) noexcept {
 U c=0;for(unsigned i=0;i<n;++i){c^=U(p[i])<<56;
 for(unsigned b=0;b<8;++b)c=(c<<1)^((c>>63)?0x42F0E1EBA9EA3693ULL:0);}
 return c;
}
constexpr bool encode(ID i,const F::H::PAGE& p,RECORD& out) noexcept {
 if(!valid(i))return false;
 RECORD r{};r.bytes[0]='W';r.bytes[1]='A';r.bytes[2]='L';r.bytes[3]=1;
 U fields[7]={i.writer,i.generation,i.route,i.base,i.next,i.sequence,i.transaction};
 for(unsigned j=0;j<7;++j)F::put(r.bytes+8+8*j,fields[j],8);
 for(unsigned j=0;j<F::H::WORDS;++j)F::put(r.bytes+HEADER+8*j,p.word[j],8);
 F::put(r.bytes+HEADER+PAGE,crc(r.bytes,HEADER+PAGE),8);out=r;return true;
}
constexpr bool decode(const RECORD& r,ID& id,F::H::PAGE& page) noexcept {
 const auto* p=r.bytes;
 if(p[0]!='W'||p[1]!='A'||p[2]!='L'||p[3]!=1||F::get(p+4,4)||
 F::get(p+HEADER+PAGE,8)!=crc(p,HEADER+PAGE))return false;
 ID i{F::get(p+8,8),F::get(p+16,8),F::get(p+24,8),F::get(p+32,8),
 F::get(p+40,8),F::get(p+48,8),F::get(p+56,8)};
 if(!valid(i))return false;
 F::H::PAGE q{};for(unsigned j=0;j<F::H::WORDS;++j)q.word[j]=F::get(p+HEADER+8*j,8);
 id=i;page=q;return true;
}
constexpr bool equal(const RECORD& a,const RECORD& b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;
}
struct CUSTODY {U writer{},generation{},route{};};
constexpr bool follows(CUSTODY c,const STATE& s,ID i) noexcept {
 return valid(i)&&i.writer==c.writer&&i.generation==c.generation&&i.route==c.route&&
 i.base==s.revision&&s.sequence!=~U{0}&&i.sequence==s.sequence+1&&i.transaction>s.transaction;
}
// Deterministic storage model: pending vs flushed records. No real OS flush.
// Full record may survive before acknowledgment; outcome then indeterminate
// until recovery. Never skip a corrupt record to accept a later one.
class STORE {
 RECORD stable_[SLOTS]{},pending_{};unsigned count_{},slot_{};bool written_{};
public:
 bool write(unsigned slot,const RECORD& r) noexcept {
  if(written_||slot!=count_||slot>=SLOTS)return false;
  pending_=r;slot_=slot;written_=true;return true;
 }
 bool flush() noexcept {
  if(!written_||slot_!=count_)return false;
  stable_[count_++]=pending_;written_=false;return true;
 }
 bool read(unsigned slot,RECORD& out) const noexcept {
  if(slot>=count_)return false;out=stable_[slot];return true;
 }
 unsigned count() const noexcept{return count_;}
 void interrupt() noexcept {written_=false;}
 // Fault injection only: corrupt a durable byte without recomputing CRC.
 bool tear(unsigned slot,unsigned byte) noexcept {
  if(slot>=count_||byte>=SIZE)return false;stable_[slot].bytes[byte]^=1;return true;
 }
};
enum class RESULT:unsigned {ACKNOWLEDGED,REJECTED,RECOVERY_REQUIRED};
enum class CUT:unsigned {NONE,AFTER_WRITE,AFTER_FLUSH,AFTER_READBACK};
struct REPORT {STATE state{};unsigned prefix{};bool invalid_tail{};};
inline bool recover(const STORE& disk,CUSTODY c,const STATE& baseline,REPORT& out) noexcept {
 if(!c.writer||!c.generation||!c.route||!baseline.revision)return false;
 REPORT r{};r.state=baseline;
 for(unsigned n=0;n<disk.count();++n){
  RECORD rec{};ID i{};F::H::PAGE p{};
  if(!disk.read(n,rec)||!decode(rec,i,p)||!follows(c,r.state,i)){
   r.invalid_tail=true;break;
  }
  r.state={i.next,i.sequence,i.transaction,p};++r.prefix;
 }
 out=r;return true;
}
// Exclusive writer is a caller contract, not an OS lock. Acknowledgment only
// after write/flush/exact readback; ambiguous results require recovery.
inline RESULT append(STORE& disk,CUSTODY c,const STATE& baseline,STATE& live,
 ID i,const F::H::PAGE& page,CUT cut) noexcept {
 if(static_cast<unsigned>(cut)>3)return RESULT::REJECTED;
 REPORT prior{};
 if(!recover(disk,c,baseline,prior)||prior.invalid_tail||
 prior.state.revision!=live.revision||prior.state.sequence!=live.sequence||
 prior.state.transaction!=live.transaction||!F::H::equal(prior.state.page,live.page)||
 !follows(c,live,i))return RESULT::REJECTED;
 RECORD rec{},check{};unsigned slot=disk.count();
 if(!encode(i,page,rec)||!disk.write(slot,rec))return RESULT::REJECTED;
 if(cut==CUT::AFTER_WRITE){disk.interrupt();return RESULT::RECOVERY_REQUIRED;}
 if(!disk.flush()||cut==CUT::AFTER_FLUSH)return RESULT::RECOVERY_REQUIRED;
 if(!disk.read(slot,check)||!equal(rec,check)||cut==CUT::AFTER_READBACK)
 return RESULT::RECOVERY_REQUIRED;
 live={i.next,i.sequence,i.transaction,page};return RESULT::ACKNOWLEDGED;
}
inline bool regression() noexcept {
 const unsigned char vector[9]={'1','2','3','4','5','6','7','8','9'};
 if(crc(vector,9)!=0x6C40DF5F0B497347ULL)return false;
 CUSTODY c{1,2,9};STATE baseline{1,0,0,{}},live=baseline;
 F::H::PAGE p{};p.word[0]=7;ID i{1,2,9,1,2,1,11};
 STORE disk;REPORT r{};
 if(append(disk,c,baseline,live,i,p,CUT::AFTER_WRITE)!=RESULT::RECOVERY_REQUIRED||
 !recover(disk,c,baseline,r)||r.prefix||live.revision!=1)return false;
 if(append(disk,c,baseline,live,i,p,CUT::AFTER_FLUSH)!=RESULT::RECOVERY_REQUIRED||
 !recover(disk,c,baseline,r)||r.prefix!=1||r.state.revision!=2||live.revision!=1)return false;
 if(append(disk,c,baseline,live,i,p,CUT::NONE)!=RESULT::REJECTED)return false;
 live=r.state;i.base=2;i.next=3;i.sequence=2;i.transaction=12;p.word[0]=8;
 if(append(disk,c,baseline,live,i,p,CUT::AFTER_READBACK)!=RESULT::RECOVERY_REQUIRED||
 !recover(disk,c,baseline,r)||r.prefix!=2||r.state.page.word[0]!=8)return false;
 live=r.state;i.base=3;i.next=4;i.sequence=3;i.transaction=13;p.word[0]=9;
 if(append(disk,c,baseline,live,i,p,CUT::NONE)!=RESULT::ACKNOWLEDGED||
 live.revision!=4||!disk.tear(1,HEADER)||!recover(disk,c,baseline,r)||
 !r.invalid_tail||r.prefix!=1||r.state.page.word[0]!=7)return false;
 return append(disk,c,baseline,live,i,p,CUT::NONE)==RESULT::REJECTED&&live.revision==4;
}
inline constexpr bool NATIVE_QUALIFIED=false,OS_DURABILITY=false,
 AUTHENTICATED=false,EXCLUSIVE_OS_LOCK=false,RELEASE_HOLD=true;
}
