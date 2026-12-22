#pragma once
// SPDX-License-Identifier: 0BSD
#include "ANTLION_CUSTODY_R25.hpp"
namespace milletstoned::lot36::protection {
namespace P=lot36::custody;namespace M=lot18;namespace C=lot32::custody;
inline constexpr unsigned BODY=80+32+8+2*P::STATE,SIZE=BODY+32;
struct Wire{M::B bytes[SIZE]{};};
struct Record{U generation{};C::Digest previous{},tests{},accepted{};bool short_detected{};State before{},after{};};
constexpr bool valid(const Record& r){
 State z{};Stored energy{};
 return r.generation==1&&!M::nonzero(r.previous)&&M::nonzero(r.tests)&&M::nonzero(r.accepted)&&r.short_detected&&r.before.mode!=Mode::protected_state&&storage(r.before.store,energy)&&protect(r.before,true,z)&&P::same_state(z,r.after);
}
constexpr bool encode(const Record& r,Wire& out){
 if(!valid(r))return false;Wire w{};P::Cursor c{w.bytes,0,BODY};
 if(!c.word(0x50524f5400000025ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];w.bytes[80+i]=r.accepted.bytes[i];}c.off=112;
 if(!c.word(r.short_detected)||!P::put_state(c,r.before)||!P::put_state(c,r.after)||c.off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 P::Reader c{w.bytes,0,BODY};U tag{},fault{};Record r{};
 if(!c.word(tag)||tag!=0x50524f5400000025ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];r.accepted.bytes[i]=w.bytes[80+i];}c.off=112;
 if(!c.word(fault)||fault!=1)return false;r.short_detected=true;
 Wire canonical{};if(!P::get_state(c,r.before)||!P::get_state(c,r.after)||c.off!=BODY||!encode(r,canonical)||!same(w,canonical))return false;out=r;return true;
}
constexpr bool anchored(const P::Wire& accepted,const C::Digest& trusted,const Wire& event){
 P::Record a{};Record r{};State next{};
 return P::decode(accepted,a)&&decode(event,r)&&M::H::equal(P::seal(accepted),trusted)&&M::H::equal(r.accepted,trusted)&&reconcile(a.before,a.request,next)&&P::same_state(next,r.before);
}
constexpr C::Recovery recover(const Wire& expected,const M::B* p,unsigned n,Record& out){
 Record z{};if(n>SIZE||(!p&&n)||!decode(expected,z))return C::Recovery::invalid;
 for(unsigned i=0;i<n;++i)if(p[i]!=expected.bytes[i])return C::Recovery::invalid;
 if(n!=SIZE)return C::Recovery::partial;out=z;return C::Recovery::verified;
}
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
inline M::Publication persist(const wchar_t* path,const Wire& next,const wchar_t* accepted_path,const P::Wire& accepted,const C::Digest& trusted){
 if(!path||!*path||!anchored(accepted,trusted,next))return M::Publication::invalid;
 if(P::observe(accepted_path,accepted)!=M::Publication::observed)return M::Publication::conflict;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;return ok?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
// Terminal sidecar: one protection event per accepted chain endpoint; no reset or global fork prevention.
}
