// SPDX-License-Identifier: 0BSD
#pragma once
#include "MILADRE.hpp"
#include "EXCEPTION_HANDLING.hpp"
namespace flawless_topaz::monolithic {
using U64=unsigned long long;using I64=long long;using F64=double;using UChar=char32_t;
constexpr MILADRE::RESULT gcd_scalar_triangular(U64 a,U64 b) noexcept {
    U64 g=MILADRE::GCD(a,b);if(!g)g=1;
    // Odd g: g*(g-1)/2; even g: g*(g+1)/2.
    const auto r=MILADRE::PRODUCT(g/2,(g&1)?g:g+1);
    return r.VALID?MILADRE::RESULT{r.VALUE?r.VALUE:1,true}:MILADRE::RESULT{};
}
struct TEXT {const UChar* data{};U64 size{};};
constexpr bool scalar(UChar c) noexcept {
    return c<=0x10ffff && !(c>=0xd800&&c<=0xdfff);
}
constexpr bool text_valid(TEXT t) noexcept {
    if(!t.data||!t.size||t.size>4096)return false;
    bool content=false;
    for(U64 i=0;i<t.size;++i){
        const auto c=t.data[i];if(!scalar(c)||!c)return false;
        if(c>32&&c!=0x7f&&!(c>=0x2000&&c<=0x200f)&&!(c>=0x2066&&c<=0x2069)&&c!=0xfeff)content=true;
    }
    return content;
}
template<unsigned N> constexpr TEXT literal(const UChar (&s)[N]) noexcept {return {s,N-1};}
constexpr UChar fold_char_u32(UChar c) noexcept {
    return c>=U'A'&&c<=U'Z'?static_cast<UChar>(c+32):c;
}
constexpr bool equals_ci_u32(TEXT a,TEXT b) noexcept {
    if(!text_valid(a)||!text_valid(b)||a.size!=b.size)return false;
    for(U64 i=0;i<a.size;++i)if(fold_char_u32(a.data[i])!=fold_char_u32(b.data[i]))return false;
    return true;
}
struct GateResult {I64 gate_number;const UChar* gate_name;const UChar* status;bool passed;};
struct INPUT {TEXT input;U64 facet_count;F64 refractive_index,basal_stress;TEXT hue;F64 temperature_c,mohs_target;TEXT crystal_system;F64 dispersion;I64 flaw_count;TEXT observance_tag;};
constexpr bool valid_hue_u32(TEXT h) noexcept {
    return equals_ci_u32(h,literal(U"imperial"))||equals_ci_u32(h,literal(U"golden"))||
        equals_ci_u32(h,literal(U"sherry"))||equals_ci_u32(h,literal(U"clear"))||
        equals_ci_u32(h,literal(U"\u0627\u0645\u067e\u0631\u06cc\u0627\u0644"))||
        equals_ci_u32(h,literal(U"\u0637\u0644\u0627\u06cc\u06cc"))||
        equals_ci_u32(h,literal(U"\u06a9\u0647\u0631\u0628\u0627\u06cc\u06cc"))||
        equals_ci_u32(h,literal(U"\u0634\u0641\u0627\u0641"));
}
constexpr GateResult evaluate_monolithic_topaz(INPUT p) noexcept {
    constexpr const UChar* names[]={U"LexicalClarity",U"FacetAlignment",U"RefractiveBounds",U"CleavageIntegrity",U"ChromaticPurity",U"ThermalStability",U"HardnessResilience",U"LatticeSymmetry",U"OpticalDispersion",U"FlawlessSeal"};
    const bool flags[]={text_valid(p.input),p.facet_count>=3,
        p.refractive_index>=1.609&&p.refractive_index<=1.643,
        p.basal_stress>=0&&p.basal_stress<=0.85,valid_hue_u32(p.hue),
        p.temperature_c>=-40&&p.temperature_c<=350,p.mohs_target>=0&&p.mohs_target<=8,
        equals_ci_u32(p.crystal_system,literal(U"orthorhombic"))||
        equals_ci_u32(p.crystal_system,literal(U"\u0627\u0631\u062a\u0631\u0648\u0645\u0628\u06cc\u06a9")),
        p.dispersion>=0.010&&p.dispersion<=0.020,p.flaw_count==0&&text_valid(p.observance_tag)};
    for(unsigned i=0;i<10;++i)if(!flags[i])return {static_cast<I64>(i+1),names[i],U"FAILED_GATE",false};
    return {10,names[9],U"FLAWLESS_TOPAZ_VERIFIED",true};
}
// Caller-owned table: no addresses in persistent identity, no wrap, no volatile.
struct PARCHMENT_PAPER_ENTRY {U64 variable_id{},bit_width{},gcd_scalar{};bool active{};};
struct PARCHMENT_PAPER {PARCHMENT_PAPER_ENTRY entries[16]{};};
constexpr U64 cascade_roller_bit_width(U64 supported_mask) noexcept {
    constexpr unsigned widths[]={64,32,16,8,4,3,2,1};
    for(unsigned n:widths)if(supported_mask&(1ULL<<(n-1)))return n;
    return 0;
}
inline U64 register_parchment_paper_pointer(PARCHMENT_PAPER& paper,const void* ptr,U64 variable_id,U64 supported_mask,U64 slot) {
    using namespace NEVERNEVERNEVER;
    if(!ptr||!variable_id)throw EXCEPTION_HANDLING::FAULT{REASON::MISSING,0};
    if(slot>=16)throw EXCEPTION_HANDLING::FAULT{REASON::CAPACITY,0};
    if(paper.entries[slot].active)throw EXCEPTION_HANDLING::FAULT{REASON::DUPLICATE,0};
    for(const auto& e:paper.entries)if(e.active&&e.variable_id==variable_id)throw EXCEPTION_HANDLING::FAULT{REASON::DUPLICATE,0};
    const auto bw=cascade_roller_bit_width(supported_mask);
    if(!bw)throw EXCEPTION_HANDLING::FAULT{REASON::UNSUPPORTED,0};
    const auto g=gcd_scalar_triangular(bw,variable_id);
    if(!g.VALID)throw EXCEPTION_HANDLING::FAULT{REASON::ARITHMETIC_OVERFLOW,0};
    paper.entries[slot]={variable_id,bw,g.VALUE,true};return slot;
}
}
