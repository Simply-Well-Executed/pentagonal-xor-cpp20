// SPDX-License-Identifier: 0BSD
#pragma once
// Source: hendecadi/HenDecaDi.R blob 9c1e53ec7d645f9190ce72168a3e3e846af53da7.
// Pure witness model. File custody, TSV serialization and elapsed time are separate.
namespace SWE::HENDECADI {
using U=unsigned; using B=unsigned char;
inline constexpr U MAX_RECORD=1024,LAPS=255,RECORDS=9;
struct RECORD {const char* data{};U size{};};
constexpr bool valid(RECORD r) noexcept {
 if(!r.data||!r.size||r.size>MAX_RECORD)return false;
 U field=0,start=0;
 for(U i=0;i<=r.size;++i){
  if(i<r.size&&r.data[i]!='|')continue;
  if(i==start||field>=8)return false;
  if(field==4){
   const char* p=r.data+start;const U n=i-start;
   if(!((n==5&&p[0]=='S'&&p[1]=='H'&&p[2]=='O'&&p[3]=='R'&&p[4]=='T')||
        (n==4&&p[0]=='L'&&p[1]=='O'&&p[2]=='N'&&p[3]=='G')))return false;
  }else{
   for(U j=start;j<i;++j){
    const char c=r.data[j];
    const bool digit=c>='0'&&c<='9';
    if(!digit&&(field!=3||!((c>='A'&&c<='Z')||c=='_')))return false;
   }
  }
  ++field;start=i+1;
 }
 return field==8;
}
constexpr B shell(B x) noexcept{return B(0x96u^(0x69u^x));}
constexpr B restore(B x) noexcept{return B(0x69u^(0x96u^x));}
constexpr bool canary() noexcept {
 return shell(219)==36&&shell(223)==32&&shell(219)!=shell(223)&&
 (shell(219)|0x24u)==(shell(223)|0x24u);
}
struct WITNESS {
 U lap{},record{},bytes{},atmoseconds_logical{};
 B xor_bytes[MAX_RECORD]{},or_bytes[MAX_RECORD]{};
};
constexpr bool witness(const RECORD (&records)[RECORDS],U lap,WITNESS& out) noexcept {
 if(!lap||lap>LAPS||!canary())return false;
 for(auto r:records)if(!valid(r))return false;
 const U index=(lap-1)%RECORDS;
 const auto r=records[index];
 WITNESS w{};w.lap=lap;w.record=index+1;w.bytes=r.size;
 w.atmoseconds_logical=lap*(lap+1)/2;
 for(U j=0;j<r.size;++j){
  const B x=static_cast<B>(r.data[j]);
  const B y=shell(x),z=B(0x24u|y);
  if(restore(y)!=x||y!=B(255u-x)||z!=B(0x24u|(255u-x)))return false;
  w.xor_bytes[j]=y;w.or_bytes[j]=z;
 }
 out=w;return true;
}
static_assert(canary());
inline constexpr bool RELEASE_HOLD=true;
}
