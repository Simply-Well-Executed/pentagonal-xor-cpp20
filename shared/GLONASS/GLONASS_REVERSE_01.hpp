// SPDX-License-Identifier: 0BSD
#pragma once
#include "GLONASS_REVERSE_02.hpp"
#include "../JEWLIESTLONSTAR.hpp"
namespace DAVINCI::REACTOR::STATE_SAVE {
namespace M=::DAVINCI::REACTOR::MASKGASGASGAS;
using I=long long;
using U=unsigned long long;
enum class REASON { NONE, MISSING_ID, DOMAIN, CAPACITY, FORMAT, INTEGRITY,
 LINEAGE_MISMATCH, STALE_SERIAL, SERIAL_GAP, LOCK_REQUIRED, NATIVE_IO_NOT_IMPLEMENTED };
struct STATE {
 U lineage{},serial{},step{};
 M::SOURCE channels{};
 unsigned partition=8;
};
struct AUDIT {
 bool conjunction=true;
 bool complete=false;
 REASON reason=REASON::MISSING_ID;
 I left{},right{},cross{},whole{};
};
constexpr AUDIT VERIFY(const STATE& s) noexcept {
 AUDIT a{};
 if(!s.lineage||!s.serial){a.conjunction=false;return a;}
 if(s.partition<1||s.partition>8){a.reason=REASON::DOMAIN;a.conjunction=false;return a;}
 auto w=M::NORMALIZE(s.channels);
 if(!M::VERIFY(w,s.channels)){a.reason=REASON::DOMAIN;a.conjunction=false;return a;}
 I x[9]{};
 for(unsigned i=0;i<9;++i)x[i]=s.channels.channel[i].raw;
 auto d=::JEWLIESTLONSTAR::DORSEL(x);
 for(unsigned i=0;i<9;++i)for(unsigned j=i+1;j<9;++j){
  I q=x[i]-x[j];q*=q;
  if(j<s.partition)a.left+=q;
  else if(i>=s.partition)a.right+=q;
  else a.cross+=q;
 }
 a.whole=d.A;a.complete=true;
 a.conjunction=d.valid&&a.left+a.right+a.cross==d.A;
 a.reason=a.conjunction?REASON::NONE:REASON::INTEGRITY;return a;
}
// Canonical ASCII decimal records; fixed order, LF, no padding or raw structs.
struct FLAT { char bytes[2048]{}; unsigned size{}; bool valid=true; };
constexpr void PUT(FLAT& f,char c) noexcept {
 if(f.size>=2048){f.valid=false;return;}f.bytes[f.size++]=c;
}
constexpr void NUMBER(FLAT& f,U n) noexcept {
 char b[20]{};unsigned k=0;
 do{b[k++]=char('0'+n%10);n/=10;}while(n);
 while(k)PUT(f,b[--k]);PUT(f,'\n');
}
constexpr void SIGNED(FLAT& f,I n) noexcept {
 if(n<0)PUT(f,'-');
 NUMBER(f,n<0?U(-(n+1))+1:U(n));
}
// FNV-1a accidental-corruption checksum, not cryptographic authentication.
constexpr U CHECKSUM(const FLAT& f,unsigned n) noexcept {
 U h=14695981039346656037ULL;
 for(unsigned i=0;i<n;++i){h^=static_cast<unsigned char>(f.bytes[i]);h*=1099511628211ULL;}
 return h;
}
constexpr FLAT ENCODE(const STATE& s) noexcept {
 FLAT f{};auto a=VERIFY(s);
 if(!a.complete||!a.conjunction){f.valid=false;return f;}
 NUMBER(f,1);NUMBER(f,s.lineage);NUMBER(f,s.serial);NUMBER(f,s.step);NUMBER(f,s.partition);
 for(auto c:s.channels.channel){
  NUMBER(f,c.id);SIGNED(f,c.raw);SIGNED(f,c.normalization.baseline);SIGNED(f,c.normalization.scale);
 }
 NUMBER(f,U(a.whole));NUMBER(f,CHECKSUM(f,f.size));return f;
}
struct READER { const FLAT& f; unsigned pos{}; bool ok=true; };
constexpr U READ(READER& r) noexcept {
 U n=0;unsigned start=r.pos;
 while(r.pos<r.f.size&&r.f.bytes[r.pos]!='\n'){
  char c=r.f.bytes[r.pos++];
  if(c<'0'||c>'9'||n>(~U(0)-U(c-'0'))/10){r.ok=false;return 0;}
  n=n*10+U(c-'0');
 }
 if(r.pos==start||r.pos>=r.f.size||(r.pos-start>1&&r.f.bytes[start]=='0')){r.ok=false;return 0;}
 ++r.pos;return n;
}
constexpr I READ_SIGNED(READER& r) noexcept {
 bool neg=r.pos<r.f.size&&r.f.bytes[r.pos]=='-';if(neg)++r.pos;
 U n=READ(r);if(n>1000000||(neg&&!n)){r.ok=false;return 0;}
 return neg?-I(n):I(n);
}
struct RESULT { STATE state{}; REASON reason=REASON::FORMAT; bool valid=false; };
constexpr RESULT DECODE(const FLAT& f) noexcept {
 if(!f.valid||!f.size||f.size>2048)return {};
 READER r{f};if(READ(r)!=1)return {};
 STATE s{};s.lineage=READ(r);s.serial=READ(r);s.step=READ(r);
 U p=READ(r);if(p<1||p>8)return {};s.partition=unsigned(p);
 for(auto& c:s.channels.channel){
  c.id=READ(r);c.raw=READ_SIGNED(r);c.normalization.baseline=READ_SIGNED(r);
  c.normalization.scale=READ_SIGNED(r);
 }
 U whole=READ(r);unsigned end=r.pos;U digest=READ(r);
 if(!r.ok||r.pos!=f.size)return {};
 auto a=VERIFY(s);
 if(!a.complete||!a.conjunction||whole!=U(a.whole)||digest!=CHECKSUM(f,end))
  return {{},REASON::INTEGRITY,false};
 return {s,REASON::NONE,true};
}
// Logical single-writer receipt only; does not acquire an OS lock.
struct LOCK { U lineage{},owner{},expected_serial{}; bool held=false; };
constexpr REASON ADMIT(const STATE& current,const STATE& next,LOCK l) noexcept {
 auto a=VERIFY(current),b=VERIFY(next);
 if(!a.complete||!a.conjunction||!b.complete||!b.conjunction)return REASON::DOMAIN;
 if(current.lineage!=next.lineage)return REASON::LINEAGE_MISMATCH;
 if(!l.held||!l.owner||l.lineage!=current.lineage||l.expected_serial!=current.serial)return REASON::LOCK_REQUIRED;
 if(next.serial<=current.serial)return REASON::STALE_SERIAL;
 if(next.serial-current.serial!=1)return REASON::SERIAL_GAP;
 return REASON::NONE;
}
constexpr bool fixtures() noexcept {
 STATE s{};s.lineage=7;s.serial=1;
 for(unsigned i=0;i<9;++i)s.channels.channel[i]={i+1,I(i+1),{5,2}};
 auto a=VERIFY(s);
 if(!a.complete||!a.conjunction||a.left!=336||a.right!=0||a.cross!=204||a.whole!=540)return false;
 auto f=ENCODE(s);auto d=DECODE(f);
 if(!d.valid||d.state.lineage!=7||d.state.channels.channel[8].raw!=9)return false;
 auto g=ENCODE(d.state);
 if(g.size!=f.size)return false;
 for(unsigned i=0;i<f.size;++i)if(f.bytes[i]!=g.bytes[i])return false;
 auto bad=f;bad.bytes[2]='8';if(DECODE(bad).valid)return false;
 bad=f;--bad.size;if(DECODE(bad).valid)return false;
 auto next=s;next.serial=2;
 if(ADMIT(s,next,{7,1,1,true})!=REASON::NONE||
 ADMIT(s,next,{})!=REASON::LOCK_REQUIRED||
 ADMIT(s,s,{7,1,1,true})!=REASON::STALE_SERIAL)return false;
 next.lineage=8;return ADMIT(s,next,{7,1,1,true})==REASON::LINEAGE_MISMATCH;
}
static_assert(fixtures());
}
// Codec for nine-channel state only. No native filesystem I/O, durable commit,
// real locking, full-world serialization or cryptographic integrity claim.
