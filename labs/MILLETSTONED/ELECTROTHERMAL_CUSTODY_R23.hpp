#pragma once
// SPDX-License-Identifier: 0BSD
#include "ELECTROTHERMAL_R23.hpp"
#include "FRAME_CUSTODY_R21.hpp"
namespace milletstoned::lot34::custody {
namespace C=lot32::custody;namespace M=lot18;
inline constexpr unsigned BODY=8+C::SIZE+9*16,SIZE=BODY+32;
static_assert(BODY==2208&&SIZE==2240);
struct Wire {M::B bytes[SIZE]{};};
struct Record {C::Record frame{};Request request{};};
constexpr bool encode(const Record& r,Wire& out){
 C::Wire prior{};Result result{};
 if(!C::encode(r.frame,prior)||!calculate(r.frame.frame.bond,r.request,result))return false;
 Wire w{};M::put(w.bytes,0x4554485200000023ULL);
 for(unsigned i=0;i<C::SIZE;++i)w.bytes[8+i]=prior.bytes[i];
 const auto& t=r.request.thermal;
 const Ratio fields[]={r.request.voltage.volts,r.request.duration.seconds,t.left.conductivity,t.left.area,t.left.thickness,t.right.conductivity,t.right.area,t.right.thickness,t.contact};
 unsigned off=8+C::SIZE;
 for(auto x:fields){Ratio z{};if(!lot26::reduce(x,z)||off>BODY||BODY-off<16)return false;M::put(w.bytes+off,z.n);M::put(w.bytes+off+8,z.d);off+=16;}
 if(off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 if(M::get(w.bytes)!=0x4554485200000023ULL)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 C::Wire inner{};for(unsigned i=0;i<C::SIZE;++i)inner.bytes[i]=w.bytes[8+i];
 Record z{};if(!C::decode(inner,z.frame))return false;
 z.request.topology=Topology::series;
 auto& t=z.request.thermal;
 Ratio* fields[]={&z.request.voltage.volts,&z.request.duration.seconds,&t.left.conductivity,&t.left.area,&t.left.thickness,&t.right.conductivity,&t.right.area,&t.right.thickness,&t.contact};
 unsigned off=8+C::SIZE;
 for(auto p:fields){*p={M::get(w.bytes+off),M::get(w.bytes+off+8)};off+=16;}
 Wire canonical{};if(off!=BODY||!encode(z,canonical)||!same(w,canonical))return false;out=z;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};return decode(a,x)&&decode(b,y)&&M::H::equal(seal(a),trusted)&&x.frame.generation!=~0ULL&&y.frame.generation==x.frame.generation+1&&M::H::equal(y.frame.previous,trusted);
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
inline M::Publication persist(const wchar_t* path,const Wire& next,const wchar_t* prior_path,const Wire* prior,const C::Digest* trusted){
 Record z{};if(!path||!*path||!decode(next,z))return M::Publication::invalid;
 if(prior){if(!trusted||!linked(*prior,*trusted,next)||observe(prior_path,*prior)!=M::Publication::observed)return M::Publication::conflict;}
 else if(z.frame.generation!=1||prior_path||trusted)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;return ok?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
// R23 chain starts at generation one; embedded R21 bytes are a new frame, not a migrated historical receipt.
}
