#pragma once
// SPDX-License-Identifier: 0BSD
#include "TRANSPORT_R11.hpp"
#include "NATIVE_CUSTODY_R07.hpp"
namespace milletstoned::lot22 {
namespace M=lot18;
constexpr bool digest(const Model& m,M::H::Digest& out){
 if(!qualified(m))return false;
 M::B bytes[352]{};M::put(bytes,0x4d4c5446580011ULL);
 M::put(bytes+8,m.zed);M::put(bytes+16,static_cast<M::U>(m.radians_n));M::put(bytes+24,static_cast<M::U>(m.radians_d));
 unsigned offset=32;
 for(const auto& pair:m.stars){
 const Head heads[]={pair.p,pair.q};
 for(const auto& h:heads){
 M::put(bytes+offset,h.id);M::put(bytes+offset+8,static_cast<M::U>(h.polarity));
 M::put(bytes+offset+16,h.qualified?1:0);M::put(bytes+offset+24,static_cast<M::U>(h.payload));offset+=32;
 }}
 return M::hash(bytes,352,out);
}
struct Evidence {M::U generation{};M::H::Digest candidate{},tests{},previous{};};
constexpr bool encode(const Evidence& e,M::B (&wire)[144]){
 if(!e.generation||!M::nonzero(e.candidate)||!M::nonzero(e.tests)||M::H::equal(e.candidate,e.tests)||
 (e.generation==1?M::nonzero(e.previous):!M::nonzero(e.previous)))return false;
 M::B b[144]{};M::put(b,0x4d4c5445560011ULL);M::put(b+8,e.generation);
 for(unsigned i=0;i<32;++i){b[16+i]=e.candidate.bytes[i];b[48+i]=e.tests.bytes[i];b[80+i]=e.previous.bytes[i];}
 M::H::Digest d{};if(!M::hash(b,112,d))return false;
 for(unsigned i=0;i<32;++i)b[112+i]=d.bytes[i];
 for(unsigned i=0;i<144;++i)wire[i]=b[i];return true;
}
constexpr bool verify(const Model& m,const Evidence& e,const M::B* bytes,unsigned n){
 M::B canonical[144]{};M::H::Digest d{};
 if(!bytes||n!=144||!digest(m,d)||!M::H::equal(d,e.candidate)||!encode(e,canonical))return false;
 for(unsigned i=0;i<n;++i)if(bytes[i]!=canonical[i])return false;return true;
}
// Caller selects unique trusted local path; no replacement or deletion.
inline M::Publication persist(const wchar_t* file,const Model& m,const Evidence& e){
 M::B b[144]{},back[144]{};if(!file||!*file||!encode(e,b)||!verify(m,e,b,144))return M::Publication::invalid;
 HANDLE h=CreateFileW(file,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto err=GetLastError();return err==ERROR_FILE_EXISTS||err==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};
 bool ok=M::plain(h)&&WriteFile(h,b,112,&n,nullptr)&&n==112&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,b+112,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==144&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back,144,&n,nullptr)&&n==144&&verify(m,e,back,144);
 if(!CloseHandle(h))ok=false;
 return ok?M::Publication::observed:M::Publication::io_uncertain;
}
// Generation linkage requires external trusted manifest; no crash durability claim.
}
