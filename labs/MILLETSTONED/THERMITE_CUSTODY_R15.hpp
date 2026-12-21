#pragma once
// SPDX-License-Identifier: 0BSD
#include "THERMITE_OPTIMIZER_R15.hpp"
#include "CUSTODY_R11.hpp"
namespace milletstoned::lot26 {
namespace M=lot18;
constexpr bool candidate(const T::F::Model& m,const T::Request& r,const T::Result& z,M::H::Digest& out){
 if(!T::domains(m)||!oracle(r,z))return false;
 M::H::Digest model{};if(!lot22::digest(m,model))return false;
 M::B bytes[136]{};
 M::put(bytes,0x544845524d0015ULL);
 for(unsigned i=0;i<32;++i)bytes[8+i]=model.bytes[i];
 const U fields[]={static_cast<U>(r.mode),r.cold_mk,r.hot_mk,r.cold_mj,r.hot_mj,r.work_mj,
 z.performance.n,z.performance.d,z.carnot.n,z.carnot.d,z.entropy_mj_per_mk.n,z.entropy_mj_per_mk.d};
 for(unsigned i=0;i<12;++i)M::put(bytes+40+i*8,fields[i]);
 return M::hash(bytes,136,out);
}
struct Receipt {U generation{};M::H::Digest candidate{},tests{},previous{};};
constexpr bool encode(const Receipt& e,M::B (&out)[144]){
 if(!e.generation||!M::nonzero(e.candidate)||!M::nonzero(e.tests)||M::H::equal(e.candidate,e.tests)||
 (e.generation==1?M::nonzero(e.previous):!M::nonzero(e.previous)))return false;
 M::B wire[144]{};M::put(wire,0x54485245430015ULL);M::put(wire+8,e.generation);
 for(unsigned i=0;i<32;++i){wire[16+i]=e.candidate.bytes[i];wire[48+i]=e.tests.bytes[i];wire[80+i]=e.previous.bytes[i];}
 M::H::Digest seal{};if(!M::hash(wire,112,seal))return false;
 for(unsigned i=0;i<32;++i)wire[112+i]=seal.bytes[i];
 for(unsigned i=0;i<144;++i)out[i]=wire[i];return true;
}
constexpr bool verify(const Receipt& e,const M::B* bytes,unsigned n){
 M::B wire[144]{};if(!bytes||n!=144||!encode(e,wire))return false;
 for(unsigned i=0;i<144;++i)if(bytes[i]!=wire[i])return false;
 return true;
}
constexpr bool linked(const Receipt& prior,const Receipt& next){
 M::B wire[144]{},newwire[144]{};
 if(prior.generation==~0ULL||next.generation!=prior.generation+1||!encode(prior,wire)||!encode(next,newwire))return false;
 M::H::Digest seal{};for(unsigned i=0;i<32;++i)seal.bytes[i]=wire[112+i];
 return M::H::equal(seal,next.previous);
}
inline M::Publication observe(const wchar_t* file,const Receipt& e){
 if(!file||!*file)return M::Publication::invalid;
 HANDLE h=CreateFileW(file,GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return M::Publication::io_uncertain;
 M::B b[144]{};DWORD n=0;LARGE_INTEGER size{};
 bool ok=M::plain(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==144&&ReadFile(h,b,144,&n,nullptr)&&n==144;
 if(!CloseHandle(h))ok=false;
 if(!ok)return M::Publication::io_uncertain;
 return verify(e,b,144)?M::Publication::observed:M::Publication::conflict;
}
inline M::Publication persist(const wchar_t* file,const wchar_t* prior_file,const Receipt* prior,
 const T::F::Model& m,const T::Request& r,const T::Result& z,const Receipt& e){
 M::H::Digest d{};M::B wire[144]{},back[144]{};
 if(!file||!*file||!candidate(m,r,z,d)||!M::H::equal(d,e.candidate)||!encode(e,wire))return M::Publication::invalid;
 if(prior){if(!linked(*prior,e)||observe(prior_file,*prior)!=M::Publication::observed)return M::Publication::conflict;}
 else if(e.generation!=1)return M::Publication::invalid;
 HANDLE h=CreateFileW(file,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto err=GetLastError();return err==ERROR_FILE_EXISTS||err==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};
 bool ok=M::plain(h)&&WriteFile(h,wire,112,&n,nullptr)&&n==112&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,wire+112,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==144&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back,144,&n,nullptr)&&n==144&&verify(e,back,144);
 if(!CloseHandle(h))ok=false;
 return ok?M::Publication::observed:M::Publication::io_uncertain;
}
// Trusted private directory and externally authenticated manifests required.
// No physical crash durability or test execution attestation.
}
