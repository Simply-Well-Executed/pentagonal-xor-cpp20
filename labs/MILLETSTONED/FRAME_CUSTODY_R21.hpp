#pragma once
// SPDX-License-Identifier: 0BSD
#include "PENTAGONAL_XOR_R21.hpp"
#include "../../include/BOOLEANSTAR_SHA256.hpp"
namespace milletstoned::lot32::custody {
namespace M=lot18;namespace F=lot22;namespace Q=BOOLEANSTAR::SHA256;
using B=M::B;using Digest=M::H::Digest;
inline constexpr unsigned BODY=96+80+64+24+5*(32+10*32),SIZE=BODY+32;
static_assert(BODY==2024&&SIZE==2056);
struct Wire {B bytes[SIZE]{};};
struct Record {U generation{};Digest previous{},tests{};Frame frame{};};
constexpr bool dual(const B* p,unsigned n,Digest& out){
 Digest a{},b{};Q::Stream q;
 if(!M::hash(p,n,a)||!q.update(p,n)||!q.finish(b)||!M::H::equal(a,b))return false;
 out=a;return true;
}
constexpr bool encode(const Record& e,Wire& out){
 if(!e.generation||!M::nonzero(e.tests)||(e.generation==1?M::nonzero(e.previous):!M::nonzero(e.previous))||!reconcile(e.frame))return false;
 const auto& f=e.frame;Ratio phase{};
 if(!lot30::encode(f.modulation,f.symbol,phase))return false;
 Wire w{};unsigned off=0;
 auto word=[&](U v){if(off>BODY||BODY-off<8)return false;M::put(w.bytes+off,v);off+=8;return true;};
 const U fields[]={0x50584f5200000021ULL,e.generation,150,5,f.angular_pitch.value.n,f.angular_pitch.value.d,
 f.time.total,f.time.next,f.modulation,f.symbol,phase.n,phase.d};
 for(auto v:fields){if(!word(v))return false;}
 for(auto v:f.time.count){if(!word(v))return false;}
 for(auto v:f.bond){if(!word(v))return false;}
 if(off>BODY||BODY-off<64)return false;
 for(unsigned i=0;i<32;++i){w.bytes[off+i]=e.previous.bytes[i];w.bytes[off+32+i]=e.tests.bytes[i];}off+=64;
 const U parent[]={f.hydro.zed,static_cast<U>(f.hydro.radians_n),static_cast<U>(f.hydro.radians_d)};
 for(auto v:parent){if(!word(v))return false;}
 for(const auto& child:f.hydro.children){
 const U meta[]={child.id,child.model.zed,static_cast<U>(child.model.radians_n),static_cast<U>(child.model.radians_d)};
 for(auto v:meta){if(!word(v))return false;}
 for(const auto& pair:child.model.stars){
 const F::Head heads[]={pair.p,pair.q};
 for(const auto& h:heads){
 const U words[]={h.id,static_cast<U>(h.polarity),h.qualified?1ULL:0ULL,static_cast<U>(h.payload)};
 for(auto v:words){if(!word(v))return false;}
 }}}
 if(off!=BODY)return false;
 Digest seal{};if(!dual(w.bytes,BODY,seal))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=seal.bytes[i];
 out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr Digest seal(const Wire& w){Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr long long signed_word(U v){
 return v<=0x7fffffffffffffffULL?static_cast<long long>(v):-1-static_cast<long long>(~v);
}
constexpr bool decode(const Wire& w,Record& out){
 if(M::get(w.bytes)!=0x50584f5200000021ULL||M::get(w.bytes+16)!=150||M::get(w.bytes+24)!=5)return false;
 Digest d{};if(!dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Record e{};auto& f=e.frame;e.generation=M::get(w.bytes+8);
 f.angular_pitch.value={M::get(w.bytes+32),M::get(w.bytes+40)};
 f.time.total=M::get(w.bytes+48);
 const U next=M::get(w.bytes+56),mod=M::get(w.bytes+64),sym=M::get(w.bytes+72);
 if(next>5||mod>16||sym>15)return false;
 f.time.next=static_cast<unsigned>(next);f.modulation=static_cast<unsigned>(mod);f.symbol=static_cast<unsigned>(sym);
 f.phase={M::get(w.bytes+80),M::get(w.bytes+88)};
 unsigned off=96;
 for(auto& v:f.time.count){v=M::get(w.bytes+off);off+=8;}
 for(auto& v:f.bond){const U n=M::get(w.bytes+off);if(n>7)return false;v=static_cast<unsigned>(n);off+=8;}
 for(unsigned i=0;i<32;++i){e.previous.bytes[i]=w.bytes[off+i];e.tests.bytes[i]=w.bytes[off+32+i];}off+=64;
 if(M::get(w.bytes+off)!=0||M::get(w.bytes+off+8)!=99||M::get(w.bytes+off+16)!=1)return false;
 f.hydro.radians_n=99;f.hydro.radians_d=1;off+=24;
 for(unsigned c=0;c<5;++c){
 auto& child=f.hydro.children[c];
 if(M::get(w.bytes+off)!=c+1||M::get(w.bytes+off+8)!=0||M::get(w.bytes+off+16)!=99||M::get(w.bytes+off+24)!=1)return false;
 child.id=c+1;child.model.radians_n=99;child.model.radians_d=1;off+=32;
 for(unsigned i=0;i<5;++i)for(unsigned k=0;k<2;++k){
 auto& pair=child.model.stars[i];auto& h=k?pair.q:pair.p;
 if(M::get(w.bytes+off)!=i+1||M::get(w.bytes+off+8)!=k||M::get(w.bytes+off+16)!=1)return false;
 h={i+1,k?F::Polarity::q:F::Polarity::p,true,signed_word(M::get(w.bytes+off+24))};off+=32;
 }}
 Wire canonical{};if(off!=BODY||!encode(e,canonical)||!same(w,canonical))return false;
 out=e;return true;
}
constexpr bool linked(const Wire& prior,const Digest& trusted,const Wire& next){
 Record a{},b{};
 return decode(prior,a)&&decode(next,b)&&M::H::equal(seal(prior),trusted)&&a.generation!=~0ULL&&b.generation==a.generation+1&&M::H::equal(b.previous,trusted);
}
enum class Recovery {invalid,partial,verified};
constexpr Recovery recover(const Wire& expected,const B* bytes,unsigned n,Record& out){
 Record z{};if(n>SIZE||(!bytes&&n)||!decode(expected,z))return Recovery::invalid;
 for(unsigned i=0;i<n;++i)if(bytes[i]!=expected.bytes[i])return Recovery::invalid;
 if(n!=SIZE)return Recovery::partial;
 out=z;return Recovery::verified;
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
inline M::Publication persist(const wchar_t* path,const Wire& next,const wchar_t* prior_path,const Wire* prior,const Digest* trusted){
 Record e{};if(!path||!*path||!decode(next,e))return M::Publication::invalid;
 if(prior){if(!trusted||!linked(*prior,*trusted,next)||observe(prior_path,*prior)!=M::Publication::observed)return M::Publication::conflict;}
 else if(e.generation!=1||prior_path||trusted)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){const auto err=GetLastError();return err==ERROR_FILE_EXISTS||err==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;
 return ok?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
}
