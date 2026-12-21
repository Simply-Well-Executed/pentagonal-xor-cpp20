#pragma once
// SPDX-License-Identifier: 0BSD
#include "KORACK_TRANSIENT_R24.hpp"
#include "ELECTROTHERMAL_CUSTODY_R23.hpp"
namespace milletstoned::lot35::custody {
namespace P=lot34::custody;namespace C=lot32::custody;namespace M=lot18;
inline constexpr unsigned BODY=16+P::SIZE+12*16,SIZE=BODY+32;
static_assert(BODY==2448&&SIZE==2480);
struct Wire {M::B bytes[SIZE]{};};
struct Record {P::Record frame{};Bank capacitors{};L::Voltage voltage{};ThermalState before{};ThermalStep thermal{};};
constexpr bool encode(const Record& r,Wire& out){
 P::Wire inner{};BankResult b{};ThermalState t{};
 if(!P::encode(r.frame,inner)||!bank(r.capacitors,r.voltage,b)||!step(r.before,r.thermal,t))return false;
 Wire w{};M::put(w.bytes,0x50454e5400000024ULL);
 M::put(w.bytes+8,r.capacitors.topology==L::Topology::series?0:1);
 for(unsigned i=0;i<P::SIZE;++i)w.bytes[16+i]=inner.bytes[i];
 const Ratio fields[]={r.capacitors.cells[0].farads,r.capacitors.cells[1].farads,r.capacitors.cells[2].farads,r.capacitors.cells[3].farads,r.capacitors.cells[4].farads,
 r.voltage.volts,r.before.rise.kelvin,r.before.rejected.joules,r.thermal.capacity.joules_per_kelvin,r.thermal.resistance.kelvin_per_watt,r.thermal.input.watts,r.thermal.dt.seconds};
 unsigned off=16+P::SIZE;
 for(auto v:fields){Ratio z{};if(!O::reduce(v,z)||off>BODY||BODY-off<16)return false;M::put(w.bytes+off,z.n);M::put(w.bytes+off+8,z.d);off+=16;}
 if(off!=BODY)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];out=w;return true;
}
constexpr bool same(const Wire& a,const Wire& b){for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;}
constexpr C::Digest seal(const Wire& w){C::Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;}
constexpr bool decode(const Wire& w,Record& out){
 if(M::get(w.bytes)!=0x50454e5400000024ULL||M::get(w.bytes+8)>1)return false;
 C::Digest d{};if(!C::dual(w.bytes,BODY,d)||!M::H::equal(d,seal(w)))return false;
 P::Wire inner{};for(unsigned i=0;i<P::SIZE;++i)inner.bytes[i]=w.bytes[16+i];
 Record z{};if(!P::decode(inner,z.frame))return false;
 z.capacitors.topology=M::get(w.bytes+8)?L::Topology::parallel:L::Topology::series;
 Ratio* fields[]={&z.capacitors.cells[0].farads,&z.capacitors.cells[1].farads,&z.capacitors.cells[2].farads,&z.capacitors.cells[3].farads,&z.capacitors.cells[4].farads,
 &z.voltage.volts,&z.before.rise.kelvin,&z.before.rejected.joules,&z.thermal.capacity.joules_per_kelvin,&z.thermal.resistance.kelvin_per_watt,&z.thermal.input.watts,&z.thermal.dt.seconds};
 unsigned off=16+P::SIZE;
 for(auto p:fields){if(off>BODY||BODY-off<16)return false;*p={M::get(w.bytes+off),M::get(w.bytes+off+8)};off+=16;}
 Wire canonical{};if(off!=BODY||!encode(z,canonical)||!same(w,canonical))return false;out=z;return true;
}
constexpr bool linked(const Wire& a,const C::Digest& trusted,const Wire& b){
 Record x{},y{};ThermalState next{};
 return decode(a,x)&&decode(b,y)&&M::H::equal(seal(a),trusted)&&x.frame.frame.generation!=~0ULL&&y.frame.frame.generation==x.frame.frame.generation+1&&M::H::equal(y.frame.frame.previous,trusted)&&
 step(x.before,x.thermal,next)&&O::equal(next.rise.kelvin,y.before.rise.kelvin)&&O::equal(next.rejected.joules,y.before.rejected.joules)&&O::equal(x.thermal.capacity.joules_per_kelvin,y.thermal.capacity.joules_per_kelvin);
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
 else if(z.frame.frame.generation!=1||prior_path||trusted)return M::Publication::invalid;
 HANDLE h=CreateFileW(path,GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 DWORD n=0;LARGE_INTEGER zero{},size{};Wire back{};
 bool ok=M::plain(h)&&WriteFile(h,next.bytes,BODY,&n,nullptr)&&n==BODY&&FlushFileBuffers(h);
 if(ok)ok=WriteFile(h,next.bytes+BODY,32,&n,nullptr)&&n==32&&FlushFileBuffers(h);
 if(ok)ok=GetFileSizeEx(h,&size)&&size.QuadPart==SIZE&&SetFilePointerEx(h,zero,nullptr,FILE_BEGIN)&&ReadFile(h,back.bytes,SIZE,&n,nullptr)&&n==SIZE&&same(next,back);
 if(!CloseHandle(h))ok=false;return ok?M::Publication::observed:M::Publication::io_uncertain;
}
inline constexpr bool DURABILITY_QUALIFIED=false;
// R24 chain begins at generation one. Nested records are canonical snapshots, not migrated historical receipts.
// Capacitor and thermal inputs are independently supplied; no physical coupling or battery lifecycle is asserted.
// Trusted private directory, single writer, external authenticated seal required.
}
