// SPDX-License-Identifier: 0BSD
#pragma once
#if !defined(_WIN32) || !defined(_MSC_VER) || defined(__clang__)
#error Native Windows MSVC required
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objidl.h>
#include <bcrypt.h>
#include "PRINTEXAS_FART_TRANSFER.hpp"
namespace PRINTEXAS::FART_RX {
// Disk extent cap, not a process-wide memory budget. Single file per stream.
// Caller must provide a trusted private local directory, no reparse ancestors.
// In-progress backpatches are allowed; after seal, no further mutation.
inline constexpr U64 STREAM_LIMIT=1ULL<<30;
struct FILE_WITNESS { U64 length{}; DWORD volume{},index_high{},index_low{}; DIGEST digest{}; };
inline bool same_file_witness(const FILE_WITNESS& a,const FILE_WITNESS& b) noexcept {
 return a.length==b.length&&a.volume==b.volume&&a.index_high==b.index_high&&a.index_low==b.index_low&&equal_digest(a.digest,b.digest);
}
// Read the exact bounded file from byte zero; output only after complete SHA-256.
inline bool capture_witness(HANDLE h,U64 cap,FILE_WITNESS& out) noexcept {
 BY_HANDLE_FILE_INFORMATION info{};LARGE_INTEGER size{},zero{};
 if(!cap||cap>STREAM_LIMIT||GetFileType(h)!=FILE_TYPE_DISK||!GetFileInformationByHandle(h,&info)||
 (info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))||
 !GetFileSizeEx(h,&size)||size.QuadPart<=0||U64(size.QuadPart)>cap||!SetFilePointerEx(h,zero,nullptr,FILE_BEGIN))return false;
 FILE_WITNESS w{};w.length=U64(size.QuadPart);w.volume=info.dwVolumeSerialNumber;w.index_high=info.nFileIndexHigh;w.index_low=info.nFileIndexLow;
 BCRYPT_ALG_HANDLE a=nullptr;BCRYPT_HASH_HANDLE b=nullptr;
 NTSTATUS s=BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0);
 if(s>=0)s=BCryptCreateHash(a,&b,nullptr,0,nullptr,0,0);
 unsigned char buffer[4096]{};U64 left=w.length;
 while(s>=0&&left){DWORD want=left>sizeof(buffer)?DWORD(sizeof(buffer)):DWORD(left),got=0;
  if(!ReadFile(h,buffer,want,&got,nullptr)||got!=want){s=-1;break;}
  s=BCryptHashData(b,buffer,got,0);left-=got;
 }
 DWORD extra=0;if(s>=0&&(!ReadFile(h,buffer,1,&extra,nullptr)||extra))s=-1;
 if(s>=0)s=BCryptFinishHash(b,w.digest.value,32,0);
 if(b)BCryptDestroyHash(b);if(a)BCryptCloseAlgorithmProvider(a,0);
 if(s<0||left)return false;out=w;return true;
}
inline bool observe_original(const wchar_t* path,U64 cap,const FILE_WITNESS& expected) noexcept {
 if(!valid_id(path))return false;
 HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 FILE_WITNESS observed{};bool ok=capture_witness(h,cap,observed)&&same_file_witness(expected,observed);
 if(!CloseHandle(h))ok=false;return ok;
}
class BOUNDED_STREAM final:public IStream {
 HANDLE file_=INVALID_HANDLE_VALUE;LONG refs_=1;SRWLOCK lock_=SRWLOCK_INIT;
 U64 cap_{},pos_{},extent_{};bool failed_{},sealed_{};
 HANDLE cancel_{};
 struct GUARD{SRWLOCK* p;explicit GUARD(SRWLOCK* q):p(q){AcquireSRWLockExclusive(p);}~GUARD(){ReleaseSRWLockExclusive(p);}};
 explicit BOUNDED_STREAM(U64 cap):cap_(cap){}
 ~BOUNDED_STREAM(){if(file_!=INVALID_HANDLE_VALUE)CloseHandle(file_);if(cancel_)CloseHandle(cancel_);}
 HRESULT fail(HRESULT hr){failed_=true;return hr;}
 // Called only under lock_. A signaled or unobservable event permanently
 // revokes this stream's write authority, even without a WIA callback.
 bool cancelled_locked() noexcept {
  if(!cancel_||WaitForSingleObject(cancel_,0)==WAIT_TIMEOUT)return false;
  failed_=true;
  if(file_!=INVALID_HANDLE_VALUE){HANDLE h=file_;file_=INVALID_HANDLE_VALUE;FlushFileBuffers(h);CloseHandle(h);}
  return true;
 }
 HRESULT position(){LARGE_INTEGER n{};n.QuadPart=static_cast<LONGLONG>(pos_);return SetFilePointerEx(file_,n,nullptr,FILE_BEGIN)?S_OK:fail(STG_E_SEEKERROR);}
public:
 BOUNDED_STREAM(const BOUNDED_STREAM&)=delete;
 BOUNDED_STREAM& operator=(const BOUNDED_STREAM&)=delete;
 static HRESULT create(const wchar_t* path,U64 cap,BOUNDED_STREAM** out) noexcept {
  if(!out)return E_POINTER;*out=nullptr;
  if(!valid_id(path)||!cap||cap>STREAM_LIMIT)return E_INVALIDARG;
  // Only absolute drive paths; reject alternate streams and device namespaces.
  if(!((path[0]>=L'A'&&path[0]<=L'Z')||(path[0]>=L'a'&&path[0]<=L'z'))||path[1]!=L':'||path[2]!=L'\\'||!path[3])return E_INVALIDARG;
  unsigned start=3;
  for(unsigned i=3;;++i){
   wchar_t c=path[i];
   if(c==L':'||c==L'/'||c==L'*'||c==L'?'||c==L'"'||c==L'<'||c==L'>'||c==L'|'||(c&&c<32))return E_INVALIDARG;
   if(!c||c==L'\\'){
    if(i==start||path[i-1]==L'.'||path[i-1]==L' ')return E_INVALIDARG;
    if(!c)break;start=i+1;
   }
  }
  BOUNDED_STREAM* s=nullptr;try{s=new BOUNDED_STREAM(cap);}catch(...){return E_OUTOFMEMORY;}
  s->file_=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(s->file_==INVALID_HANDLE_VALUE){HRESULT hr=HRESULT_FROM_WIN32(GetLastError());s->Release();return hr;}
  BY_HANDLE_FILE_INFORMATION info{};
  if(GetFileType(s->file_)!=FILE_TYPE_DISK||!GetFileInformationByHandle(s->file_,&info)||(info.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))){s->Release();return STG_E_INVALIDFUNCTION;}
  *out=s;return S_OK;
 }
 // Bind a caller-owned manual-reset event before handing the stream out.
 // Retain a private synchronize-only handle for provider-held references.
 HRESULT bind_cancellation(HANDLE event) noexcept {
  GUARD g(&lock_);
  if(!event||event==INVALID_HANDLE_VALUE||cancel_||failed_||sealed_||pos_||extent_||file_==INVALID_HANDLE_VALUE)return E_INVALIDARG;
  HANDLE copy=nullptr;
  if(!DuplicateHandle(GetCurrentProcess(),event,GetCurrentProcess(),&copy,SYNCHRONIZE,FALSE,0))return fail(E_ACCESSDENIED);
  cancel_=copy;
  return cancelled_locked()?E_ABORT:S_OK;
 }
 HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) override {
  if(!out)return E_POINTER;*out=nullptr;
  if(IsEqualIID(iid,IID_IUnknown)||IsEqualIID(iid,IID_ISequentialStream)||IsEqualIID(iid,IID_IStream)){*out=static_cast<IStream*>(this);AddRef();return S_OK;}
  return E_NOINTERFACE;
 }
 ULONG STDMETHODCALLTYPE AddRef() override{return static_cast<ULONG>(InterlockedIncrement(&refs_));}
 ULONG STDMETHODCALLTYPE Release() override{LONG n=InterlockedDecrement(&refs_);if(!n)delete this;return static_cast<ULONG>(n);}
 HRESULT STDMETHODCALLTYPE Read(void* p,ULONG cb,ULONG* got) override {
  GUARD g(&lock_);if(got)*got=0;if(cb&&!p)return E_POINTER;if(failed_||file_==INVALID_HANDLE_VALUE)return STG_E_READFAULT;
  if(!cb)return S_OK;U64 remain=extent_-pos_;DWORD count=remain<cb?static_cast<DWORD>(remain):cb;
  if(!count)return S_FALSE;
  HRESULT hr=position();if(FAILED(hr))return hr;
  DWORD n=0;if(!ReadFile(file_,p,count,&n,nullptr)||n!=count)return fail(STG_E_READFAULT);
  pos_+=n;if(got)*got=n;return n==cb?S_OK:S_FALSE;
 }
 HRESULT STDMETHODCALLTYPE Write(const void* p,ULONG cb,ULONG* done) override {
  GUARD g(&lock_);if(done)*done=0;if(cb&&!p)return E_POINTER;
  if(cancelled_locked()||sealed_||failed_)return STG_E_ACCESSDENIED;
  if(U64(cb)>cap_-pos_)return fail(STG_E_MEDIUMFULL);
  if(!cb)return S_OK;HRESULT hr=position();if(FAILED(hr))return hr;
  DWORD n=0;BOOL ok=WriteFile(file_,p,cb,&n,nullptr);
  pos_+=n;if(pos_>extent_)extent_=pos_;if(done)*done=n;
  if(!ok||n!=cb)return fail(STG_E_WRITEFAULT);
  if(cancelled_locked())return E_ABORT;return S_OK;
 }
 HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER delta,DWORD origin,ULARGE_INTEGER* result) override {
  GUARD g(&lock_);if(failed_)return STG_E_SEEKERROR;
  U64 base=0;if(origin==STREAM_SEEK_CUR)base=pos_;else if(origin==STREAM_SEEK_END)base=extent_;else if(origin!=STREAM_SEEK_SET)return STG_E_INVALIDFUNCTION;
  U64 next=0;if(delta.QuadPart<0){U64 magnitude=U64(-(delta.QuadPart+1))+1;if(magnitude>base)return STG_E_SEEKERROR;next=base-magnitude;}
  else{U64 d=U64(delta.QuadPart);if(d>extent_-base)return STG_E_SEEKERROR;next=base+d;}
  pos_=next;if(result)result->QuadPart=pos_;return S_OK;
 }
 HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER n) override {
  GUARD g(&lock_);if(cancelled_locked()||failed_||sealed_)return STG_E_ACCESSDENIED;
  return n.QuadPart==extent_?S_OK:STG_E_INVALIDFUNCTION;
 }
 HRESULT STDMETHODCALLTYPE CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER* r,ULARGE_INTEGER* w) override {if(r)r->QuadPart=0;if(w)w->QuadPart=0;return E_NOTIMPL;}
 HRESULT STDMETHODCALLTYPE Commit(DWORD flags) override {
  GUARD g(&lock_);if(flags!=STGC_DEFAULT)return STG_E_INVALIDFLAG;if(cancelled_locked()||failed_||file_==INVALID_HANDLE_VALUE)return STG_E_WRITEFAULT;
  return FlushFileBuffers(file_)?S_OK:fail(STG_E_WRITEFAULT);
 }
 HRESULT STDMETHODCALLTYPE Revert() override{return STG_E_INVALIDFUNCTION;}
 HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD) override{return STG_E_INVALIDFUNCTION;}
 HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD) override{return STG_E_INVALIDFUNCTION;}
 HRESULT STDMETHODCALLTYPE Stat(STATSTG* s,DWORD flags) override {
  GUARD g(&lock_);if(!s)return E_POINTER;if(flags!=STATFLAG_NONAME)return STG_E_INVALIDFLAG;
  *s={};s->type=STGTY_STREAM;s->cbSize.QuadPart=extent_;s->grfMode=sealed_?STGM_READ:STGM_READWRITE;return S_OK;
 }
 HRESULT STDMETHODCALLTYPE Clone(IStream** out) override{if(out)*out=nullptr;return E_NOTIMPL;}
 // Seal, hash on the exclusive original handle, then explicitly close.
 // Later provider references cannot mutate a sealed or failed stream.
 // Close write authority even when a provider retains COM references.
 void abandon() noexcept {
  GUARD g(&lock_);failed_=true;
  if(file_!=INVALID_HANDLE_VALUE){HANDLE h=file_;file_=INVALID_HANDLE_VALUE;FlushFileBuffers(h);CloseHandle(h);}
 }
 HRESULT seal_original(FILE_WITNESS& out) noexcept {
  GUARD g(&lock_);if(cancelled_locked()||failed_||sealed_||!extent_)return STG_E_ACCESSDENIED;
  FILE_WITNESS w{};if(!FlushFileBuffers(file_)||!capture_witness(file_,cap_,w)||w.length!=extent_)return fail(STG_E_WRITEFAULT);
  if(cancelled_locked())return E_ABORT;
  sealed_=true;
  HANDLE h=file_;file_=INVALID_HANDLE_VALUE;
  if(!CloseHandle(h))return fail(STG_E_WRITEFAULT);
  if(cancelled_locked())return E_ABORT;
  out=w;return S_OK;
 }
 HRESULT seal(U64& length) noexcept {
  GUARD g(&lock_);if(cancelled_locked()||failed_||sealed_||!extent_)return STG_E_ACCESSDENIED;
  LARGE_INTEGER actual{};if(!FlushFileBuffers(file_)||!GetFileSizeEx(file_,&actual)||actual.QuadPart!=static_cast<LONGLONG>(extent_))return fail(STG_E_WRITEFAULT);
  if(cancelled_locked())return E_ABORT;
  sealed_=true;length=extent_;return S_OK;
 }
};
}
