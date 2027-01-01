// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::FART_RX {
using U64=unsigned long long;
inline constexpr unsigned ID_CAP=1024;
enum class RESULT:unsigned { HOLD, COMPLETE, OVERFLOW, FAILED };
struct DEVICE { wchar_t id[ID_CAP]{}; wchar_t name[ID_CAP]{}; };
struct INVENTORY { DEVICE* entries{}; unsigned capacity{}, count{}; long native_error{}; };
constexpr bool valid_id(const wchar_t* s) noexcept {
 if(!s||!*s)return false;
 for(unsigned i=0;i<ID_CAP;++i)if(!s[i])return true;
 return false;
}
constexpr bool same_id(const wchar_t* a,const wchar_t* b) noexcept {
 if(!valid_id(a)||!valid_id(b))return false;
 for(unsigned i=0;i<ID_CAP;++i){if(a[i]!=b[i])return false;if(!a[i])return true;}
 return false;
}
// Enumeration alone never authorizes acquisition. No default scanner.
constexpr bool select(const INVENTORY& v,const wchar_t* id,unsigned& index) noexcept {
 if(!v.entries||v.count>v.capacity||!valid_id(id))return false;
 unsigned matches=0, candidate=0;
 for(unsigned i=0;i<v.count;++i)if(same_id(v.entries[i].id,id)){++matches;candidate=i;}
 if(matches!=1)return false;
 index=candidate;return true;
}
// Host must explicitly invoke; local WIA provider may communicate with LAN hardware.
RESULT enumerate(INVENTORY& out) noexcept;
inline constexpr bool RELEASE_HOLD=true;
}
