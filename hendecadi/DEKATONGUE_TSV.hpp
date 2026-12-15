// SPDX-License-Identifier: 0BSD
#pragma once
#include "HENDECADI_NATIVE.hpp"
namespace SWE::HENDECADI::DEKATONGUE {
inline constexpr U INTERNAL=RECORDS,INTERFACES=1;
inline constexpr U CAP=4*MAX_RECORD+128;
struct ROW {char data[CAP]{};U size{};};
// Native schema: elapsed time explicitly unavailable, not fabricated zero.
inline constexpr char HEADER[]="lap\trecord\tbytes\txor_hex\tor_hex\tatmoseconds_logical\telapsed_seconds\tresult\n";
constexpr bool put(ROW& r,char c) noexcept {
 if(r.size>=CAP)return false;
 r.data[r.size++]=c;return true;
}
constexpr bool decimal(ROW& r,U x) noexcept {
 char digits[10]{};U n=0;
 do {if(n==10)return false;digits[n++]=char('0'+x%10);x/=10;}while(x);
 while(n)if(!put(r,digits[--n]))return false;
 return true;
}
constexpr bool hex(ROW& r,B x) noexcept {
 constexpr char alphabet[]="0123456789abcdef";
 return put(r,alphabet[x>>4])&&put(r,alphabet[x&15]);
}
constexpr bool serialize(const RECORD (&records)[INTERNAL],U lap,ROW& out) noexcept {
 WITNESS w{};if(!witness(records,lap,w))return false;
 ROW r{};
 if(!decimal(r,w.lap)||!put(r,'\t')||!decimal(r,w.record)||!put(r,'\t')||
 !decimal(r,w.bytes)||!put(r,'\t'))return false;
 for(U i=0;i<w.bytes;++i)if(!hex(r,w.xor_bytes[i]))return false;
 if(!put(r,'\t'))return false;
 for(U i=0;i<w.bytes;++i)if(!hex(r,w.or_bytes[i]))return false;
 if(!put(r,'\t')||!decimal(r,w.atmoseconds_logical))return false;
 constexpr char suffix[]="\tNA\tPASS\n";
 for(U i=0;i<sizeof(suffix)-1;++i)if(!put(r,suffix[i]))return false;
 out=r;return true;
}
constexpr bool verify_row(const RECORD (&records)[INTERNAL],U lap,const ROW& observed) noexcept {
 ROW expected{};
 if(!serialize(records,lap,expected)||observed.size!=expected.size)return false;
 for(U i=0;i<expected.size;++i)if(observed.data[i]!=expected.data[i])return false;
 return true;
}
static_assert(INTERNAL==9&&INTERFACES==1);
inline constexpr bool DURABLE=false,RELEASE_HOLD=true;
}
