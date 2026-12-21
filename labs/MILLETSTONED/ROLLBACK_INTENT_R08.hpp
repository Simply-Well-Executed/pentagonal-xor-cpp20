#pragma once
// SPDX-License-Identifier: 0BSD
#include "NATIVE_CUSTODY_R07.hpp"
namespace milletstoned::lot19 {
namespace M=milletstoned::lot18;
struct Intent {M::U transaction{},tail{},target{};M::H::Digest context{},prefix{};};
struct IntentWire {M::B bytes[128]{};};
constexpr bool encode_intent(const Intent& i,IntentWire& out){
 if(!i.transaction||!i.target||i.target>=i.tail||!M::nonzero(i.context)||!M::nonzero(i.prefix))return false;
 IntentWire w{};M::put(w.bytes,0x4d4c545249000008ULL);M::put(w.bytes+8,i.transaction);
 M::put(w.bytes+16,i.tail);M::put(w.bytes+24,i.target);
 for(unsigned j=0;j<32;++j){w.bytes[32+j]=i.context.bytes[j];w.bytes[64+j]=i.prefix.bytes[j];}
 M::H::Digest d{};if(!M::hash(w.bytes,96,d))return false;
 for(unsigned j=0;j<32;++j)w.bytes[96+j]=d.bytes[j];
 out=w;return true;
}
constexpr bool verify_intent(const M::B* data,unsigned n,const Intent& expected){
 IntentWire w{};if(!data||n!=128||!encode_intent(expected,w))return false;
 for(unsigned j=0;j<n;++j)if(data[j]!=w.bytes[j])return false;
 return true;
}
// Caller selects a trusted private local path unique to this intent.
// No replacement, automatic retry, or inferred acknowledgement.
inline M::Publication persist_intent(const wchar_t* file,const Intent& i){
 IntentWire w{},back{};if(!file||!*file||!encode_intent(i,w))return M::Publication::invalid;
 HANDLE h=CreateFileW(file,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};
 bool ok=M::plain(h)&&WriteFile(h,w.bytes,128,&n,nullptr)&&n==128&&FlushFileBuffers(h)&&GetFileSizeEx(h,&size)&&size.QuadPart==128&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,128,&n,nullptr)&&n==128&&verify_intent(back.bytes,n,i);
 if(!CloseHandle(h))ok=false;
 return ok?M::Publication::observed:M::Publication::io_uncertain;
}
}
