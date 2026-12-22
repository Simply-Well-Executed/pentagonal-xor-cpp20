#pragma once
// SPDX-License-Identifier: 0BSD
#include "ANTLION_R25.hpp"
#include "PENTA_OHM_CUSTODY_R24.hpp"
namespace milletstoned::lot36::custody {
namespace C=lot32::custody;namespace M=lot18;
inline constexpr unsigned STORAGE=2*(8+6*16)+2*16;
inline constexpr unsigned STATE=16+STORAGE+2*16;
inline constexpr unsigned REQUEST=40+STORAGE+9*16;
inline constexpr unsigned BODY=80+STATE+REQUEST,SIZE=BODY+32;
struct Wire {M::B bytes[SIZE]{};};
struct Record {U generation{};C::Digest previous{},tests{};State before{};Request request{};};
struct Cursor {
 M::B* p;unsigned off{},cap;
 constexpr bool word(U n){if(off>cap||cap-off<8)return false;M::put(p+off,n);off+=8;return true;}
 constexpr bool ratio(Ratio r){Ratio z{};return O::reduce(r,z)&&word(z.n)&&word(z.d);}
};
struct Reader {
 const M::B* p;unsigned off{},cap;
 constexpr bool word(U& n){if(off>cap||cap-off<8)return false;n=M::get(p+off);off+=8;return true;}
 constexpr bool ratio(Ratio& r){return word(r.n)&&word(r.d)&&r.d;}
};
constexpr bool put_storage(Cursor& c,const Storage& s){
 for(const auto& cat:s.cats){
 if(!L::permitted(L::Component::capacitor,cat.bank.topology)||!c.word(static_cast<U>(cat.bank.topology)))return false;
 for(const auto& cell:cat.bank.cells)if(!c.ratio(cell.farads))return false;
 if(!c.ratio(cat.voltage.volts))return false;
 }
 return c.ratio(s.coil.henries)&&c.ratio(s.coil.current.amperes);
}
constexpr bool get_storage(Reader& c,Storage& s){
 for(auto& cat:s.cats){U t{};if(!c.word(t)||t>1)return false;cat.bank.topology=static_cast<L::Topology>(t);
 for(auto& cell:cat.bank.cells)if(!c.ratio(cell.farads))return false;
 if(!c.ratio(cat.voltage.volts))return false;}
 return c.ratio(s.coil.henries)&&c.ratio(s.coil.current.amperes);
}
constexpr bool put_state(Cursor& c,const State& s){
 return static_cast<U>(s.mode)<=4&&c.word(s.tick)&&c.word(static_cast<U>(s.mode))&&put_storage(c,s.store)&&c.ratio(s.thermal.rise.kelvin)&&c.ratio(s.thermal.rejected.joules);
}
constexpr bool get_state(Reader& c,State& s){
 U mode{};if(!c.word(s.tick)||!c.word(mode)||mode>4)return false;s.mode=static_cast<Mode>(mode);
 return get_storage(c,s.store)&&c.ratio(s.thermal.rise.kelvin)&&c.ratio(s.thermal.rejected.joules);
}
constexpr bool put_request(Cursor& c,const Request& r){
 return c.word(static_cast<U>(r.mode))&&c.word(r.tick)&&c.word(r.work.load_present)&&c.word(r.short_detected)&&c.word(static_cast<U>(r.resistor))&&put_storage(c,r.next)&&
 c.ratio(r.dog.coupling)&&c.ratio(r.transfer.incoming.joules)&&c.ratio(r.transfer.outgoing.joules)&&c.ratio(r.transfer.loss.joules)&&c.ratio(r.work.useful.joules)&&
 c.ratio(r.thermal.capacity.joules_per_kelvin)&&c.ratio(r.thermal.resistance.kelvin_per_watt)&&c.ratio(r.thermal.input.watts)&&c.ratio(r.thermal.dt.seconds);
}
constexpr bool get_request(Reader& c,Request& r){
 U mode{},load{},fault{},res{};if(!c.word(mode)||mode>4||!c.word(r.tick)||!c.word(load)||load>1||!c.word(fault)||fault>1||!c.word(res)||res>1)return false;
 r.mode=static_cast<Mode>(mode);r.work.load_present=load!=0;r.short_detected=fault!=0;r.resistor=static_cast<L::Topology>(res);
 return get_storage(c,r.next)&&c.ratio(r.dog.coupling)&&c.ratio(r.transfer.incoming.joules)&&c.ratio(r.transfer.outgoing.joules)&&c.ratio(r.transfer.loss.joules)&&c.ratio(r.work.useful.joules)&&
 c.ratio(r.thermal.capacity.joules_per_kelvin)&&c.ratio(r.thermal.resistance.kelvin_per_watt)&&c.ratio(r.thermal.input.watts)&&c.ratio(r.thermal.dt.seconds);
}
constexpr bool encode(const Record& r,Wire& out){
 State z{};if(!r.generation||!M::nonzero(r.tests)||(r.generation==1?M::nonzero(r.previous):!M::nonzero(r.previous))||!reconcile(r.before,r.request,z))return false;
 Wire w{};Cursor c{w.bytes,0,BODY};
 if(!c.word(0x414e544c00000025ULL)||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){w.bytes[16+i]=r.previous.bytes[i];w.bytes[48+i]=r.tests.bytes[i];}c.off=80;
 if(!put_state(c,r.before)||!put_request(c,r.request)||c.off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 Reader c{w.bytes,0,BODY};U tag{};Record r{};
 if(!c.word(tag)||tag!=0x414e544c00000025ULL||!c.word(r.generation))return false;
 for(unsigned i=0;i<32;++i){r.previous.bytes[i]=w.bytes[16+i];r.tests.bytes[i]=w.bytes[48+i];}c.off=80;
 Wire canonical{};if(!get_state(c,r.before)||!get_request(c,r.request)||c.off!=BODY||!encode(r,canonical)||!same(w,canonical))return false;
 out=r;return true;
}
constexpr bool same_state(const State& a,const State& b){
 M::B x[STATE]{},y[STATE]{};Cursor c{x,0,STATE},d{y,0,STATE};
 if(!put_state(c,a)||!put_state(d,b)||c.off!=STATE||d.off!=STATE)return false;
 for(unsigned i=0;i<STATE;++i)if(x[i]!=y[i])return false;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};State next{};
 return decode(a,x)&&decode(b,y)&&M::H::equal(seal(a),trusted)&&x.generation!=~0ULL&&y.generation==x.generation+1&&M::H::equal(y.previous,trusted)&&reconcile(x.before,x.request,next)&&same_state(next,y.before)&&O::equal(x.request.thermal.capacity.joules_per_kelvin,y.request.thermal.capacity.joules_per_kelvin);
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
// Separate R25 accepted-transfer chain; protection events and physical durability remain unqualified.
}
