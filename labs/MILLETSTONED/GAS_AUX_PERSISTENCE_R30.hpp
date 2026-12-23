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
// Optional stronger contract for auxiliary records whose declared source
// specifically denotes a gas custody wire seal. Other source namespaces
// retain the existing digest-only API and are not silently reinterpreted.
inline bool gas_bound(const Wire& next,const P::Wire& gas,const C::Digest& trusted_source) noexcept {
 Record aux{};P::Record source{};
 return decode(next,aux)&&P::decode(gas,source)&&
  M::H::equal(P::seal(gas),trusted_source)&&M::H::equal(aux.source,trusted_source);
}
inline M::Publication persist_gas_bound(const wchar_t* path,const Wire& next,
 const wchar_t* gas_path,const P::Wire& gas,const C::Digest& trusted_source){
 if(!path||!*path||!gas_path||!*gas_path||!gas_bound(next,gas,trusted_source))return M::Publication::invalid;
 P::PredecessorGuard guard;
 if(!guard.hold(gas_path,gas))return M::Publication::conflict;
 const auto result=persist(path,next,trusted_source);
 if(result!=M::Publication::observed)return result;
 return guard.matches(gas)?M::Publication::observed:M::Publication::io_uncertain;
}
inline M::Publication observe_gas_bound(const wchar_t* path,const Wire& expected,
 const wchar_t* gas_path,const P::Wire& gas,const C::Digest& trusted_source){
 if(!path||!*path||!gas_path||!*gas_path||!gas_bound(expected,gas,trusted_source))return M::Publication::invalid;
 P::PredecessorGuard guard;
 if(!guard.hold(gas_path,gas))return M::Publication::conflict;
 const auto result=observe(path,expected);
 if(result!=M::Publication::observed)return result;
 return guard.matches(gas)?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
}
