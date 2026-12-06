// SPDX-License-Identifier: 0BSD
#pragma once
#include "JUNGIAN_ROOF.hpp"
#include "COMMON_LAW.hpp"
namespace PiPiPiPiPi {
namespace ROOF=SWE::psychology::roof;
enum class AESTHETIC : unsigned char {CUTE,SEXY,CLASSICAL,NORMAL,SLEPT_IN,SLUTTY,NORM,MUDGED,DRAB};
enum class PRESENTATION : unsigned char {ALL,MALE,FEMALE};
enum class MODE : unsigned char {CUT,STYLE};
enum class HAIR : unsigned char {BOB,FRENCH_BOB,LOB,PIXIE,HIME,HUSH,BUTTERFLY,BUZZ,CREW,CAESAR,POMPADOUR,FADE,UNDERCUT,WOLF,SHAG,BIXIE,CHIGNON,SANGGUL,SHIMADA,SHUKU,CORNROWS,LOCS,AFRO,BANTU_KNOTS,MULLET,FRENCH_CROP,CURTAINS,FLATTOP,MOHAWK,FINGER_WAVES};
struct ENTRY {HAIR id;const char* name;MODE mode;};
inline constexpr ENTRY CATALOG[]={{HAIR::BOB,"Bob",MODE::CUT},
{HAIR::FRENCH_BOB,"French bob",MODE::CUT},
{HAIR::LOB,"Lob",MODE::CUT},
{HAIR::PIXIE,"Pixie",MODE::CUT},
{HAIR::HIME,"Hime cut",MODE::CUT},
{HAIR::HUSH,"Hush cut",MODE::CUT},
{HAIR::BUTTERFLY,"Butterfly cut",MODE::CUT},
{HAIR::BUZZ,"Buzz cut",MODE::CUT},
{HAIR::CREW,"Crew cut",MODE::CUT},
{HAIR::CAESAR,"Caesar cut",MODE::CUT},
{HAIR::POMPADOUR,"Pompadour",MODE::STYLE},
{HAIR::FADE,"Fade",MODE::CUT},
{HAIR::UNDERCUT,"Undercut",MODE::CUT},
{HAIR::WOLF,"Wolf cut",MODE::CUT},
{HAIR::SHAG,"Shag",MODE::CUT},
{HAIR::BIXIE,"Bixie",MODE::CUT},
{HAIR::CHIGNON,"Chignon",MODE::STYLE},
{HAIR::SANGGUL,"Sanggul",MODE::STYLE},
{HAIR::SHIMADA,"Shimada",MODE::STYLE},
{HAIR::SHUKU,"Shuku",MODE::STYLE},
{HAIR::CORNROWS,"Cornrows",MODE::STYLE},
{HAIR::LOCS,"Locs",MODE::STYLE},
{HAIR::AFRO,"Afro",MODE::STYLE},
{HAIR::BANTU_KNOTS,"Bantu knots",MODE::STYLE},
{HAIR::MULLET,"Mullet",MODE::CUT},
{HAIR::FRENCH_CROP,"French crop",MODE::CUT},
{HAIR::CURTAINS,"Curtains",MODE::STYLE},
{HAIR::FLATTOP,"Flattop",MODE::CUT},
{HAIR::MOHAWK,"Mohawk",MODE::STYLE},
{HAIR::FINGER_WAVES,"Finger waves",MODE::STYLE}};
inline constexpr unsigned COUNT=sizeof(CATALOG)/sizeof(CATALOG[0]);
inline constexpr unsigned STEPS=9,DIMENSIONS=6,AESTHETICS=9;
struct STEP {const char* action;const char* zone;unsigned angle;unsigned max_removal_eighth_inches;bool requires_visible;};
inline constexpr STEP BOB[STEPS]={
{"Let dry untangled hair fall naturally","Entire head",0,0,false},
{"Choose a longer shoulder-length guide","Front",0,0,false},
{"Pinch a small lock below desired final length","Front",0,0,false},
{"Trim small visible ends below fingers","Left",0,1,true},
{"Match opposite visible ends","Right",0,1,true},
{"Inspect rear; leave unseen hair uncut","Back",0,0,false},
{"Point cut visible ends away from skin","Left ends",80,1,true},
{"Repeat shallow point cutting","Right ends",80,1,true},
{"Release hair and inspect symmetry","Entire head",0,0,false}};
inline constexpr STEP BANTU[STEPS]={
{"Detangle gently","Entire head",0,0,false},
{"Apply leave-in conditioner","Entire head",0,0,false},
{"Finger-section a small lock","Front",0,0,false},
{"Twist gently without root tension","Front",0,0,false},
{"Wrap the twist into a rounded knot","Front",360,0,false},
{"Tuck end or use a soft elastic","Front",0,0,false},
{"Repeat comfortably on front and sides","Sides",360,0,false},
{"Style rear by touch; leave difficult areas loose","Back",360,0,false},
{"Check comfort and loosen painful knots","Entire head",0,0,false}};
struct VIEW {HAIR hair;AESTHETIC aesthetic;PRESENTATION presentation;unsigned step;int rotation;};
struct RECEIPT {const STEP* instruction{};int rotation{};bool valid{};};
constexpr RECEIPT SPINNER(VIEW v) noexcept {
if(!COMMON_LAW::ALL([&]() noexcept{return static_cast<unsigned>(v.hair)<COUNT;},
[&]() noexcept{return static_cast<unsigned>(v.aesthetic)<AESTHETICS;},
[&]() noexcept{return static_cast<unsigned>(v.presentation)<3;},
[&]() noexcept{return v.step<STEPS;}))return {};
const STEP* route=v.hair==HAIR::BOB?BOB:v.hair==HAIR::BANTU_KNOTS?BANTU:nullptr;
if(!route)return {};
return {&route[v.step],ROOF::ROTATE(0,v.rotation),true};
}
constexpr bool PERMIT_REMOVAL(VIEW v,bool visible,bool clear_of_skin,unsigned requested) noexcept {
const auto r=SPINNER(v);
return COMMON_LAW::ALL([&]() noexcept{return r.valid;},
[&]() noexcept{return v.hair==HAIR::BOB;},
[&]() noexcept{return r.instruction->requires_visible&&visible&&clear_of_skin;},
[&]() noexcept{return requested>0&&requested<=r.instruction->max_removal_eighth_inches;});
}
static_assert(COUNT==30&&STEPS==9&&DIMENSIONS==6);
}
