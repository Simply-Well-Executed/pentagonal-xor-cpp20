// SPDX-License-Identifier: 0BSD
#pragma once
#include "PRINTEXAS_FART_STREAM.hpp"
#include <bcrypt.h>
namespace PRINTEXAS::FART_RX {
// One fixed, trusted local directory per acquisition namespace; no retry of
// existing ID (even a torn intent). Not a cross-directory global ID authority.
enum class INTENT_STATUS { invalid, observed, conflict, uncertain };
inline constexpr unsigned INTENT_BODY=24+3*ID_CAP*2,INTENT_SIZE=INTENT_BODY+32;
static_assert(sizeof(wchar_t)==2);
struct INTENT_WIRE { BYTE bytes[INTENT_SIZE]{}; };
// Legacy BMP tag preserved; provider-native mode binds a distinct intent tag.
enum class CAPTURE_MODE:U64 { BMP=0x46415254494e5431ULL, PROVIDER_ORIGINAL=0x46415254494e5432ULL };
inline bool local_path(const wchar_t* path) noexcept {
 if(!valid_id(path)||!((path[0]>=L'A'&&path[0]<=L'Z')||(path[0]>=L'a'&&path[0]<=L'z'))||path[1]!=L':'||path[2]!=L'\\'||!path[3])return false;
 unsigned start=3;
 for(unsigned i=3;;++i){
  wchar_t c=path[i];
  if(c==L':'||c==L'/'||c==L'*'||c==L'?'||c==L'"'||c==L'<'||c==L'>'||c==L'|'||(c&&c<32))return false;
  if(!c||c==L'\\'){if(i==start||path[i-1]==L'.'||path[i-1]==L' ')return false;if(!c)return true;start=i+1;}
 }
}
inline void intent_word(BYTE* p,U64 v) noexcept {for(unsigned i=0;i<8;++i)p[i]=static_cast<BYTE>(v>>(8*i));}
inline void intent_text(BYTE* p,const wchar_t* s) noexcept {
 for(unsigned i=0;i<ID_CAP&&s[i];++i){unsigned v=static_cast<unsigned>(s[i]);p[2*i]=static_cast<BYTE>(v);p[2*i+1]=static_cast<BYTE>(v>>8);}
}
inline bool intent_digest(INTENT_WIRE& w) noexcept {
 BCRYPT_ALG_HANDLE a=nullptr;BCRYPT_HASH_HANDLE h=nullptr;
 NTSTATUS s=BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0);
 if(s>=0)s=BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0);
 if(s>=0)s=BCryptHashData(h,w.bytes,INTENT_BODY,0);
 if(s>=0)s=BCryptFinishHash(h,w.bytes+INTENT_BODY,32,0);
 if(h)BCryptDestroyHash(h);if(a)BCryptCloseAlgorithmProvider(a,0);
 return s>=0;
}
inline bool make_intent(const INVENTORY& v,const REQUEST& r,const wchar_t* item,const wchar_t* output,U64 cap,INTENT_WIRE& out,CAPTURE_MODE mode=CAPTURE_MODE::BMP) noexcept {
 if((mode!=CAPTURE_MODE::BMP&&mode!=CAPTURE_MODE::PROVIDER_ORIGINAL)||!admit(v,r)||!valid_id(item)||!local_path(output)||!cap||cap>STREAM_LIMIT)return false;
 INTENT_WIRE w{};intent_word(w.bytes,static_cast<U64>(mode));intent_word(w.bytes+8,r.acquisition);intent_word(w.bytes+16,cap);
 intent_text(w.bytes+24,r.device.id);intent_text(w.bytes+24+2*ID_CAP,item);intent_text(w.bytes+24+4*ID_CAP,output);
 if(!intent_digest(w))return false;out=w;return true;
}
inline bool intent_name(const wchar_t* directory,U64 id,wchar_t (&out)[ID_CAP]) noexcept {
 if(!id||!local_path(directory))return false;
 unsigned n=0;while(directory[n])++n;
 // Backslash, 12-character prefix, 16 hex digits, suffix and NUL.
 if(n>ID_CAP-34)return false;
 wchar_t candidate[ID_CAP]{};for(unsigned i=0;i<n;++i)candidate[i]=directory[i];
 const wchar_t prefix[]=L"\\fart-intent-";
 for(unsigned i=0;prefix[i];++i)candidate[n++]=prefix[i];
 for(unsigned i=0;i<16;++i)candidate[n++]=L"0123456789abcdef"[(id>>(60-4*i))&15ULL];
 const wchar_t suffix[]=L".bin";for(unsigned i=0;suffix[i];++i)candidate[n++]=suffix[i];
 for(unsigned i=0;i<ID_CAP;++i)out[i]=candidate[i];return true;
}
inline bool intent_plain(HANDLE h) noexcept {
 BY_HANDLE_FILE_INFORMATION i{};return GetFileType(h)==FILE_TYPE_DISK&&GetFileInformationByHandle(h,&i)&&!(i.dwFileAttributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
}
inline bool intent_same(const INTENT_WIRE& a,const INTENT_WIRE& b) noexcept {
 unsigned diff=0;for(unsigned i=0;i<INTENT_SIZE;++i)diff|=a.bytes[i]^b.bytes[i];return !diff;
}
// Retain the exact intent during terminal publication/recovery. Read-only
// sharing permits another verifier but excludes ordinary writers/deleters.
// This is a scoped guard, not an authenticated filesystem trust domain.
class INTENT_GUARD {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 INTENT_GUARD()=default;
 INTENT_GUARD(const INTENT_GUARD&)=delete;
 INTENT_GUARD& operator=(const INTENT_GUARD&)=delete;
 ~INTENT_GUARD(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 INTENT_STATUS check(const INTENT_WIRE& expected) const noexcept {
  if(h_==INVALID_HANDLE_VALUE)return INTENT_STATUS::uncertain;
  INTENT_WIRE actual{};LARGE_INTEGER zero{},size{};DWORD n=0;
  if(!intent_plain(h_)||!GetFileSizeEx(h_,&size)||size.QuadPart!=INTENT_SIZE||
     !SetFilePointerEx(h_,zero,nullptr,FILE_BEGIN)||!ReadFile(h_,actual.bytes,INTENT_SIZE,&n,nullptr)||n!=INTENT_SIZE)
   return INTENT_STATUS::uncertain;
  return intent_same(expected,actual)?INTENT_STATUS::observed:INTENT_STATUS::conflict;
 }
 INTENT_STATUS hold(const wchar_t* path,const INTENT_WIRE& expected) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!local_path(path))return INTENT_STATUS::invalid;
  h_=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h_==INVALID_HANDLE_VALUE)return INTENT_STATUS::uncertain;
  const auto status=check(expected);
  if(status!=INTENT_STATUS::observed){CloseHandle(h_);h_=INVALID_HANDLE_VALUE;}
  return status;
 }
};
// Reopen independently and compare against a newly constructed expected record.
// No observed intent by itself authorizes dispatch/replay.
inline INTENT_STATUS observe_intent(const wchar_t* directory,const INVENTORY& v,const REQUEST& r,const wchar_t* item,const wchar_t* output,U64 cap,CAPTURE_MODE mode=CAPTURE_MODE::BMP) noexcept {
 wchar_t name[ID_CAP]{};INTENT_WIRE expected{},actual{};
 if(!intent_name(directory,r.acquisition,name)||!make_intent(v,r,item,output,cap,expected,mode))return INTENT_STATUS::invalid;
 HANDLE h=CreateFileW(name,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return INTENT_STATUS::uncertain;
 LARGE_INTEGER size{};DWORD n=0;
 bool ok=intent_plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==INTENT_SIZE&&ReadFile(h,actual.bytes,INTENT_SIZE,&n,nullptr)&&n==INTENT_SIZE;
 if(!CloseHandle(h))ok=false;
 if(!ok)return INTENT_STATUS::uncertain;
 return intent_same(expected,actual)?INTENT_STATUS::observed:INTENT_STATUS::conflict;
}
inline INTENT_STATUS publish_intent(const wchar_t* directory,const INVENTORY& v,const REQUEST& r,const wchar_t* item,const wchar_t* output,U64 cap,CAPTURE_MODE mode=CAPTURE_MODE::BMP) noexcept {
 wchar_t name[ID_CAP]{};INTENT_WIRE w{};
 if(!intent_name(directory,r.acquisition,name)||!make_intent(v,r,item,output,cap,w,mode)||CompareStringOrdinal(name,-1,output,-1,TRUE)==CSTR_EQUAL)return INTENT_STATUS::invalid;
 HANDLE h=CreateFileW(name,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){DWORD e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?INTENT_STATUS::conflict:INTENT_STATUS::uncertain;}
 DWORD n=0;bool ok=intent_plain(h)&&WriteFile(h,w.bytes,INTENT_BODY,&n,nullptr)&&n==INTENT_BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,w.bytes+INTENT_BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(!CloseHandle(h))ok=false;
 return ok?observe_intent(directory,v,r,item,output,cap,mode):INTENT_STATUS::uncertain;
}
// Flush/readback candidate; crash durability and authenticated user identity unqualified.
}
