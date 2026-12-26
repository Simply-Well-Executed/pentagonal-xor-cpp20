#pragma once
// SPDX-License-Identifier: 0BSD
#include "GAS_AUX_CUSTODY_R30.hpp"
#include "GAS_PERSISTENCE_R30.hpp"
namespace milletstoned::lot41::aux_custody {
// Separate evidence file, authenticated expected source supplied by caller.
// Trusted private directory, single writer. Never overwrite or remove evidence.
inline M::Publication observe(const wchar_t* path,const Wire& expected){
 Record r{};if(!path||!*path||!decode(expected,r))return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
 Wire back{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=M::plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE;
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 return same(expected,back)?M::Publication::observed:M::Publication::conflict;
}
inline M::Publication persist(const wchar_t* path,const Wire& next,const C::Digest& trusted_source){
 Record r{};if(!path||!*path||!decode(next,r)||!M::H::equal(r.source,trusted_source))return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;
 // Separate reopened observation after closing the exclusive writer.
 return ok?observe(path,next):M::Publication::io_uncertain;
}
// Retained readback for the explicit gas-bound path. No change to the
// namespace-neutral digest-only observe/persist APIs or wire format.
class AuxiliaryGuard {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 AuxiliaryGuard()=default;
 AuxiliaryGuard(const AuxiliaryGuard&)=delete;
 AuxiliaryGuard& operator=(const AuxiliaryGuard&)=delete;
 ~AuxiliaryGuard(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 template<class Bridge> bool matches_bridge(const Bridge& bridge) const noexcept {return bridge.matches(h_);}
 M::Publication verify(const Wire& expected) const noexcept {
  Record r{};if(!decode(expected,r))return M::Publication::invalid;
  if(h_==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
  Wire back{};DWORD n=0;LARGE_INTEGER zero{},size{};
  if(!M::plain(h_)||!GetFileSizeEx(h_,&size)||size.QuadPart!=SIZE||
     !SetFilePointerEx(h_,zero,nullptr,FILE_BEGIN)||
     !ReadFile(h_,back.bytes,SIZE,&n,nullptr)||n!=SIZE)return M::Publication::io_uncertain;
  return same(expected,back)?M::Publication::observed:M::Publication::conflict;
 }
 M::Publication hold(const wchar_t* path,const Wire& expected) noexcept {
  Record r{};
  if(h_!=INVALID_HANDLE_VALUE||!path||!*path||!decode(expected,r))return M::Publication::invalid;
  h_=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h_==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
  const auto status=verify(expected);
  if(status!=M::Publication::observed){
   const bool closed=CloseHandle(h_)!=0;h_=INVALID_HANDLE_VALUE;
   return closed?status:M::Publication::io_uncertain;
  }
  return status;
 }
};
// Compare live handles, not pathname strings or byte equality alone.
// File index/volume identity is scoped to the local trusted filesystem.
inline bool same_live_file(HANDLE a,HANDLE b) noexcept {
 BY_HANDLE_FILE_INFORMATION x{},y{};
 return a!=INVALID_HANDLE_VALUE&&b!=INVALID_HANDLE_VALUE&&
  GetFileInformationByHandle(a,&x)&&GetFileInformationByHandle(b,&y)&&
  (x.nFileIndexHigh||x.nFileIndexLow)&&x.dwVolumeSerialNumber==y.dwVolumeSerialNumber&&
  x.nFileIndexHigh==y.nFileIndexHigh&&x.nFileIndexLow==y.nFileIndexLow;
}
// One read-only bridge with write sharing permits the existing writer to
// close, while retaining ordinary delete exclusion. No new writer is
// permitted by the original handle until it closes. The final guard
// excludes writers again; the bridge alone does NOT exclude writes.
class PublicationBridge {
 HANDLE h_=INVALID_HANDLE_VALUE;
public:
 PublicationBridge()=default;
 PublicationBridge(const PublicationBridge&)=delete;
 PublicationBridge& operator=(const PublicationBridge&)=delete;
 ~PublicationBridge(){if(h_!=INVALID_HANDLE_VALUE)CloseHandle(h_);}
 bool hold(const wchar_t* path,HANDLE writer) noexcept {
  if(h_!=INVALID_HANDLE_VALUE||!path||!*path||writer==INVALID_HANDLE_VALUE)return false;
  HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,
   OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  if(!M::plain(h)||!same_live_file(writer,h)){CloseHandle(h);return false;}
  h_=h;return true;
 }
 bool matches(HANDLE other) const noexcept{return same_live_file(h_,other);}
};
// Optional stronger contract for auxiliary records whose declared source
// specifically denotes a gas custody wire seal. Other source namespaces
// retain the existing digest-only API and are not silently reinterpreted.
inline bool gas_bound(const Wire& next,const P::Wire& gas,const C::Digest& trusted_source) noexcept {
 Record aux{};P::Record source{};
 return decode(next,aux)&&P::decode(gas,source)&&
  M::H::equal(P::seal(gas),trusted_source)&&M::H::equal(aux.source,trusted_source);
}
// Low-level helpers can also be called directly. Validate the declared
// gas seal and the live retained source BEFORE any destination operation.
// This checks integrity, not independent authentication: callers of the
// public gas-bound entry points must supply the trusted source digest.
inline M::Publication preflight_pair(P::PredecessorGuard& source,const P::Wire& gas,
 const wchar_t* path,const Wire& aux) noexcept {
 if(!path||!*path||!gas_bound(aux,gas,P::seal(gas)))return M::Publication::invalid;
 return source.matches(gas)?M::Publication::observed:M::Publication::conflict;
}
// Stronger publication only for the explicit gas-bound API. Retain a
// live identity bridge across writer close and the guarded reopen.
inline M::Publication publish_paired(P::PredecessorGuard& source,const P::Wire& gas,
 const wchar_t* path,const Wire& next) noexcept {
 const auto preflight=preflight_pair(source,gas,path,next);
 if(preflight!=M::Publication::observed)return preflight;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,
  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 PublicationBridge bridge;
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&
  ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back)&&bridge.hold(path,h);
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 AuxiliaryGuard final_guard;
 if(final_guard.hold(path,next)!=M::Publication::observed||
    !final_guard.matches_bridge(bridge)||!source.matches(gas)||
    final_guard.verify(next)!=M::Publication::observed)return M::Publication::io_uncertain;
 return M::Publication::observed;
}
// Both handles remain live through both final same-handle readbacks.
// Ordinary Win32 write/delete exclusion only; no cross-store transaction.
inline M::Publication paired_observation(P::PredecessorGuard& source,const P::Wire& gas,
 const wchar_t* path,const Wire& aux) noexcept {
 const auto preflight=preflight_pair(source,gas,path,aux);
 if(preflight!=M::Publication::observed)return preflight;
 AuxiliaryGuard guard;
 const auto held=guard.hold(path,aux);
 if(held!=M::Publication::observed)return held;
 if(!source.matches(gas))return M::Publication::io_uncertain;
 return guard.verify(aux);
}
inline M::Publication persist_gas_bound(const wchar_t* path,const Wire& next,
 const wchar_t* gas_path,const P::Wire& gas,const C::Digest& trusted_source){
 if(!path||!*path||!gas_path||!*gas_path||!gas_bound(next,gas,trusted_source))return M::Publication::invalid;
 P::PredecessorGuard guard;
 if(!guard.hold(gas_path,gas))return M::Publication::conflict;
 return publish_paired(guard,gas,path,next);
}
inline M::Publication observe_gas_bound(const wchar_t* path,const Wire& expected,
 const wchar_t* gas_path,const P::Wire& gas,const C::Digest& trusted_source){
 if(!path||!*path||!gas_path||!*gas_path||!gas_bound(expected,gas,trusted_source))return M::Publication::invalid;
 P::PredecessorGuard guard;
 if(!guard.hold(gas_path,gas))return M::Publication::conflict;
 return paired_observation(guard,gas,path,expected);
}
inline constexpr bool DURABILITY_QUALIFIED=false;
}
