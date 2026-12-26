#pragma once
// SPDX-License-Identifier: 0BSD
#include "HYDRONOVA_R20.hpp"
#include "THERMITE_CUSTODY_R15.hpp"
namespace milletstoned::lot31 {
namespace C=lot26;
struct Receipt {M::U generation{};M::H::Digest model{},tests{},previous{};};
constexpr bool encode(const Receipt& e,M::B (&out)[144]){
 if(!e.generation||!M::nonzero(e.model)||!M::nonzero(e.tests)||M::H::equal(e.model,e.tests)||
 (e.generation==1?M::nonzero(e.previous):!M::nonzero(e.previous)))return false;
 M::B b[144]{};M::put(b,0x4859445245430020ULL);M::put(b+8,e.generation);
 for(unsigned i=0;i<32;++i){b[16+i]=e.model.bytes[i];b[48+i]=e.tests.bytes[i];b[80+i]=e.previous.bytes[i];}
 M::H::Digest d{};if(!M::hash(b,112,d))return false;
 for(unsigned i=0;i<32;++i)b[112+i]=d.bytes[i];
 for(unsigned i=0;i<144;++i)out[i]=b[i];return true;
}
constexpr bool verify(const Model& m,const Receipt& e,const M::B* b,unsigned n){
 M::B expected[144]{};M::H::Digest d{};
 if(!b||n!=144||!digest(m,d)||!M::H::equal(d,e.model)||!encode(e,expected))return false;
 for(unsigned i=0;i<n;++i)if(b[i]!=expected[i])return false;return true;
}
constexpr bool linked(const Receipt& a,const Receipt& b){
 M::B x[144]{},y[144]{};
 if(a.generation==~0ULL||b.generation!=a.generation+1||!encode(a,x)||!encode(b,y))return false;
 for(unsigned i=0;i<32;++i)if(x[112+i]!=b.previous.bytes[i])return false;return true;
}
inline M::Publication observe(const wchar_t* path,const Model& m,const Receipt& e){
 if(!path||!*path)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
 M::B b[144]{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=M::plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==144&&ReadFile(h,b,144,&n,nullptr)&&n==144;
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 return verify(m,e,b,144)?M::Publication::observed:M::Publication::conflict;
}
inline M::Publication persist(const wchar_t* path,const Model& m,const Receipt& e,const wchar_t* prior_path,const Model* prior_model,const Receipt* prior){
 M::B b[144]{},back[144]{};
 if(!path||!*path||!encode(e,b)||!verify(m,e,b,144))return M::Publication::invalid;
 if(prior){if(!prior_model||!linked(*prior,e)||observe(prior_path,*prior_model,*prior)!=M::Publication::observed)return M::Publication::conflict;}
 else if(e.generation!=1||prior_model||prior_path)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto err=GetLastError();return err==ERROR_FILE_EXISTS||err==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};
 bool ok=M::plain(h)&&WriteFile(h,b,112,&n,nullptr)&&n==112&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,b+112,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==144&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back,144,&n,nullptr)&&n==144&&verify(m,e,back,144);
 if(!CloseHandle(h))ok=false;
 return ok?M::Publication::observed:M::Publication::io_uncertain;
}
// Digest receipt binds externally retained full model; not standalone model serialization.
// Trusted private directory, single writer, authenticated manifest required.
inline constexpr bool DURABILITY_QUALIFIED=false;
}
