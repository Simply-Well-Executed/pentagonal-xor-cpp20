#pragma once
// SPDX-License-Identifier: 0BSD
#include "UZUMAKI_GEOMETRY_R28.hpp"
#include "ZORQPUTINA_CUSTODY_R27.hpp"
namespace milletstoned::lot39::custody {
namespace P=lot38::custody;namespace C=lot32::custody;namespace M=lot18;
using Cursor=P::Cursor;using Reader=P::Reader;
// Round stroke envelope in logical coordinates only. Original BLOB bounds
// remain authoritative; padded bounds are a distinct exploratory presentation.
enum class Envelope:U {original,padded};
struct Containment{Ratio radius{};Envelope envelope{};bool contained=false;};
constexpr bool point_clear(Point p,Ratio radius,Envelope e){
 if(e!=Envelope::original&&e!=Envelope::padded)return false;
 const long long pad=e==Envelope::padded?2:0;
 const long long gaps[]={p.x-(9-pad),(351+pad)-p.x,p.y-(138-pad),(208+pad)-p.y};
 if(!K::positive(radius))return false;
 for(auto gap:gaps){if(gap<0)return false;U q=radius.n/radius.d,rem=radius.n%radius.d;
 if(q>static_cast<U>(gap)||(q==static_cast<U>(gap)&&rem))return false;}
 return true;
}
constexpr bool containment(const Path& p,Ratio radius,Envelope e,Containment& out){
 if(!canonical(p)||!K::positive(radius)||(e!=Envelope::original&&e!=Envelope::padded))return false;
 bool ok=point_clear(p.start,radius,e);
 for(const auto& cmd:p.command)ok=point_clear(cmd.control,radius,e)&&point_clear(cmd.end,radius,e)&&ok;
 // Convex eroded rectangle contains every Bezier control hull and round stroke.
 // Failure is a failed conservative certificate, not general proof of leakage.
 out={radius,e,ok};return true;
}
inline constexpr unsigned PATH=16+COUNT*40,DESIGN=64+PATH+16+16;
inline constexpr unsigned BODY=80+DESIGN+64+P::SIZE,SIZE=BODY+32;
static_assert(PATH==2096&&DESIGN==2192&&BODY==5696&&SIZE==5728);
struct Wire{M::B bytes[SIZE]{};};
struct Record{U generation{};C::Digest previous{},tests{};Model design{};Containment stroke{};
 uzumaki::Input electrical{};uzumaki::Witness electrical_witness{};P::Record workload{};};
constexpr bool put_point(Cursor& c,Point p){return inside(p)&&c.word(static_cast<U>(p.x))&&c.word(static_cast<U>(p.y));}
constexpr bool get_point(Reader& c,Point& p){U x{},y{};if(!c.word(x)||!c.word(y)||x>351||y>208)return false;p={static_cast<long long>(x),static_cast<long long>(y)};return inside(p);}
constexpr bool put_design(Cursor& c,const Record& r){
 const auto& b=r.design.budget;const auto& p=r.design.processor;
 if(!c.ratio(b.blob_unit)||!c.ratio(b.blue_total)||!c.ratio(b.shader_trace)||!c.ratio(b.processor_trace)||!put_point(c,p.start))return false;
 for(const auto& a:p.command)if(!c.word(static_cast<U>(a.kind))||!put_point(c,a.control)||!put_point(c,a.end))return false;
 return c.ratio(r.stroke.radius)&&c.word(static_cast<U>(r.stroke.envelope))&&c.word(r.stroke.contained);
}
constexpr bool get_design(Reader& c,Record& r){
 auto& b=r.design.budget;auto& p=r.design.processor;
 if(!c.ratio(b.blob_unit)||!c.ratio(b.blue_total)||!c.ratio(b.shader_trace)||!c.ratio(b.processor_trace)||!get_point(c,p.start))return false;
 for(auto& a:p.command){U k{};if(!c.word(k)||k>1||!get_point(c,a.control)||!get_point(c,a.end))return false;a.kind=static_cast<Kind>(k);}
 U e{},ok{};if(!c.ratio(r.stroke.radius)||!c.word(e)||e>1||!c.word(ok)||ok>1)return false;
 r.stroke.envelope=static_cast<Envelope>(e);r.stroke.contained=ok!=0;return true;
}
constexpr bool encode(const Record& r,Wire& out){
 P::Wire inner{};Containment check{};
 if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||
 r.workload.generation!=r.generation||!M::H::equal(r.tests,r.workload.tests)||!P::encode(r.workload,inner)||
 !calcu(r.design)||!O::equal(r.design.budget.blob_unit,r.workload.unit)||!P::same_model(r.design.shader,r.workload.material)||
 !containment(r.design.processor,r.stroke.radius,r.stroke.envelope,check)||check.contained!=r.stroke.contained||
 !uzumaki::calcu(r.electrical,r.electrical_witness))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};if(!c.word(0x4954534f00000028ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!put_design(c,r)||c.off!=80+DESIGN||
 !c.ratio(r.electrical.frequency_hz)||!c.ratio(r.electrical.reference_length_m)||
 !c.ratio(r.electrical_witness.wavelength_m)||!c.ratio(r.electrical_witness.electrical_length_cycles)||BODY-c.off!=P::SIZE)return false;
 for(unsigned i=0;i<P::SIZE;++i)w.bytes[c.off+i]=inner.bytes[i];
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};if(!c.word(tag)||tag!=0x4954534f00000028ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 if(!get_design(c,r)||c.off!=80+DESIGN||!c.ratio(r.electrical.frequency_hz)||!c.ratio(r.electrical.reference_length_m)||
 !c.ratio(r.electrical_witness.wavelength_m)||!c.ratio(r.electrical_witness.electrical_length_cycles)||BODY-c.off!=P::SIZE)return false;
 P::Wire inner{};for(unsigned i=0;i<P::SIZE;++i)inner.bytes[i]=w.bytes[c.off+i];
 if(!P::decode(inner,r.workload))return false;r.design.shader=r.workload.material;
 Wire canonical_wire{};if(!encode(r,canonical_wire)||!same(w,canonical_wire))return false;out=r;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};P::Wire px{},py{};
 if(!decode(a,x)||!decode(b,y)||!M::H::equal(seal(a),trusted)||x.generation==~0ULL||y.generation!=x.generation+1||!M::H::equal(y.previous,trusted))return false;
 for(unsigned i=80;i<80+DESIGN+64;++i)if(a.bytes[i]!=b.bytes[i])return false;
 return P::encode(x.workload,px)&&P::encode(y.workload,py)&&P::linked(px,P::seal(px),py);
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
// Trusted private directory, single writer, external authenticated seal; no physical durability claim.
}
