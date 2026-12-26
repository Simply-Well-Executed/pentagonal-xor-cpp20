// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_REGENERON_WITNESS.hpp"
namespace PRINTEXAS::GOLDILOCKS::REGENERON::AUTHORITY {
// Separate protected custody directory and externally provisioned key.
// A caller-supplied authenticated high-water anchor is still required to
// prevent rollback of both stores. No autonomous key generation/provisioning.
using WITNESS::KEY;
inline bool encode(const KEY& key,U queue,const ANCHOR& a,CHECKPOINT& out) noexcept {
 unsigned nz=0;for(unsigned i=0;i<32;++i)nz|=key.bytes[i];
 if(!nz||!queue||!a.sequence||!D::nonzero(a.seal))return false;
 CHECKPOINT w{};F::intent_word(w.bytes,0x5245474155543031ULL);
 F::intent_word(w.bytes+8,queue);F::intent_word(w.bytes+16,a.sequence);
 for(unsigned i=0;i<32;++i)w.bytes[24+i]=a.seal.value[i];
 BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE h=nullptr;
 F::BYTE secret[32]{};for(unsigned i=0;i<32;++i)secret[i]=key.bytes[i];
 NTSTATUS s=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,BCRYPT_ALG_HANDLE_HMAC_FLAG);
 if(s>=0)s=BCryptCreateHash(alg,&h,nullptr,0,secret,32,0);
 if(s>=0)s=BCryptHashData(h,w.bytes,CHECKPOINT_BODY,0);
 if(s>=0)s=BCryptFinishHash(h,w.bytes+CHECKPOINT_BODY,32,0);
 if(h)BCryptDestroyHash(h);if(alg)BCryptCloseAlgorithmProvider(alg,0);
 SecureZeroMemory(secret,sizeof(secret));
 if(s<0)return false;out=w;return true;
}
inline bool path(const wchar_t* dir,U queue,U seq,wchar_t (&out)[F::ID_CAP]) noexcept {
 if(!D::name(dir,queue,seq,out))return false;
 unsigned n=0;while(out[n])++n;out[n-3]=L'a';out[n-2]=L'u';out[n-1]=L't';return true;
}
inline bool read(const wchar_t* dir,U queue,U seq,const KEY& key,ANCHOR& out) noexcept {
 wchar_t name[F::ID_CAP]{};if(!path(dir,queue,seq,name))return false;
 HANDLE h=CreateFileW(name,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 CHECKPOINT w{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=F::intent_plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==CHECKPOINT_SIZE&&ReadFile(h,w.bytes,CHECKPOINT_SIZE,&n,nullptr)&&n==CHECKPOINT_SIZE;
 if(!CloseHandle(h))ok=false;if(!ok)return false;
 ANCHOR a{};a.sequence=seq;for(unsigned i=0;i<32;++i)a.seal.value[i]=w.bytes[24+i];
 CHECKPOINT expected{};if(!encode(key,queue,a,expected))return false;
 unsigned diff=0;for(unsigned i=0;i<CHECKPOINT_SIZE;++i)diff|=w.bytes[i]^expected.bytes[i];
 if(diff)return false;out=a;return true;
}
inline bool publish(const wchar_t* dir,U queue,const ANCHOR& a,const KEY& key) noexcept {
 wchar_t name[F::ID_CAP]{};CHECKPOINT w{};
 if(!path(dir,queue,a.sequence,name)||!encode(key,queue,a,w))return false;
 HANDLE h=CreateFileW(name,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD n=0;bool ok=F::intent_plain(h)&&WriteFile(h,w.bytes,CHECKPOINT_BODY,&n,nullptr)&&n==CHECKPOINT_BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,w.bytes+CHECKPOINT_BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;ANCHOR back{};return ok&&read(dir,queue,a.sequence,key,back)&&same_anchor(a,back);
}
// Count all matching authority records, including nonconsecutive successors.
inline bool inventory(const wchar_t* dir,U queue,U last,U budget) noexcept {
 wchar_t pattern[F::ID_CAP]{};if(last>budget||!path(dir,queue,1,pattern))return false;
 unsigned n=0;while(pattern[n])++n;pattern[n-20]=L'*';pattern[n-19]=0;
 WIN32_FIND_DATAW d{};HANDLE h=FindFirstFileW(pattern,&d);
 if(h==INVALID_HANDLE_VALUE)return !last&&GetLastError()==ERROR_FILE_NOT_FOUND;
 U count=0;bool ok=true;
 do{
  const wchar_t* s=d.cFileName;unsigned len=0;while(len<MAX_PATH&&s[len])++len;
  if(len!=42||s[21]!=L'-'||s[38]!=L'.'||s[39]!=L'a'||s[40]!=L'u'||s[41]!=L't'||
   (d.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){ok=false;break;}
  U q=0,seq=0;
  for(unsigned i=0;i<32;++i){wchar_t c=s[i<16?5+i:22+i-16];unsigned v=c>=L'0'&&c<=L'9'?unsigned(c-L'0'):c>=L'a'&&c<=L'f'?unsigned(c-L'a'+10):16;
   if(v==16){ok=false;break;}if(i<16)q=(q<<4)|v;else seq=(seq<<4)|v;}
  if(!ok||q!=queue||!seq||seq>last||count==budget){ok=false;break;}++count;
 }while(FindNextFileW(h,&d));
 if(ok&&GetLastError()!=ERROR_NO_MORE_FILES)ok=false;
 if(!FindClose(h))ok=false;return ok&&count==last;
}
class STORE {
 wchar_t dir_[F::ID_CAP]{};KEY key_{};ANCHOR current_{};U queue_{},budget_{};bool attempted_{},ready_{};
public:
 STORE()=default;STORE(const STORE&)=delete;STORE& operator=(const STORE&)=delete;
 ~STORE(){SecureZeroMemory(key_.bytes,sizeof(key_.bytes));}
 bool recover(const wchar_t* dir,U queue,const KEY& key,const ANCHOR& trusted,U budget) noexcept {
  if(attempted_)return false;attempted_=true;
  unsigned nz=0;for(unsigned i=0;i<32;++i)nz|=key.bytes[i];
  if(!nz||!queue||!F::local_path(dir)||(trusted.sequence?!D::nonzero(trusted.seal):D::nonzero(trusted.seal)))return false;
  DWORD attrs=GetFileAttributesW(dir);
  if(attrs==INVALID_FILE_ATTRIBUTES||!(attrs&FILE_ATTRIBUTE_DIRECTORY)||(attrs&FILE_ATTRIBUTE_REPARSE_POINT)||
   !inventory(dir,queue,trusted.sequence,budget))return false;
  ANCHOR a{};
  for(U i=1;i&&i<=trusted.sequence;++i)if(!read(dir,queue,i,key,a))return false;
  if(!same_anchor(a,trusted))return false;
  for(unsigned i=0;dir[i];++i)dir_[i]=dir[i];
  key_=key;queue_=queue;budget_=budget;current_=trusted;ready_=true;return true;
 }
 bool verify_current(U queue,const ANCHOR& a) noexcept {
  if(!ready_||queue!=queue_||!same_anchor(a,current_))return false;
  ANCHOR back{};
  if(!inventory(dir_,queue_,current_.sequence,budget_)||
   (current_.sequence&&(!read(dir_,queue_,current_.sequence,key_,back)||!same_anchor(back,current_)))){ready_=false;return false;}
  return true;
 }
 bool advance(U queue,const ANCHOR& a) noexcept {
  if(!verify_current(queue,current_)||current_.sequence>=budget_||a.sequence!=current_.sequence+1||!D::nonzero(a.seal))return false;
  ready_=false;
  if(!publish(dir_,queue_,a,key_)||!inventory(dir_,queue_,a.sequence,budget_))return false;
  current_=a;ready_=true;return true;
 }
 static bool current_callback(U q,const ANCHOR& a,void* p) noexcept{return p&&static_cast<STORE*>(p)->verify_current(q,a);}
 static bool advance_callback(U q,const ANCHOR& a,void* p) noexcept{return p&&static_cast<STORE*>(p)->advance(q,a);}
};
inline constexpr bool RELEASE_HOLD=true;
}
