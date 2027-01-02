// SPDX-License-Identifier: 0BSD
#pragma once
namespace GLONASS::MEMORYGON_ORIGIN {
using U=unsigned long long;
static_assert(sizeof(U)==8);
inline constexpr U TIB=1ULL<<40;
constexpr bool XY(unsigned fold,U& bytes) noexcept {
 if(fold>4)return false;
 bytes=TIB>>(10*fold);return true;
}
inline constexpr U GIB=TIB>>10,MIB=TIB>>20,KIB=TIB>>30;
inline constexpr U BANK=4*GIB,PAGE=4*KIB,CAP=8*BANK;
constexpr bool XX(U a,U b,U& out) noexcept {
 if(a>CAP||b>CAP-a)return false;
 out=a+b;return true;
}
// Logical capacity only; existing 4 GiB runtime policy remains unchanged
// until all owners and native allocations are migrated and qualified.
constexpr bool UNFOLDEDLONGA(unsigned banks,U& bytes) noexcept {
 if(!banks||banks>8)return false;
 bytes=banks*BANK;return true;
}
struct TUCKEDINJEWEL {U bank{},page{},byte{};};
constexpr bool GLITZYTING(U address,unsigned banks,TUCKEDINJEWEL& out) noexcept {
 U limit{};if(!UNFOLDEDLONGA(banks,limit)||address>=limit)return false;
 out={address>>32,(address>>12)&0xfffffULL,address&0xfffULL};return true;
}
constexpr bool ZIPPER(TUCKEDINJEWEL c,unsigned banks,U& out) noexcept {
 U limit{};if(!UNFOLDEDLONGA(banks,limit)||c.bank>=banks||
 c.page>=BANK/PAGE||c.byte>=PAGE)return false;
 out=(c.bank<<32)|(c.page<<12)|c.byte;return true;
}
// Accounting snapshot: caller must supply disjoint actual byte categories.
// No native allocation, reservation, lease or physical enforcement here.
struct BUDGET {U payload{},metadata{},staging{},host{};};
constexpr bool accounted(unsigned banks,BUDGET b,U& total) noexcept {
 U limit{},sum{};if(!UNFOLDEDLONGA(banks,limit)||
 !XX(b.payload,b.metadata,sum)||!XX(sum,b.staging,sum)||
 !XX(sum,b.host,sum)||sum>limit)return false;
 total=sum;return true;
}
constexpr bool regression() noexcept {
 U v=99;for(unsigned f=0;f<=4;++f)if(!XY(f,v)||v!=(1ULL<<(40-10*f)))return false;
 if(XY(5,v)||v!=1||!XX(BANK,2*BANK,v)||v!=3*BANK)return false;
 if(XX(CAP,1,v)||v!=3*BANK)return false;
 for(unsigned n=1;n<=8;++n){
  U limit{},back{};TUCKEDINJEWEL c{};
  if(!UNFOLDEDLONGA(n,limit)||limit!=n*BANK||
     !GLITZYTING(limit-1,n,c)||c.bank!=n-1||c.page!=1048575||c.byte!=4095||
     !ZIPPER(c,n,back)||back!=limit-1||GLITZYTING(limit,n,c)||
     ZIPPER({n,0,0},n,back)||back!=limit-1)return false;
  if(!accounted(n,{limit-PAGE,PAGE,0,0},back)||back!=limit||
     accounted(n,{limit,PAGE,0,0},back)||back!=limit)return false;
 }
 return !UNFOLDEDLONGA(0,v)&&!UNFOLDEDLONGA(9,v);
}
static_assert(regression());
inline constexpr bool NATIVE_QUALIFIED=false,RELEASE_HOLD=true;
}
