#pragma once
// SPDX-License-Identifier: 0BSD
#include "GAS_PROPAGATION_CUSTODY_R30.hpp"
namespace milletstoned::lot41::custody {
// Independent append-only record chain; trusted private directory, single writer.
// Caller supplies authenticated predecessor seal. No crash durability claim.
inline M::Publication observe(const wchar_t* path,const Wire& expected){
 Record z{};if(!path||!*path||!decode(expected,z))return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
 Wire back{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=M::plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE;
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 return same(expected,back)?M::Publication::observed:M::Publication::conflict;
}
// Hold the authenticated predecessor open throughout successor publication.
// Scoped ordinary Win32 write/delete exclusion; the external trusted
// directory and single-writer authority are still required.
class PredecessorGuard {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 PredecessorGuard()=default;
 PredecessorGuard(const PredecessorGuard&)=delete;
 PredecessorGuard& operator=(const PredecessorGuard&)=delete;
 ~PredecessorGuard(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 template<class Bridge> bool matches_bridge(const Bridge& bridge) const noexcept {return bridge.matches(h_);}
 bool matches(const Wire& expected) const noexcept {
  Record decoded{};if(h_==INVALID_HANDLE_VALUE||!decode(expected,decoded))return false;
  LARGE_INTEGER zero{},size{};Wire back{};DWORD n=0;
  return M::plain(h_)&&GetFileSizeEx(h_,&size)&&size.QuadPart==SIZE&&
   SetFilePointerEx(h_,zero,nullptr,FILE_BEGIN)&&ReadFile(h_,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(expected,back);
 }
 bool hold(const wchar_t* path,const Wire& expected) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!path||!*path)return false;
  h_=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h_==INVALID_HANDLE_VALUE)return false;
  if(matches(expected))return true;
  CloseHandle(h_);h_=INVALID_HANDLE_VALUE;return false;
 }
};
// Live local file identity, not path spelling or equal bytes.
inline bool same_gas_file(HANDLE a,HANDLE b) noexcept {
 BY_HANDLE_FILE_INFORMATION x{},y{};
 return a!=INVALID_HANDLE_VALUE&&b!=INVALID_HANDLE_VALUE&&
  M::plain(a)&&M::plain(b)&&GetFileInformationByHandle(a,&x)&&GetFileInformationByHandle(b,&y)&&
  (x.nFileIndexHigh||x.nFileIndexLow)&&x.dwVolumeSerialNumber==y.dwVolumeSerialNumber&&
  x.nFileIndexHigh==y.nFileIndexHigh&&x.nFileIndexLow==y.nFileIndexLow;
}
// Retain ordinary delete exclusion between writer and final read guard.
// The bridge allows write sharing; it is NOT uninterrupted write exclusion.
class GasPublicationBridge {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 GasPublicationBridge()=default;
 GasPublicationBridge(const GasPublicationBridge&)=delete;
 GasPublicationBridge& operator=(const GasPublicationBridge&)=delete;
 ~GasPublicationBridge(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 bool hold(const wchar_t* path,HANDLE writer) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!path||!*path||writer==INVALID_HANDLE_VALUE)return false;
  HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,
   OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  if(!same_gas_file(writer,h)){CloseHandle(h);return false;}
  h_=h;return true;
 }
 bool matches(HANDLE other) const noexcept{return same_gas_file(h_,other);}
};
inline M::Publication persist(const wchar_t* path,const Wire& next,const wchar_t* prior_path,const Wire* prior,const C::Digest* trusted){
 Record z{};if(!path||!*path||!decode(next,z))return M::Publication::invalid;
 PredecessorGuard guard;
 if(prior){if(!trusted||!linked(*prior,*trusted,next)||!guard.hold(prior_path,*prior))return M::Publication::conflict;}
 else if(z.generation!=1||prior_path||trusted)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 GasPublicationBridge bridge;
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back)&&bridge.hold(path,h);
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 // Keep both the predecessor (if any) and final destination live
 // through final reconciliation; compare the bridge's retained identity.
 // Any post-create uncertainty preserves the evidence; never retry/overwrite.
 PredecessorGuard final_guard;
 if(!final_guard.hold(path,next)||!final_guard.matches_bridge(bridge)||
    (prior&&!guard.matches(*prior))||!final_guard.matches(next))return M::Publication::io_uncertain;
 return M::Publication::observed;
}
}
