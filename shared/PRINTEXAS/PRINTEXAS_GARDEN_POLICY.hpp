// SPDX-License-Identifier: 0BSD
#pragma once
namespace PRINTEXAS::GARDEN_POLICY {
using U=unsigned long long;
// All credited GARDEN is outdoor, open-air land, outside built footprints.
// Greenhouses, interior planting and unknown exposure are not credited.
// This is an exploratory land-allocation rule, never a ranking of people.
enum class SITE:unsigned {OUTDOOR_OPEN_AIR,INDOOR,GREENHOUSE,UNKNOWN};
struct WITNESS {SITE site{SITE::UNKNOWN};bool outside_footprint{},open_sky{};};
constexpr bool eligible(WITNESS w) noexcept {
 return w.site==SITE::OUTDOOR_OPEN_AIR&&w.outside_footprint&&w.open_sky;
}
struct HOUSE {U built{},garden{};}; // garden = exterior only
struct MANSION {U house{},garden{};}; // house = parcel, garden = exterior only
struct NESTED {HOUSE house_parcel{};U outer_garden{};};
// Distinguish direct land allocation from optional recursive parcel accounting.
constexpr bool house(U total,HOUSE& out) noexcept {
 if(!total||total%4)return false;
 const U q=total/4;out={3*q,q};return true;
}
constexpr bool mansion(U total,MANSION& out) noexcept {
 if(!total||total%4)return false;
 const U q=total/4;out={q,3*q};return true;
}
constexpr bool nested(U total,NESTED& out) noexcept {
 MANSION m{};HOUSE h{};
 if(!mansion(total,m)||!house(m.house,h))return false;
 out={h,m.garden};return true;
}
// Separate exact geometric allocation from evidence of actual site conditions.
// Two exterior parcels must both be verified for recursive garden credit.
// These booleans are supplied evidence, not a sensor or authentication system.
constexpr bool verify_house(U total,HOUSE a,WITNESS garden) noexcept {
 HOUSE expected{};return house(total,expected)&&a.built==expected.built&&
 a.garden==expected.garden&&eligible(garden);
}
constexpr bool verify_mansion(U total,MANSION a,WITNESS garden) noexcept {
 MANSION expected{};return mansion(total,expected)&&a.house==expected.house&&
 a.garden==expected.garden&&eligible(garden);
}
constexpr bool verify_nested(U total,NESTED a,WITNESS adjacent,WITNESS outer) noexcept {
 NESTED expected{};return nested(total,expected)&&a.house_parcel.built==expected.house_parcel.built&&
 a.house_parcel.garden==expected.house_parcel.garden&&a.outer_garden==expected.outer_garden&&
 eligible(adjacent)&&eligible(outer);
}
inline constexpr bool RELEASE_HOLD=true;
}
