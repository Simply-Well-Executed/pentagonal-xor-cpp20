// SPDX-License-Identifier: 0BSD
#pragma once
#include "BACKCAP.hpp"
namespace GLONASS::CONCERTO::DOGMA {
namespace A=::GLONASS::ORTICULA::BACKCAP;
using U=A::U;
struct ACCOUNT {U members{},sidecar_bytes{},existing_payload{},archive_bytes{};};
// Technical archive conservation only; not a governance amendment.
// BANKED and BACKCAP remain the numeric authority for fixed overhead.
constexpr bool account(U members,U sidecars,U payload,ACCOUNT& out) noexcept {
 if(payload>~U(0)-sidecars)return false;
 A::BYTES result{};
 if(!A::archive(members,{payload+sidecars},result))return false;
 out={members,sidecars,payload,result.value};return true;
}
constexpr bool verify(const ACCOUNT& x) noexcept {
 ACCOUNT expected{};
 return account(x.members,x.sidecar_bytes,x.existing_payload,expected)&&
 expected.archive_bytes==x.archive_bytes;
}
inline constexpr bool RELEASE_HOLD=true;
}
