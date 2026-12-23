// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_GOLDILOCKS_JOURNAL.hpp"
namespace PRINTEXAS::GOLDILOCKS::REGENERON {
namespace D=DURABLE;namespace F=FART_RX;
using D::ANCHOR;using D::DIGEST;
// Caller provides independent authenticated anchor/terminal authorities.
// A local hash is not a trust root. Authority verifies/records a checkpoint
// in external custody before it can be considered current.
using VERIFY_ANCHOR=bool (*)(U,const ANCHOR&,void*) noexcept;
inline bool same_anchor(const ANCHOR& a,const ANCHOR& b) noexcept {
 return a.sequence==b.sequence&&F::equal_digest(a.seal,b.seal);
}
inline constexpr unsigned CHECKPOINT_BODY=56,CHECKPOINT_SIZE=88;
struct CHECKPOINT {F::BYTE bytes[CHECKPOINT_SIZE]{};};
inline bool checkpoint(U queue,const ANCHOR& a,CHECKPOINT& out) noexcept {
 if(!queue||(a.sequence?!D::nonzero(a.seal):D::nonzero(a.seal)))return false;
 CHECKPOINT w{};F::intent_word(w.bytes,0x524547454e303031ULL);
 F::intent_word(w.bytes+8,queue);F::intent_word(w.bytes+16,a.sequence);
 for(unsigned i=0;i<32;++i)w.bytes[24+i]=a.seal.value[i];
 BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE h=nullptr;
 NTSTATUS s=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0);
 if(s>=0)s=BCryptCreateHash(alg,&h,nullptr,0,nullptr,0,0);
 if(s>=0)s=BCryptHashData(h,w.bytes,CHECKPOINT_BODY,0);
 if(s>=0)s=BCryptFinishHash(h,w.bytes+CHECKPOINT_BODY,32,0);
 if(h)BCryptDestroyHash(h);if(alg)BCryptCloseAlgorithmProvider(alg,0);
 if(s<0)return false;out=w;return true;
}
inline bool checkpoint_path(const wchar_t* dir,U queue,U seq,wchar_t (&out)[F::ID_CAP]) noexcept {
 if(!seq||!D::name(dir,queue,seq,out))return false;
 unsigned n=0;while(out[n])++n;
 out[n-3]=L'a';out[n-2]=L'n';out[n-1]=L'c';return true;
}
inline bool observe(const wchar_t* dir,U queue,const ANCHOR& a) noexcept {
 wchar_t path[F::ID_CAP]{};CHECKPOINT expected{},actual{};
 if(!checkpoint_path(dir,queue,a.sequence,path)||!checkpoint(queue,a,expected))return false;
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 LARGE_INTEGER size{};DWORD n=0;bool ok=F::intent_plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==CHECKPOINT_SIZE&&ReadFile(h,actual.bytes,CHECKPOINT_SIZE,&n,nullptr)&&n==CHECKPOINT_SIZE;
 if(!CloseHandle(h))ok=false;
 unsigned diff=0;for(unsigned i=0;i<CHECKPOINT_SIZE;++i)diff|=expected.bytes[i]^actual.bytes[i];
 return ok&&!diff;
}
inline bool persist(const wchar_t* dir,U queue,const ANCHOR& a,VERIFY_ANCHOR authority,void* context) noexcept {
 wchar_t path[F::ID_CAP]{};CHECKPOINT w{};
 if(!authority||!authority(queue,a,context)||!checkpoint_path(dir,queue,a.sequence,path)||!checkpoint(queue,a,w))return false;
 HANDLE h=CreateFileW(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD n=0;bool ok=F::intent_plain(h)&&WriteFile(h,w.bytes,CHECKPOINT_BODY,&n,nullptr)&&n==CHECKPOINT_BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,w.bytes+CHECKPOINT_BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;return ok&&observe(dir,queue,a);
}
// Enumerate every queue-specific candidate, not just the immediate successor.
// Strict canonical filenames, exact count and bounded enumeration; unknown
// suffix, zero sequence, reparse, directory, or future record fails closed.
inline bool inventory_counts(const wchar_t* dir,U queue,U last,U anchors_expected,U budget) noexcept {
 if(!queue||last>budget||anchors_expected>last||!F::local_path(dir))return false;
 wchar_t pattern[F::ID_CAP]{};if(!D::name(dir,queue,1,pattern))return false;
 unsigned len=0;while(pattern[len])++len;unsigned at=len-20;
 pattern[at]=L'*';pattern[at+1]=0;
 WIN32_FIND_DATAW data{};HANDLE h=FindFirstFileW(pattern,&data);
 if(h==INVALID_HANDLE_VALUE)return last==0&&GetLastError()==ERROR_FILE_NOT_FOUND;
 U events=0,anchors=0;bool ok=true;
 do{
  const wchar_t* s=data.cFileName;
  // gold- + 16 queue hex + '-' + 16 sequence hex + 4 suffix.
  unsigned n=0;while(n<MAX_PATH&&s[n])++n;
  if(n!=42||(data.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){ok=false;break;}
  U q=0,v=0;for(unsigned i=0;i<32;++i){
   wchar_t c=s[i<16?5+i:22+i-16];unsigned d=c>=L'0'&&c<=L'9'?unsigned(c-L'0'):c>=L'a'&&c<=L'f'?unsigned(c-L'a'+10):16;
   if(d==16){ok=false;break;}if(i<16)q=(q<<4)|d;else v=(v<<4)|d;
  }
  if(!ok||q!=queue||!v||v>last||s[21]!=L'-'||s[38]!=L'.'){ok=false;break;}
  if(s[39]==L'b'&&s[40]==L'i'&&s[41]==L'n'){if(events==budget){ok=false;break;}++events;}
  else if(s[39]==L'a'&&s[40]==L'n'&&s[41]==L'c'){if(anchors==budget){ok=false;break;}++anchors;}
  else{ok=false;break;}
 }while(FindNextFileW(h,&data));
 if(ok&&GetLastError()!=ERROR_NO_MORE_FILES)ok=false;
 if(!FindClose(h))ok=false;
 return ok&&events==last&&anchors==anchors_expected;
}
inline bool inventory(const wchar_t* dir,U queue,U last,U budget) noexcept {
 return inventory_counts(dir,queue,last,last,budget);
}
class JOURNAL {
 D::JOURNAL inner_{};wchar_t dir_[F::ID_CAP]{};U queue_{};ANCHOR current_{};U budget_{};bool attempted_{},ready_{};
 bool advance(const ANCHOR& a,VERIFY_ANCHOR authority,void* context) noexcept {
  ready_=false;
  if(!persist(dir_,queue_,a,authority,context)||!inventory(dir_,queue_,a.sequence,budget_))return false;
  current_=a;ready_=true;return true;
 }
 bool preflight() noexcept {
  if(!ready()||current_.sequence>=budget_)return false;
  if(!inventory(dir_,queue_,current_.sequence,budget_)||
     (current_.sequence&&!observe(dir_,queue_,current_))){ready_=false;return false;}
  return true;
 }
public:
 JOURNAL()=default;JOURNAL(const JOURNAL&)=delete;JOURNAL& operator=(const JOURNAL&)=delete;
 // The external authority must supply its current high-water anchor, not
 // merely accept any historical signed checkpoint. One owner, no migration
 // or implicit repair of old journals lacking authenticated checkpoints.
 bool recover(const wchar_t* dir,U queue,const ANCHOR& current,U budget,
 VERIFY_ANCHOR authority,D::VERIFY_TERMINAL terminal,void* context) noexcept {
  if(attempted_)return false;attempted_=true;
  if(!authority||!terminal||!queue||!F::local_path(dir)||!authority(queue,current,context)||
   !inventory(dir,queue,current.sequence,budget))return false;
  // Verify every persisted anchor against its corresponding canonical event.
  for(U seq=1;seq&&seq<=current.sequence;++seq){
   wchar_t path[F::ID_CAP]{};D::WIRE w{};D::EVENT e{};
   if(!D::name(dir,queue,seq,path)||!D::read(path,w)||!D::decode(w,e)||
    e.queue!=queue||e.sequence!=seq||!observe(dir,queue,{seq,D::seal(w)}))return false;
  }
  if(current.sequence&&!observe(dir,queue,current))return false;
  if(!inner_.recover_verified(dir,queue,current,budget,terminal,context))return false;
  queue_=queue;current_=current;budget_=budget;for(unsigned i=0;dir[i];++i)dir_[i]=dir[i];ready_=true;return true;
 }
 bool ready()const noexcept{return ready_&&inner_.ready();}
 STATUS peek(BLOB<D::PAYLOAD>& out)const noexcept{return ready()?inner_.peek(out):STATUS::HOLD;}
 // Separate fresh-current check from authority advancement. A denied
 // post-commit check preserves written evidence and freezes the writer.
 bool confirm_current(VERIFY_ANCHOR verify,void* context) noexcept {
  if(!ready()||!verify||!verify(queue_,current_,context)){ready_=false;return false;}
  return true;
 }
 // Additive authenticated observation: a recovered/peeked snapshot is
 // not exposed as successful after revocation. Caller serializes access.
 bool recover_authenticated(const wchar_t* dir,U queue,const ANCHOR& current,U budget,
 VERIFY_ANCHOR verify,D::VERIFY_TERMINAL terminal,void* context) noexcept {
  return recover(dir,queue,current,budget,verify,terminal,context)&&confirm_current(verify,context);
 }
 STATUS peek_authenticated(BLOB<D::PAYLOAD>& out,VERIFY_ANCHOR verify,void* context) noexcept {
  if(!confirm_current(verify,context)||!inventory(dir_,queue_,current_.sequence,budget_)||
   (current_.sequence&&!observe(dir_,queue_,current_))){ready_=false;return STATUS::HOLD;}
  BLOB<D::PAYLOAD> candidate{};const STATUS s=inner_.peek(candidate);
  if(!confirm_current(verify,context))return STATUS::HOLD;
  if(s==STATUS::ACCEPTED)out=candidate;
  return s;
 }
 bool append_authenticated(const BLOB<D::PAYLOAD>& in,ANCHOR& out,VERIFY_ANCHOR verify,
 VERIFY_ANCHOR authorize_advance,void* context) noexcept {
  if(!authorize_advance||!confirm_current(verify,context))return false;
  ANCHOR candidate{};
  if(!append(in,candidate,authorize_advance,context)||!confirm_current(verify,context))return false;
  out=candidate;return true;
 }
 bool retire_authenticated(U serial,U source,U revision,U identity,const DIGEST& evidence,ANCHOR& out,
 VERIFY_ANCHOR verify,VERIFY_ANCHOR authorize_advance,D::VERIFY_TERMINAL terminal,void* context) noexcept {
  if(!authorize_advance||!terminal||!confirm_current(verify,context))return false;
  ANCHOR candidate{};
  if(!retire(serial,source,revision,identity,evidence,candidate,authorize_advance,terminal,context)||
     !confirm_current(verify,context))return false;
  out=candidate;return true;
 }
 // Existing compatibility entry points retained. New authenticated paths
 // require the additional fresh-current checks above.
 bool append(const BLOB<D::PAYLOAD>& in,ANCHOR& out,VERIFY_ANCHOR authority,void* context) noexcept {
  if(!authority||!preflight())return false;
  ANCHOR a{};if(!inner_.append(in,a))return false;
  if(!advance(a,authority,context))return false;out=a;return true;
 }
 bool retire(U serial,U source,U revision,U identity,const DIGEST& evidence,ANCHOR& out,
 VERIFY_ANCHOR authority,D::VERIFY_TERMINAL terminal,void* context) noexcept {
  if(!authority||!terminal||!preflight())return false;
  ANCHOR a{};if(!inner_.retire_verified(serial,source,revision,identity,evidence,a,terminal,context))return false;
  if(!advance(a,authority,context))return false;out=a;return true;
 }
};
inline constexpr bool RELEASE_HOLD=true;
}
