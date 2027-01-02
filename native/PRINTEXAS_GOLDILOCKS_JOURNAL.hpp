// SPDX-License-Identifier: 0BSD
#pragma once
#include "../shared/PRINTEXAS/PRINTEXAS_GOLDILOCKS_VEC9A.hpp"
#include "PRINTEXAS_FART_INTENT.hpp"
namespace PRINTEXAS::GOLDILOCKS::DURABLE {
namespace F=PRINTEXAS::FART_RX;
using F::DIGEST;using F::BYTE;
inline constexpr unsigned PAYLOAD=4096,BODY=144+PAYLOAD,SIZE=BODY+32;
enum class OP:U { append=1,retire=2 };
struct EVENT {U queue{},sequence{};OP op{};BLOB<PAYLOAD> blob{};DIGEST previous{},terminal{};};
struct WIRE{BYTE bytes[SIZE]{};};
struct ANCHOR{U sequence{};DIGEST seal{};};
inline bool nonzero(const DIGEST& d) noexcept {DIGEST zero{};return !F::equal_digest(d,zero);}
inline U get(const BYTE* p) noexcept {U x=0;for(unsigned i=0;i<8;++i)x|=U(p[i])<<(8*i);return x;}
inline DIGEST seal(const WIRE& w) noexcept {DIGEST d{};for(unsigned i=0;i<32;++i)d.value[i]=w.bytes[BODY+i];return d;}
inline bool same(const WIRE& a,const WIRE& b) noexcept {unsigned d=0;for(unsigned i=0;i<SIZE;++i)d|=a.bytes[i]^b.bytes[i];return !d;}
inline bool hash(WIRE& w) noexcept {
 BCRYPT_ALG_HANDLE a=nullptr;BCRYPT_HASH_HANDLE h=nullptr;
 NTSTATUS s=BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0);
 if(s>=0)s=BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0);
 if(s>=0)s=BCryptHashData(h,w.bytes,BODY,0);
 if(s>=0)s=BCryptFinishHash(h,w.bytes+BODY,32,0);
 if(h)BCryptDestroyHash(h);if(a)BCryptCloseAlgorithmProvider(a,0);return s>=0;
}
inline bool encode(const EVENT& e,WIRE& out) noexcept {
 const auto& a=e.blob.address;
 if(!e.queue||!e.sequence||!a.serial||!a.source||!a.revision||!a.seal||a.room||a.floor||a.wing||
 (e.sequence==1?nonzero(e.previous):!nonzero(e.previous)))return false;
 if(e.op==OP::append){if(!a.length||a.length>PAYLOAD||!a.kind||nonzero(e.terminal))return false;}
 else if(e.op==OP::retire){if(a.length||a.kind||!nonzero(e.terminal))return false;}
 else return false;
 for(unsigned i=unsigned(a.length);i<PAYLOAD;++i)if(e.blob.bytes[i])return false;
 WIRE w{};const U words[]={0x474f4c444a4e4c31ULL,e.queue,e.sequence,U(e.op),a.serial,a.source,a.revision,a.length,a.kind,a.seal};
 for(unsigned i=0;i<10;++i)F::intent_word(w.bytes+i*8,words[i]);
 for(unsigned i=0;i<32;++i){w.bytes[80+i]=e.previous.value[i];w.bytes[112+i]=e.terminal.value[i];}
 for(unsigned i=0;i<PAYLOAD;++i)w.bytes[144+i]=e.blob.bytes[i];
 if(!hash(w))return false;out=w;return true;
}
inline bool decode(const WIRE& w,EVENT& out) noexcept {
 if(get(w.bytes)!=0x474f4c444a4e4c31ULL)return false;
 EVENT e{};e.queue=get(w.bytes+8);e.sequence=get(w.bytes+16);e.op=static_cast<OP>(get(w.bytes+24));
 auto& a=e.blob.address;a.serial=get(w.bytes+32);a.source=get(w.bytes+40);a.revision=get(w.bytes+48);
 a.length=get(w.bytes+56);a.kind=get(w.bytes+64);a.seal=get(w.bytes+72);
 for(unsigned i=0;i<32;++i){e.previous.value[i]=w.bytes[80+i];e.terminal.value[i]=w.bytes[112+i];}
 for(unsigned i=0;i<PAYLOAD;++i)e.blob.bytes[i]=w.bytes[144+i];
 WIRE back{};if(!encode(e,back)||!same(w,back))return false;out=e;return true;
}
// Fixed trusted private directory per queue, no reparse ancestors, single
// external owner. Deterministic exclusive filenames prevent overwriting
// or silently retrying an existing/torn sequence. External anchor required.
inline bool name(const wchar_t* dir,U queue,U seq,wchar_t (&out)[F::ID_CAP]) noexcept {
 if(!queue||!seq||!F::local_path(dir))return false;
 unsigned n=0;while(dir[n])++n;
 if(n>F::ID_CAP-48)return false;
 for(unsigned i=0;i<n;++i)out[i]=dir[i];
 const wchar_t prefix[]=L"\\gold-";for(unsigned i=0;prefix[i];++i)out[n++]=prefix[i];
 for(unsigned i=0;i<16;++i)out[n++]=L"0123456789abcdef"[(queue>>(60-4*i))&15ULL];
 out[n++]=L'-';
 for(unsigned i=0;i<16;++i)out[n++]=L"0123456789abcdef"[(seq>>(60-4*i))&15ULL];
 const wchar_t tail[]=L".bin";for(unsigned i=0;tail[i];++i)out[n++]=tail[i];out[n]=0;return true;
}
inline bool read(const wchar_t* path,WIRE& out) noexcept {
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 WIRE w{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=F::intent_plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&ReadFile(h,w.bytes,SIZE,&n,nullptr)&&n==SIZE;
 if(!CloseHandle(h))ok=false;if(!ok)return false;out=w;return true;
}
inline bool publish(const wchar_t* path,const WIRE& w) noexcept {
 HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD n=0;bool ok=F::intent_plain(h)&&WriteFile(h,w.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,w.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 WIRE back{};return ok&&read(path,back)&&same(w,back);
}
// Verifier must authenticate the external terminal and bind it to the full
// queued blob, queue identity and event. No callback is stored in the journal.
using VERIFY_TERMINAL=bool (*)(const EVENT&,const BLOB<PAYLOAD>&,void*) noexcept;
class JOURNAL {
 FIFO<PAYLOAD> fifo_{};wchar_t directory_[F::ID_CAP]{};U queue_{};ANCHOR head_{};bool attempted_{},ready_{},strict_{};
 bool eligible(const EVENT& e) const noexcept {
  if(e.queue!=queue_||head_.sequence==~U{0}||e.sequence!=head_.sequence+1||!F::equal_digest(e.previous,head_.seal))return false;
  const auto& a=e.blob.address;
  if(e.op==OP::append)return fifo_.pending()<ROOMS&&fifo_.admitted()!=~U{0}&&a.serial==fifo_.admitted()+1;
  BLOB<PAYLOAD> b{};return e.op==OP::retire&&fifo_.peek(b)==STATUS::ACCEPTED&&a.serial==b.address.serial&&
   a.source==b.address.source&&a.revision==b.address.revision&&a.seal==b.address.seal;
 }
 bool apply(const EVENT& e,const WIRE& w,VERIFY_TERMINAL verify=nullptr,void* context=nullptr) noexcept {
  if(!eligible(e))return false;
  if(e.op==OP::retire&&verify){BLOB<PAYLOAD> front{};if(fifo_.peek(front)!=STATUS::ACCEPTED||!verify(e,front,context))return false;}
  auto b=e.blob;const auto a=b.address;STATUS st=STATUS::HOLD;
  if(e.op==OP::append){b.address.serial=0;st=fifo_.append(b);}
  else st=fifo_.retire(a.serial,a.source,a.revision,a.seal,true,b);
  if(st!=STATUS::ACCEPTED)return false;
  head_={e.sequence,seal(w)};return true;
 }
 bool absent_next() const noexcept {
  wchar_t path[F::ID_CAP]{};
  if(head_.sequence==~U{0}||!name(directory_,queue_,head_.sequence+1,path))return false;
  DWORD a=GetFileAttributesW(path);return a==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND;
 }
 bool commit(EVENT& e,ANCHOR& out,VERIFY_TERMINAL verify=nullptr,void* context=nullptr) noexcept {
  if(!ready_||!eligible(e))return false;
  if(e.op==OP::retire&&verify){BLOB<PAYLOAD> front{};if(fifo_.peek(front)!=STATUS::ACCEPTED||!verify(e,front,context))return false;}
  WIRE w{};wchar_t path[F::ID_CAP]{};
  if(!encode(e,w)||!name(directory_,queue_,e.sequence,path))return false;
  if(!publish(path,w)||!apply(e,w)){ready_=false;return false;}
  out=head_;return true;
 }
public:
 JOURNAL()=default;JOURNAL(const JOURNAL&)=delete;JOURNAL& operator=(const JOURNAL&)=delete;
 // One-shot restart from a caller-authenticated anchor. Budget bounds work,
 // not total historic record count. A partial/contradicted replay stays HOLD.
 // No dispatch or reauthorization from a recovered record.
private:
 bool recover_impl(const wchar_t* dir,U queue,const ANCHOR& trusted,U budget,VERIFY_TERMINAL verify,void* context) noexcept {
  if(attempted_)return false;attempted_=true;strict_=verify!=nullptr;
  if(!queue||!F::local_path(dir)||trusted.sequence>budget||(trusted.sequence? !nonzero(trusted.seal):nonzero(trusted.seal)))return false;
  DWORD attrs=GetFileAttributesW(dir);
  if(attrs==INVALID_FILE_ATTRIBUTES||!(attrs&FILE_ATTRIBUTE_DIRECTORY)||(attrs&FILE_ATTRIBUTE_REPARSE_POINT))return false;
  queue_=queue;for(unsigned i=0;dir[i];++i)directory_[i]=dir[i];
  while(head_.sequence<trusted.sequence){
   wchar_t path[F::ID_CAP]{};WIRE w{};EVENT e{};
   if(!name(directory_,queue_,head_.sequence+1,path)||!read(path,w)||!decode(w,e)||!apply(e,w,verify,context))return false;
  }
  ready_=F::equal_digest(head_.seal,trusted.seal)&&absent_next();return ready_;
 }
public:
 // Historical unverified-terminal entry preserved; strict callers use REGENERON.
 bool recover(const wchar_t* dir,U queue,const ANCHOR& trusted,U budget) noexcept {
  return recover_impl(dir,queue,trusted,budget,nullptr,nullptr);
 }
 bool recover_verified(const wchar_t* dir,U queue,const ANCHOR& trusted,U budget,VERIFY_TERMINAL verify,void* context) noexcept {
  return verify&&recover_impl(dir,queue,trusted,budget,verify,context);
 }
 // Fail closed permanently for this in-memory instance. Preserve every
 // on-disk record and the historical one-shot recovery rule.
 void quarantine() noexcept {attempted_=true;ready_=false;}
 bool ready()const noexcept{return ready_;}
 STATUS peek(BLOB<PAYLOAD>& out)const noexcept{return ready_?fifo_.peek(out):STATUS::HOLD;}
 bool anchor(ANCHOR& out)const noexcept{if(!ready_)return false;out=head_;return true;}
 bool append(const BLOB<PAYLOAD>& in,ANCHOR& out) noexcept {
  if(!ready_||head_.sequence==~U{0}||fifo_.admitted()==~U{0}||in.address.serial)return false;
  EVENT e{};e.queue=queue_;e.sequence=head_.sequence+1;e.previous=head_.seal;e.op=OP::append;e.blob=in;e.blob.address.serial=fifo_.admitted()+1;
  return commit(e,out);
 }
 // Terminal digest is externally verified evidence, not a boolean approval
 // or proof of physical delivery. No side effects or automatic replay.
 bool retire(U serial,U source,U revision,U identity,const DIGEST& terminal,ANCHOR& out) noexcept {
  return !strict_&&retire_impl(serial,source,revision,identity,terminal,out,nullptr,nullptr);
 }
 bool retire_verified(U serial,U source,U revision,U identity,const DIGEST& terminal,ANCHOR& out,VERIFY_TERMINAL verify,void* context) noexcept {
  return verify&&retire_impl(serial,source,revision,identity,terminal,out,verify,context);
 }
private:
 bool retire_impl(U serial,U source,U revision,U identity,const DIGEST& terminal,ANCHOR& out,VERIFY_TERMINAL verify,void* context) noexcept {
  if(!ready_||head_.sequence==~U{0})return false;
  EVENT e{};e.queue=queue_;e.sequence=head_.sequence+1;e.previous=head_.seal;e.op=OP::retire;e.terminal=terminal;
  e.blob.address.serial=serial;e.blob.address.source=source;e.blob.address.revision=revision;e.blob.address.seal=identity;
  return commit(e,out,verify,context);
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
