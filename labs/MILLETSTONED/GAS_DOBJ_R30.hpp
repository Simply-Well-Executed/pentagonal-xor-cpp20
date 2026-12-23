// SPDX-License-Identifier: 0BSD
#pragma once
#include "GAS_AUX_PERSISTENCE_R30.hpp"
#include "GAS_QUALIFICATION_ARTIFACTS_R30.hpp"
namespace milletstoned::lot41::dobj {
// DEPARTMENT OF BUDGET JINGLE / ZZZigagizag.
// A distinct, complete state copy at each station of one frozen scenario.
// Not a replacement for the four original qualification receipts.
namespace P=lot41::custody;namespace C=lot32::custody;namespace M=lot18;
namespace A=qualification::artifacts;
using C::Digest;
enum class Station:U {model=1,custody=2,auxiliary=3,filesystem=4};
inline constexpr unsigned COUNT=4,BODY=56+P::SIZE,SIZE=BODY+32;
static_assert(SIZE==880&&COUNT*SIZE==3520);
struct Wire {M::B bytes[SIZE]{};};
struct Record {U run{};Station station{};Digest previous{};P::Wire state{};};
constexpr U get(const M::B* b) noexcept {
 U v=0;for(unsigned i=0;i<8;++i)v=(v<<8)|b[i];return v;
}
constexpr void put(M::B* b,U v) noexcept {
 for(unsigned i=0;i<8;++i)b[i]=static_cast<M::B>(v>>(56-8*i));
}
constexpr bool same(const Wire& a,const Wire& b) noexcept {
 for(unsigned i=0;i<SIZE;++i)if(a.bytes[i]!=b.bytes[i])return false;return true;
}
constexpr Digest seal(const Wire& w) noexcept {
 Digest d{};for(unsigned i=0;i<32;++i)d.bytes[i]=w.bytes[BODY+i];return d;
}
constexpr bool encode(const Record& r,Wire& out){
 const U station=static_cast<U>(r.station);P::Record decoded{};
 if(!r.run||station<1||station>COUNT||(station==1?M::nonzero(r.previous):!M::nonzero(r.previous))||
    !P::decode(r.state,decoded))return false;
 Wire w{};put(w.bytes,0x444f424a52333031ULL);put(w.bytes+8,r.run);put(w.bytes+16,station);
 for(unsigned i=0;i<32;++i)w.bytes[24+i]=r.previous.bytes[i];
 for(unsigned i=0;i<P::SIZE;++i)w.bytes[56+i]=r.state.bytes[i];
 Digest d{};if(!C::dual(w.bytes,BODY,d))return false;
 for(unsigned i=0;i<32;++i)w.bytes[BODY+i]=d.bytes[i];
 out=w;return true;
}
constexpr bool decode(const Wire& w,Record& out){
 if(get(w.bytes)!=0x444f424a52333031ULL)return false;
 Record r{};r.run=get(w.bytes+8);r.station=static_cast<Station>(get(w.bytes+16));
 for(unsigned i=0;i<32;++i)r.previous.bytes[i]=w.bytes[24+i];
 for(unsigned i=0;i<P::SIZE;++i)r.state.bytes[i]=w.bytes[56+i];
 Wire canonical{};if(!encode(r,canonical)||!same(w,canonical))return false;
 out=r;return true;
}
struct Ledger {unsigned count{};Wire copies[COUNT]{};};
constexpr bool prefix(const Ledger& l){
 if(l.count>COUNT)return false;
 Record first{};Digest previous{};
 for(unsigned i=0;i<l.count;++i){
  Record r{};if(!decode(l.copies[i],r)||static_cast<U>(r.station)!=i+1||
    !M::H::equal(r.previous,previous))return false;
  if(i==0)first=r;
  else if(r.run!=first.run||!P::same(r.state,first.state))return false;
  previous=seal(l.copies[i]);
 }
 return true;
}
constexpr bool append(Ledger& l,U run,Station station,const P::Wire& state){
 if(!prefix(l)||l.count==COUNT||static_cast<U>(station)!=l.count+1)return false;
 if(l.count){Record first{};if(!decode(l.copies[0],first)||first.run!=run||
   !P::same(first.state,state))return false;}
 Record r{run,station,l.count?seal(l.copies[l.count-1]):Digest{},state};
 Wire w{};if(!encode(r,w))return false;
 l.copies[l.count]=w;++l.count;return true;
}
struct Paths {const wchar_t* copies[COUNT]{};};
class Held {
 HANDLE h_[COUNT]{};
public:
 Held()=default;Held(const Held&)=delete;Held& operator=(const Held&)=delete;
 ~Held(){close();}
 bool close() noexcept {
  bool ok=true;for(auto& h:h_)if(h){if(!CloseHandle(h))ok=false;h=nullptr;}return ok;
 }
 bool read(unsigned i,const Wire& expected) const noexcept {
  if(i>=COUNT||!h_[i])return false;
  Wire back{};LARGE_INTEGER zero{},size{};DWORD n=0;
  return M::plain(h_[i])&&GetFileSizeEx(h_[i],&size)&&size.QuadPart==SIZE&&
   SetFilePointerEx(h_[i],zero,nullptr,FILE_BEGIN)&&ReadFile(h_[i],back.bytes,SIZE,&n,nullptr)&&
   n==SIZE&&same(back,expected);
 }
 bool hold(unsigned i,const wchar_t* path,const Wire& expected) noexcept {
  if(i>=COUNT||h_[i]||!A::fixed_path(path))return false;
  HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,
   FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
  if(h==INVALID_HANDLE_VALUE)return false;
  h_[i]=h;BY_HANDLE_FILE_INFORMATION x{};
  if(!M::plain(h)||!GetFileInformationByHandle(h,&x)||(!x.nFileIndexHigh&&!x.nFileIndexLow))return false;
  for(unsigned j=0;j<COUNT;++j)if(j!=i&&h_[j]){
   BY_HANDLE_FILE_INFORMATION y{};
   if(!GetFileInformationByHandle(h_[j],&y)||(!y.nFileIndexHigh&&!y.nFileIndexLow)||
      (x.dwVolumeSerialNumber==y.dwVolumeSerialNumber&&x.nFileIndexHigh==y.nFileIndexHigh&&
       x.nFileIndexLow==y.nFileIndexLow))return false;
  }
  return read(i,expected);
 }
 bool matches(unsigned i,const P::GasPublicationBridge& bridge) const noexcept {
  return i<COUNT&&h_[i]&&bridge.matches(h_[i]);
 }
};
// The supplied ledger is the expected, independently retained record.
// No external authentication or authority is inferred from self-consistency.
inline bool verify(const Ledger& l,const Paths& paths) noexcept {
 if(l.count!=COUNT||!prefix(l))return false;
 Held held;
 for(unsigned i=0;i<COUNT;++i)if(!held.hold(i,paths.copies[i],l.copies[i]))return false;
 for(unsigned i=0;i<COUNT;++i)if(!held.read(i,l.copies[i]))return false;
 return held.close();
}
// Caller chooses a trusted private local directory and serializes access.
// Verify all preceding retained copies before CREATE_NEW. Keep them live
// across the new publication and final identity/readback reconciliation.
// On any uncertainty preserve every file, do not retry, ledger unchanged.
inline M::Publication publish_next(Ledger& l,const Paths& paths,U run,Station station,const P::Wire& state) noexcept {
 Ledger candidate=l;
 if(!append(candidate,run,station,state)||!A::fixed_path(paths.copies[l.count]))return M::Publication::invalid;
 Held held;
 for(unsigned i=0;i<l.count;++i)if(!held.hold(i,paths.copies[i],l.copies[i]))return M::Publication::conflict;
 const unsigned i=l.count;const auto& w=candidate.copies[i];
 HANDLE h=CreateFileW(paths.copies[i],GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,
  FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE){auto e=GetLastError();return e==ERROR_FILE_EXISTS||e==ERROR_ALREADY_EXISTS?M::Publication::conflict:M::Publication::io_uncertain;}
 P::GasPublicationBridge bridge;DWORD n=0;
 bool ok=M::plain(h)&&WriteFile(h,w.bytes,SIZE,&n,nullptr)&&n==SIZE&&FlushFileBuffers(h)&&bridge.hold(paths.copies[i],h);
 if(!CloseHandle(h))ok=false;
 if(!ok||!held.hold(i,paths.copies[i],w)||!held.matches(i,bridge))return M::Publication::io_uncertain;
 for(unsigned j=0;j<candidate.count;++j)if(!held.read(j,candidate.copies[j]))return M::Publication::io_uncertain;
 if(!held.close())return M::Publication::io_uncertain;
 l=candidate;return M::Publication::observed;
}
inline constexpr bool LOT42_AUTHORIZED=false,RELEASE_HOLD=true;
}
