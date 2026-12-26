#pragma once
// SPDX-License-Identifier: 0BSD
#include "ZORQPUTINA_R27.hpp"
#include "SLEIGH_CUSTODY_R26.hpp"
namespace milletstoned::lot38::custody {
namespace P=lot37::custody;namespace C=lot32::custody;namespace M=lot18;
using Cursor=P::Cursor;using Reader=P::Reader;
// R27 historical geometry only. Continuous English inscription is a distinct pending revision.
inline constexpr unsigned MODEL=16+9*(8+8+16+48),BODY=80+16+MODEL+P::SIZE,SIZE=BODY+32;
static_assert(MODEL==736&&SIZE==3360);
struct Wire{M::B bytes[SIZE]{};};
struct Record{U generation{};C::Digest previous{},tests{};Ratio unit{};Model material{};P::Record workload{};};
constexpr bool put_point(Cursor& c,Point p){
 if(p.x<0||p.x>18||p.y< -1||p.y>1)return false;
 return c.word(static_cast<U>(p.x))&&c.word(static_cast<U>(p.y+1));
}
constexpr bool get_point(Reader& c,Point& p){
 U x{},y{};if(!c.word(x)||!c.word(y)||x>18||y>2)return false;
 p={static_cast<long long>(x),static_cast<long long>(y)-1};return true;
}
constexpr bool put_model(Cursor& c,const Model& m){
 if(!c.ratio(m.total))return false;
 for(const auto& b:m.blobs){
 U name=0;for(unsigned j=0;j<6;++j)name|=static_cast<U>(static_cast<unsigned char>(b.name[j]))<<(8*j);
 if(!c.word(b.id)||!c.word(name)||!c.ratio(b.material)||!put_point(c,b.trace.start)||!put_point(c,b.trace.control)||!put_point(c,b.trace.end))return false;
 }return true;
}
constexpr bool get_model(Reader& c,Model& m){
 if(!c.ratio(m.total))return false;
 for(auto& b:m.blobs){
 U id{},name{};if(!c.word(id)||id>8||!c.word(name)||(name>>48))return false;b.id=static_cast<unsigned>(id);
 for(unsigned j=0;j<6;++j){const U v=(name>>(8*j))&255;if(v>127)return false;b.name[j]=static_cast<char>(v);}
 if(!c.ratio(b.material)||!get_point(c,b.trace.start)||!get_point(c,b.trace.control)||!get_point(c,b.trace.end))return false;
 }return true;
}
constexpr bool same_model(const Model& a,const Model& b){
 M::B x[MODEL]{},y[MODEL]{};Cursor c{x,0,MODEL},d{y,0,MODEL};
 if(!put_model(c,a)||!put_model(d,b)||c.off!=MODEL||d.off!=MODEL)return false;
 for(unsigned i=0;i<MODEL;++i)if(x[i]!=y[i])return false;return true;
}
constexpr bool encode(const Record& r,Wire& out){
 P::Wire inner{};Step z{};
 if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||
 r.workload.generation!=r.generation||!M::H::equal(r.tests,r.workload.tests)||!P::encode(r.workload,inner)||
 !advance(r.unit,r.material,r.workload.before,r.workload.request,z)||!same_model(z.material,r.material)||!P::same_result(z.workload,r.workload.witness))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};if(!c.word(0x5a4f525100000027ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!c.ratio(r.unit)||!put_model(c,r.material)||BODY-c.off!=P::SIZE)return false;
 for(unsigned i=0;i<P::SIZE;++i)w.bytes[c.off+i]=inner.bytes[i];
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};if(!c.word(tag)||tag!=0x5a4f525100000027ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 if(!c.ratio(r.unit)||!get_model(c,r.material)||BODY-c.off!=P::SIZE)return false;
 P::Wire inner{};for(unsigned i=0;i<P::SIZE;++i)inner.bytes[i]=w.bytes[c.off+i];
 Wire canonical{};if(!P::decode(inner,r.workload)||!encode(r,canonical)||!same(w,canonical))return false;out=r;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};P::Wire px{},py{};
 return decode(a,x)&&decode(b,y)&&M::H::equal(seal(a),trusted)&&x.generation!=~0ULL&&y.generation==x.generation+1&&M::H::equal(y.previous,trusted)&&
 O::equal(x.unit,y.unit)&&same_model(x.material,y.material)&&P::encode(x.workload,px)&&P::encode(y.workload,py)&&P::linked(px,P::seal(px),py);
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
// Trusted private directory, single writer, externally authenticated head seal; no crash durability claim.
}
