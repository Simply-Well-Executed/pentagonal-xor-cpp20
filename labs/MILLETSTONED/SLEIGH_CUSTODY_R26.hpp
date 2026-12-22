#pragma once
// SPDX-License-Identifier: 0BSD
#include "SLEIGH_R26.hpp"
#include "ANTLION_CUSTODY_R25.hpp"
namespace milletstoned::lot37::custody {
namespace P=lot36::custody;namespace C=lot32::custody;namespace M=lot18;
using Cursor=P::Cursor;using Reader=P::Reader;
inline constexpr unsigned STATE=8+NODES*32,REQUEST=16+16+NODES*16+LINKS*6*16;
inline constexpr unsigned RESULT=STATE+(4+NODES+2*LINKS)*16+LINKS*48;
inline constexpr unsigned BODY=80+STATE+REQUEST+RESULT,SIZE=BODY+32;
static_assert(STATE==296&&REQUEST==944&&RESULT==1144&&SIZE==2496);
struct Wire{M::B bytes[SIZE]{};};
struct Record{U generation{};C::Digest previous{},tests{};State before{};Request request{};Result witness{};};
template<class X,class S> constexpr bool state(X& c,S& s){
 if(!c.word(s.tick))return false;
 for(auto& q:s.q)if(!c.ratio(q.backlog)||!c.ratio(q.capacity))return false;
 return true;
}
constexpr bool put_request(Cursor& c,const Request& r){
 if(!c.word(r.tick)||!c.word(r.links.count)||!c.ratio(r.offered))return false;
 for(auto v:r.service)if(!c.ratio(v))return false;
 for(unsigned i=0;i<LINKS;++i){const auto& g=r.grades[i];if(!c.ratio(r.links.efficiency[i])||!c.ratio(g.native)||!c.ratio(g.market)||!c.ratio(g.active)||!c.ratio(g.observed)||!c.ratio(r.airgap[i]))return false;}
 return true;
}
constexpr bool get_request(Reader& c,Request& r){
 U count{};if(!c.word(r.tick)||!c.word(count)||count!=LINKS||!c.ratio(r.offered))return false;r.links.count=LINKS;
 for(auto& v:r.service)if(!c.ratio(v))return false;
 for(unsigned i=0;i<LINKS;++i){auto& g=r.grades[i];if(!c.ratio(r.links.efficiency[i])||!c.ratio(g.native)||!c.ratio(g.market)||!c.ratio(g.active)||!c.ratio(g.observed)||!c.ratio(r.airgap[i]))return false;}
 return true;
}
constexpr bool put_result(Cursor& c,const Result& z){
 if(!state(c,z.next)||!c.ratio(z.admitted)||!c.ratio(z.backpressure)||!c.ratio(z.gold)||!c.ratio(z.rejected))return false;
 for(auto v:z.sent)if(!c.ratio(v))return false;
 for(unsigned i=0;i<LINKS;++i){const auto& f=z.ff[i];if(!c.ratio(z.blue[i])||!c.ratio(z.black[i])||!c.ratio(f.native_market_bips)||!c.ratio(f.market_observed_bips)||!c.word(f.allocation_review)||!c.word(f.performance_review))return false;}
 return true;
}
constexpr bool get_result(Reader& c,Result& z){
 if(!state(c,z.next)||!c.ratio(z.admitted)||!c.ratio(z.backpressure)||!c.ratio(z.gold)||!c.ratio(z.rejected))return false;
 for(auto& v:z.sent)if(!c.ratio(v))return false;
 for(unsigned i=0;i<LINKS;++i){auto& f=z.ff[i];U a{},b{};if(!c.ratio(z.blue[i])||!c.ratio(z.black[i])||!c.ratio(f.native_market_bips)||!c.ratio(f.market_observed_bips)||!c.word(a)||a>1||!c.word(b)||b>1)return false;f.allocation_review=a!=0;f.performance_review=b!=0;}
 return true;
}
constexpr bool same_result(const Result& a,const Result& b){
 M::B x[RESULT]{},y[RESULT]{};Cursor c{x,0,RESULT},d{y,0,RESULT};
 if(!put_result(c,a)||!put_result(d,b)||c.off!=RESULT||d.off!=RESULT)return false;
 for(unsigned i=0;i<RESULT;++i)if(x[i]!=y[i])return false;return true;
}
constexpr bool encode(const Record& r,Wire& out){
 Result z{};if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||!gruvernor(r.before,r.request,z)||!same_result(z,r.witness))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};if(!c.word(0x534c454900000026ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!state(c,r.before)||!put_request(c,r.request)||!put_result(c,r.witness)||c.off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};if(!c.word(tag)||tag!=0x534c454900000026ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 Wire canonical{};if(!state(c,r.before)||!get_request(c,r.request)||!get_result(c,r.witness)||c.off!=BODY||!encode(r,canonical)||!same(w,canonical))return false;out=r;return true;
}
constexpr bool same_state(const State& a,const State& b){
 if(a.tick!=b.tick)return false;for(unsigned i=0;i<NODES;++i)if(!O::equal(a.q[i].backlog,b.q[i].backlog)||!O::equal(a.q[i].capacity,b.q[i].capacity))return false;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};return decode(a,x)&&decode(b,y)&&M::H::equal(seal(a),trusted)&&x.generation!=~0ULL&&y.generation==x.generation+1&&M::H::equal(y.previous,trusted)&&same_state(x.witness.next,y.before);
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
 else if(z.generation!=1||prior_path||trusted)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;return ok?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
// Trusted private directory, single writer, external seal and test provenance required.
}
