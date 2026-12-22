#pragma once
// SPDX-License-Identifier: 0BSD
#include "UNIFIED_MODAL_R29.hpp"
namespace milletstoned::lot40::custody {
namespace P=lot38::custody;namespace Q=lot37::custody;namespace C=lot32::custody;namespace M=lot18;
using Cursor=P::Cursor;using Reader=P::Reader;
// R29 chain embeds an R27-format material/workload record, not an R28
// record: R28 assumes equal alternative GOLD traces, R29 splits one budget.
// Historical R27/R28 chains remain independent and immutable.
inline constexpr unsigned ALLOCATION=8*8+32,PATH=16+H::COUNT*40,SHADER=POINTS*16,CONTACT=EDGES*24+24;
inline constexpr unsigned DESIGN=ALLOCATION+PATH+SHADER+CONTACT+32+48;
inline constexpr unsigned BODY=80+DESIGN+P::SIZE,SIZE=BODY+32;
static_assert(ALLOCATION==96&&PATH==2096&&SHADER==576&&CONTACT==864&&DESIGN==3712&&BODY==7152&&SIZE==7184);
struct Wire{M::B bytes[SIZE]{};};
struct Record{U generation{};C::Digest previous{},tests{};Model design{};Ratio tangent{},offset{};P::Record workload{};};
constexpr bool same_contact(const Contact& a,const Contact& b){
 if(a.lower_contact!=b.lower_contact||a.upper_total!=b.upper_total||a.meets_half!=b.meets_half)return false;
 for(unsigned i=0;i<EDGES;++i)if(a.edge[i].lower!=b.edge[i].lower||a.edge[i].upper!=b.edge[i].upper||a.edge[i].processor_line!=b.edge[i].processor_line)return false;return true;
}
constexpr bool put_allocation(Cursor& c,const Allocation& a){
 return c.word(a.blue)&&c.word(a.per_blob)&&c.word(a.gold)&&c.word(a.foundation)&&c.word(a.stratification)&&c.word(a.kerning)&&c.word(a.clock_hz)&&c.word(static_cast<U>(a.conductor))&&c.ratio(a.shader_gold)&&c.ratio(a.processor_gold);
}
constexpr bool get_allocation(Reader& c,Allocation& a){
 U material{};if(!c.word(a.blue)||!c.word(a.per_blob)||!c.word(a.gold)||!c.word(a.foundation)||!c.word(a.stratification)||!c.word(a.kerning)||!c.word(a.clock_hz)||!c.word(material)||material!=0||!c.ratio(a.shader_gold)||!c.ratio(a.processor_gold))return false;
 a.conductor=Conductor::palladium_doped_copper_proposed;return allocation_valid(a);
}
constexpr bool put_design(Cursor& c,const Record& r){
 const auto& d=r.design;
 if(!put_allocation(c,d.resources)||!H::custody::put_point(c,d.processor.start))return false;
 for(const auto& a:d.processor.command)if(!c.word(static_cast<U>(a.kind))||!H::custody::put_point(c,a.control)||!H::custody::put_point(c,a.end))return false;
 for(auto p:d.underscore.p)if(!H::custody::put_point(c,p))return false;
 for(const auto& e:d.contact.edge)if(!c.word(e.lower)||!c.word(e.upper)||!c.word(e.processor_line))return false;
 return c.word(d.contact.lower_contact)&&c.word(d.contact.upper_total)&&c.word(d.contact.meets_half)&&
 c.ratio(d.original_stroke.radius)&&c.word(static_cast<U>(d.original_stroke.envelope))&&c.word(d.original_stroke.contained)&&c.ratio(KERNING)&&c.ratio(r.tangent)&&c.ratio(r.offset);
}
constexpr bool get_design(Reader& c,Record& r){
 auto& d=r.design;if(!get_allocation(c,d.resources)||!H::custody::get_point(c,d.processor.start))return false;
 for(auto& a:d.processor.command){U k{};if(!c.word(k)||k>1||!H::custody::get_point(c,a.control)||!H::custody::get_point(c,a.end))return false;a.kind=static_cast<H::Kind>(k);}
 for(auto& p:d.underscore.p)if(!H::custody::get_point(c,p))return false;
 for(auto& e:d.contact.edge){U j{};if(!c.word(e.lower)||!c.word(e.upper)||!c.word(j)||j>H::COUNT)return false;e.processor_line=static_cast<unsigned>(j);}
 U half{},envelope{},contained{};Ratio coefficient{};
 if(!c.word(d.contact.lower_contact)||!c.word(d.contact.upper_total)||!c.word(half)||half>1||!c.ratio(d.original_stroke.radius)||!c.word(envelope)||envelope!=0||!c.word(contained)||contained>1||!c.ratio(coefficient)||!O::equal(coefficient,KERNING)||!c.ratio(r.tangent)||!c.ratio(r.offset))return false;
 d.contact.meets_half=half!=0;d.original_stroke.envelope=H::custody::Envelope::original;d.original_stroke.contained=contained!=0;return true;
}
constexpr bool encode(const Record& r,Wire& out){
 P::Wire inner{};Contact full{};Ratio offset{};Step next{};
 if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||
 r.workload.generation!=r.generation||!M::H::equal(r.tests,r.workload.tests)||!P::encode(r.workload,inner)||
 !valid(r.design)||!calci_contact(r.design.underscore,r.design.processor,full)||!same_contact(full,r.design.contact)||
 !O::equal(r.workload.unit,{r.design.resources.per_blob,1})||!P::same_model(r.design.blue,r.workload.material)||
 !kerning_offset(r.tangent,offset)||!O::equal(offset,r.offset)||
 !advance(r.design,r.workload.workload.before,r.workload.workload.request,next)||!Q::same_result(next.workload,r.workload.workload.witness))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};if(!c.word(0x554e494600000029ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!put_design(c,r)||c.off!=80+DESIGN||BODY-c.off!=P::SIZE)return false;
 for(unsigned i=0;i<P::SIZE;++i)w.bytes[c.off+i]=inner.bytes[i];
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};if(!c.word(tag)||tag!=0x554e494600000029ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 if(!get_design(c,r)||c.off!=80+DESIGN||BODY-c.off!=P::SIZE)return false;
 P::Wire inner{};for(unsigned i=0;i<P::SIZE;++i)inner.bytes[i]=w.bytes[c.off+i];
 if(!P::decode(inner,r.workload))return false;r.design.blue=r.workload.material;
 Wire canonical{};if(!encode(r,canonical)||!same(w,canonical))return false;out=r;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};P::Wire px{},py{};
 if(!decode(a,x)||!decode(b,y)||!M::H::equal(seal(a),trusted)||x.generation==~0ULL||y.generation!=x.generation+1||!M::H::equal(y.previous,trusted))return false;
 for(unsigned i=80;i<80+DESIGN;++i)if(a.bytes[i]!=b.bytes[i])return false;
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
// Trusted private directory, single writer, external authenticated seal; no crash durability claim.
}
