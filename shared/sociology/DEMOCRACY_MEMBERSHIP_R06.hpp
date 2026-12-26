// SPDX-License-Identifier: 0BSD
#pragma once
#include "DEMOCRACY_MEMBERSHIP_R05.hpp"
#include "DEMOCRACY_UN_GA_R03.hpp"
namespace SWE::sociology::membership_r06 {
// MEM.05-07: independent rights and recorded positions; no projection.
// UN Digital Library record 4136237, A/RES/81/129, 2026-12-16.
// Transcribed indexed official roll-call, not raw machine export.
// Source spelling retained, X represents unmarked non-voting.
struct Ballot final { const char* name; char vote; };
inline constexpr Ballot rollcall[]={
    {"AFGHANISTAN","X"[0]},
    {"ALBANIA","N"[0]},
    {"ALGERIA","Y"[0]},
    {"ANDORRA","N"[0]},
    {"ANGOLA","Y"[0]},
    {"ANTIGUA AND BARBUDA","Y"[0]},
    {"ARGENTINA","Y"[0]},
    {"ARMENIA","Y"[0]},
    {"AUSTRALIA","N"[0]},
    {"AUSTRIA","N"[0]},
    {"AZERBAIJAN","Y"[0]},
    {"BAHAMAS (THE)","A"[0]},
    {"BAHRAIN","Y"[0]},
    {"BANGLADESH","Y"[0]},
    {"BARBADOS","Y"[0]},
    {"BELARUS","Y"[0]},
    {"BELGIUM","N"[0]},
    {"BELIZE","Y"[0]},
    {"BENIN","X"[0]},
    {"BHUTAN","Y"[0]},
    {"BOLIVIA (PLURINATIONAL STATE OF)","X"[0]},
    {"BOSNIA AND HERZEGOVINA","N"[0]},
    {"BOTSWANA","Y"[0]},
    {"BRAZIL","Y"[0]},
    {"BRUNEI DARUSSALAM","Y"[0]},
    {"BULGARIA","N"[0]},
    {"BURKINA FASO","Y"[0]},
    {"BURUNDI","Y"[0]},
    {"CABO VERDE","Y"[0]},
    {"CAMBODIA","Y"[0]},
    {"CAMEROON","Y"[0]},
    {"CANADA","N"[0]},
    {"CENTRAL AFRICAN REPUBLIC","Y"[0]},
    {"CHAD","Y"[0]},
    {"CHILE","Y"[0]},
    {"CHINA","Y"[0]},
    {"COLOMBIA","Y"[0]},
    {"COMOROS","Y"[0]},
    {"CONGO","Y"[0]},
    {"COSTA RICA","Y"[0]},
    {"C\u00D4TE D'IVOIRE","Y"[0]},
    {"CROATIA","N"[0]},
    {"CUBA","Y"[0]},
    {"CYPRUS","N"[0]},
    {"CZECHIA","N"[0]},
    {"DEMOCRATIC PEOPLE'S REPUBLIC OF KOREA","Y"[0]},
    {"DEMOCRATIC REPUBLIC OF THE CONGO","X"[0]},
    {"DENMARK","N"[0]},
    {"DJIBOUTI","Y"[0]},
    {"DOMINICA","X"[0]},
    {"DOMINICAN REPUBLIC","Y"[0]},
    {"ECUADOR","Y"[0]},
    {"EGYPT","Y"[0]},
    {"EL SALVADOR","Y"[0]},
    {"EQUATORIAL GUINEA","Y"[0]},
    {"ERITREA","Y"[0]},
    {"ESTONIA","N"[0]},
    {"ESWATINI","Y"[0]},
    {"ETHIOPIA","Y"[0]},
    {"FIJI","A"[0]},
    {"FINLAND","N"[0]},
    {"FRANCE","N"[0]},
    {"GABON","Y"[0]},
    {"GAMBIA","Y"[0]},
    {"GEORGIA","N"[0]},
    {"GERMANY","N"[0]},
    {"GHANA","Y"[0]},
    {"GREECE","N"[0]},
    {"GRENADA","Y"[0]},
    {"GUATEMALA","Y"[0]},
    {"GUINEA","Y"[0]},
    {"GUINEA-BISSAU","Y"[0]},
    {"GUYANA","Y"[0]},
    {"HAITI","Y"[0]},
    {"HONDURAS","Y"[0]},
    {"HUNGARY","N"[0]},
    {"ICELAND","N"[0]},
    {"INDIA","Y"[0]},
    {"INDONESIA","Y"[0]},
    {"IRAN (ISLAMIC REPUBLIC OF)","X"[0]},
    {"IRAQ","Y"[0]},
    {"IRELAND","N"[0]},
    {"ISRAEL","Y"[0]},
    {"ITALY","N"[0]},
    {"JAMAICA","Y"[0]},
    {"JAPAN","N"[0]},
    {"JORDAN","Y"[0]},
    {"KAZAKHSTAN","Y"[0]},
    {"KENYA","Y"[0]},
    {"KIRIBATI","A"[0]},
    {"KUWAIT","Y"[0]},
    {"KYRGYZSTAN","Y"[0]},
    {"LAO PEOPLE'S DEMOCRATIC REPUBLIC","Y"[0]},
    {"LATVIA","N"[0]},
    {"LEBANON","Y"[0]},
    {"LESOTHO","Y"[0]},
    {"LIBERIA","Y"[0]},
    {"LIBYA","Y"[0]},
    {"LIECHTENSTEIN","N"[0]},
    {"LITHUANIA","N"[0]},
    {"LUXEMBOURG","N"[0]},
    {"MADAGASCAR","Y"[0]},
    {"MALAWI","Y"[0]},
    {"MALAYSIA","Y"[0]},
    {"MALDIVES","Y"[0]},
    {"MALI","Y"[0]},
    {"MALTA","N"[0]},
    {"MARSHALL ISLANDS","N"[0]},
    {"MAURITANIA","Y"[0]},
    {"MAURITIUS","Y"[0]},
    {"MEXICO","Y"[0]},
    {"MICRONESIA (FEDERATED STATES OF)","N"[0]},
    {"MONACO","N"[0]},
    {"MONGOLIA","Y"[0]},
    {"MONTENEGRO","N"[0]},
    {"MOROCCO","X"[0]},
    {"MOZAMBIQUE","Y"[0]},
    {"MYANMAR","A"[0]},
    {"NAMIBIA","Y"[0]},
    {"NAOERO","Y"[0]},
    {"NEPAL","Y"[0]},
    {"NETHERLANDS (KINGDOM OF THE)","N"[0]},
    {"NEW ZEALAND","N"[0]},
    {"NICARAGUA","Y"[0]},
    {"NIGER","Y"[0]},
    {"NIGERIA","Y"[0]},
    {"NORTH MACEDONIA","N"[0]},
    {"NORWAY","N"[0]},
    {"OMAN","Y"[0]},
    {"PAKISTAN","Y"[0]},
    {"PALAU","N"[0]},
    {"PANAMA","Y"[0]},
    {"PAPUA NEW GUINEA","N"[0]},
    {"PARAGUAY","Y"[0]},
    {"PERU","Y"[0]},
    {"PHILIPPINES","Y"[0]},
    {"POLAND","N"[0]},
    {"PORTUGAL","N"[0]},
    {"QATAR","Y"[0]},
    {"REPUBLIC OF KOREA","N"[0]},
    {"REPUBLIC OF MOLDOVA","N"[0]},
    {"ROMANIA","N"[0]},
    {"RUSSIAN FEDERATION","Y"[0]},
    {"RWANDA","Y"[0]},
    {"SAINT KITTS AND NEVIS","Y"[0]},
    {"SAINT LUCIA","Y"[0]},
    {"SAINT VINCENT AND THE GRENADINES","Y"[0]},
    {"SAMOA","A"[0]},
    {"SAN MARINO","N"[0]},
    {"SAO TOME AND PRINCIPE","X"[0]},
    {"SAUDI ARABIA","Y"[0]},
    {"SENEGAL","Y"[0]},
    {"SERBIA","Y"[0]},
    {"SEYCHELLES","Y"[0]},
    {"SIERRA LEONE","Y"[0]},
    {"SINGAPORE","Y"[0]},
    {"SLOVAKIA","N"[0]},
    {"SLOVENIA","N"[0]},
    {"SOLOMON ISLANDS","Y"[0]},
    {"SOMALIA","Y"[0]},
    {"SOUTH AFRICA","Y"[0]},
    {"SOUTH SUDAN","Y"[0]},
    {"SPAIN","N"[0]},
    {"SRI LANKA","Y"[0]},
    {"SUDAN","Y"[0]},
    {"SURINAME","Y"[0]},
    {"SWEDEN","N"[0]},
    {"SWITZERLAND","A"[0]},
    {"SYRIAN ARAB REPUBLIC","X"[0]},
    {"TAJIKISTAN","Y"[0]},
    {"THAILAND","Y"[0]},
    {"TIMOR-LESTE","Y"[0]},
    {"TOGO","Y"[0]},
    {"TONGA","N"[0]},
    {"TRINIDAD AND TOBAGO","Y"[0]},
    {"TUNISIA","Y"[0]},
    {"TURKMENISTAN","Y"[0]},
    {"TUVALU","A"[0]},
    {"T\u00DCRK\u0130YE","A"[0]},
    {"UGANDA","Y"[0]},
    {"UKRAINE","N"[0]},
    {"UNITED ARAB EMIRATES","Y"[0]},
    {"UNITED KINGDOM","N"[0]},
    {"UNITED REPUBLIC OF TANZANIA","Y"[0]},
    {"UNITED STATES","N"[0]},
    {"URUGUAY","Y"[0]},
    {"UZBEKISTAN","Y"[0]},
    {"VANUATU","Y"[0]},
    {"VENEZUELA (BOLIVARIAN REPUBLIC OF)","X"[0]},
    {"VIET NAM","Y"[0]},
    {"YEMEN","Y"[0]},
    {"ZAMBIA","Y"[0]},
    {"ZIMBABWE","Y"[0]},
};
constexpr bool equal(const char* a,const char* b) noexcept {
    for(unsigned i=0;;++i) {if(a[i]!=b[i])return false;if(!a[i])return true;}
}
struct Count final {unsigned yes{},no{},abstain{},non_voting{};bool valid{};};
template<unsigned N> constexpr Count count(const Ballot (&r)[N]) noexcept {
    Count c{};
    for(unsigned i=0;i<N;++i) {
        if(!r[i].name || !r[i].name[0])return {};
        for(unsigned j=0;j<i;++j) if(equal(r[i].name,r[j].name))return {};
        switch(r[i].vote){case 'Y':++c.yes;break;case 'N':++c.no;break;
        case 'A':++c.abstain;break;case 'X':++c.non_voting;break;default:return {};}
    }
    c.valid=true;return c;
}
inline constexpr auto totals=count(rollcall);
static_assert(totals.valid && totals.yes==123u && totals.no==52u &&
              totals.abstain==8u && totals.non_voting==10u);
static_assert(sizeof(rollcall)/sizeof(rollcall[0])==193u);
// Snapshot 2026-12-23: UN Article 19 page cites A/81/360 and Add.1.
// Date of vote and snapshot distinct; no automatic retroactive entitlement.
// https://static.un.org/en/ga/about/art19.shtml
// https://mandates.un.org/mandate/A/RES/81/2
enum class Arrears : unsigned { not_listed, restricted, exception };
constexpr Arrears snapshot(const char* name) noexcept {
    if(equal(name,"AFGHANISTAN")||equal(name,"VENEZUELA (BOLIVARIAN REPUBLIC OF)"))return Arrears::restricted;
    if(equal(name,"SAO TOME AND PRINCIPE"))return Arrears::exception;
    return Arrears::not_listed;
}
struct Join final {unsigned restricted{},exceptions{},other_non_voting{},conflicts{};};
constexpr Join join_snapshot() noexcept {
    Join j{};
    for(const auto& b:rollcall){
        const auto a=snapshot(b.name);
        if(a==Arrears::restricted){++j.restricted;if(b.vote!='X')++j.conflicts;}
        else if(a==Arrears::exception)++j.exceptions;
        if(b.vote=='X'&&a!=Arrears::restricted)++j.other_non_voting;
    }
    return j;
}
inline constexpr auto joined=join_snapshot();
static_assert(joined.restricted==2u && joined.exceptions==1u &&
              joined.other_non_voting==8u && joined.conflicts==0u);
// Conditional Article 19-only snapshot arithmetic; no other restrictions verified.
inline constexpr unsigned article19_only=193u-joined.restricted;
static_assert(article19_only==191u);
static_assert(!membership_r05::PROJECTION_AUTHORIZED);
// MEM.05/06 rule profiles (not specific delegate credentials).
enum class Scope : unsigned { un_ga_observer, who_associate_main, who_associate_other_allowed,
                              who_associate_regional_plenary, unesco_associate_general };
enum class Permission : unsigned { unknown, yes, no };
struct Profile final { Permission vote; Permission participate; Permission general_duties; unsigned source; };
constexpr Profile profile(Scope s) noexcept {
    switch(s){
    case Scope::un_ga_observer:return {Permission::no,Permission::yes,Permission::unknown,1};
    case Scope::who_associate_main:return {Permission::no,Permission::yes,Permission::yes,2};
    case Scope::who_associate_other_allowed:return {Permission::yes,Permission::yes,Permission::yes,2};
    case Scope::who_associate_regional_plenary:return {Permission::no,Permission::yes,Permission::yes,3};
    case Scope::unesco_associate_general:return {Permission::no,Permission::yes,Permission::unknown,4};
    }
    return {};
}
static_assert(profile(Scope::who_associate_main).vote==Permission::no);
static_assert(profile(Scope::who_associate_other_allowed).vote==Permission::yes);
static_assert(profile(Scope::un_ga_observer).general_duties==Permission::unknown);
}
