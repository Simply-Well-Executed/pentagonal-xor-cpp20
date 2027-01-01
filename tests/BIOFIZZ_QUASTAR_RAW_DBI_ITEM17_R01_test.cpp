/*
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/
// SPDX-License-Identifier: 0BSD
#if !defined(_MSC_VER) || defined(__clang__) || !defined(_WIN32) || \
 (!defined(_M_IX86) && !defined(_M_X64)) || !defined(_MSVC_LANG) || _MSVC_LANG < 202002L
#error Native Windows MSVC C++20 required
#endif
#include "../shared/BIOFIZZ/BIOFIZZ_QUASTAR_TONAR_PROMIBARB_R02.hpp"
namespace {
namespace M=SWE::BIOFIZZ::QUASTAR_TONAR_PROMIBARB_R02;
using W=M::W;using U=M::U;
static_assert(sizeof(W)==8&&sizeof(U)==8&&W(-1LL)<W(0LL));
template<class A,class B> inline constexpr bool same_type=false;
template<class A> inline constexpr bool same_type<A,A> = true;
static_assert(same_type<decltype(M::BULLHORN_REPORTED_MAGNITUDE_DBI),const W>);
static_assert(same_type<decltype(M::BULLSEYE_REPORTED_DBI),const W>);
static_assert(same_type<decltype(M::HYPOTHETICAL_HORN_RSSI_DBM),const W>);
static_assert(same_type<decltype(M::HYPOTHETICAL_EYE_RSSI_DBM),const W>);
static_assert(same_type<decltype(M::BULLHORN_REPORTED_SIGN_CONFIRMED),const bool>);
static_assert(same_type<decltype(M::XP_SETTINGS_VERIFIED),const bool>);
// Test-local metadata only. No new production type, serialization or conversion.
enum class Unit:U {dbi=1ULL,dbm=2ULL};
enum class Role:U {horn=1ULL,eye=2ULL};
enum class Evidence:U {reported_magnitude=1ULL,reported_signed=2ULL,hypothetical_signed=3ULL};
struct Marker {Role role;Unit unit;Evidence evidence;W raw;bool sign_known;};
struct Snapshot {Marker records[4];bool xp_verified;};
constexpr Snapshot capture() noexcept {
 return {{{Role::horn,Unit::dbi,Evidence::reported_magnitude,
           M::BULLHORN_REPORTED_MAGNITUDE_DBI,M::BULLHORN_REPORTED_SIGN_CONFIRMED},
          {Role::eye,Unit::dbi,Evidence::reported_signed,M::BULLSEYE_REPORTED_DBI,true},
          {Role::horn,Unit::dbm,Evidence::hypothetical_signed,M::HYPOTHETICAL_HORN_RSSI_DBM,true},
          {Role::eye,Unit::dbm,Evidence::hypothetical_signed,M::HYPOTHETICAL_EYE_RSSI_DBM,true}},
         M::XP_SETTINGS_VERIFIED};
}
constexpr Snapshot literal={{{Role::horn,Unit::dbi,Evidence::reported_magnitude,87LL,false},
 {Role::eye,Unit::dbi,Evidence::reported_signed,-58LL,true},
 {Role::horn,Unit::dbm,Evidence::hypothetical_signed,-87LL,true},
 {Role::eye,Unit::dbm,Evidence::hypothetical_signed,-58LL,true}},false};
constexpr bool equal_marker(Marker a,Marker b) noexcept {
 return a.role==b.role&&a.unit==b.unit&&a.evidence==b.evidence&&
 a.raw==b.raw&&a.sign_known==b.sign_known;
}
constexpr bool exact(const Snapshot& x) noexcept {
 if(x.xp_verified!=literal.xp_verified)return false;
 for(U k=0ULL;k<4ULL;++k)if(!equal_marker(x.records[k],literal.records[k]))return false;
 return true;
}
constexpr bool separation(const Snapshot& x) noexcept {
 if(!exact(x))return false;
 const auto h=x.records[0],e=x.records[1],rh=x.records[2],re=x.records[3];
 // Same printed number is not the same unit/evidence/role record.
 if(e.raw!=re.raw||equal_marker(e,re)||e.unit==re.unit||e.evidence==re.evidence||
    h.sign_known||!rh.sign_known||h.raw!=-rh.raw||equal_marker(h,rh))return false;
 // These are hypothetical same-unit RSSI subtraction and two symbolic
 // sign alternatives for the reported gain, not a gain-to-power conversion.
 // Exact() above bounds every operand before signed arithmetic.
 const W rssi_delta=re.raw-rh.raw;
 const W gain_delta_if_positive=e.raw-h.raw;
 const W gain_delta_if_negative=e.raw-(-h.raw);
 return rssi_delta==29LL&&gain_delta_if_positive==-145LL&&gain_delta_if_negative==29LL&&
 !x.xp_verified;
}
constexpr bool flags() noexcept {
 return M::RELEASE_HOLD&&!M::PHYSICAL_RF_VERIFIED&&!M::NATIVE_QUALIFIED&&
 !M::INDEPENDENT_PENCE&&!M::ETHERNET_FCS_IMPLEMENTED&&!M::XP_SETTINGS_VERIFIED;
}
static_assert(exact(capture()));
static_assert(separation(capture()));
static_assert(flags());
}
int main(){
 if(!flags())return 1;
 const auto x=capture();
 if(!exact(x))return 2;
 if(!separation(x))return 3;
 return flags()?0:4;
}
