// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/MODEL_MODEL.hpp"
namespace BIGBANG_TEMPORAL {
using namespace COOKBOOK_PHYSICS;
enum class Metric : unsigned char { research_count, qualified_count, development_cost };
struct Route { COREAO left,right,child; LONGA witness_id; };
struct LogicWitness { LONGA OR, XOR, AND, XAND; bool valid; };
// Independent witnesses from the same operands, not a destructive fold.
constexpr LogicWitness ORXORANDXAND(COREAO a, COREAO b) noexcept {
 if(!integrity(a) || !integrity(b)) return {};
 const LONGA o=a.ancestry | b.ancestry;
 const LONGA x=a.ancestry ^ b.ancestry;
 const LONGA d=a.ancestry & b.ancestry;
 const LONGA e=UNIVERSE ^ x;
 return {o,x,d,e,true};
}
// POR is an experimental project-local paired OR witness:
// retain the ordered original operand masks for exact reconstruction.
// It is not a standard Boolean gate or a synonym for NOR.
struct PairedOR { LONGA left,right; };
struct InverseWitness { LONGA OR,NOR; PairedOR POR; bool valid; };
constexpr InverseWitness ORNORPOR(COREAO a,COREAO b) noexcept {
 if(!integrity(a)||!integrity(b)) return {};
 const LONGA o=a.ancestry | b.ancestry;
 const LONGA n=UNIVERSE ^ o;
 return {o,n,{a.ancestry,b.ancestry},true};
}
constexpr bool inverse_witness(InverseWitness l,LogicWitness r) noexcept {
 if(!l.valid||!r.valid) return false;
 const auto a=l.POR.left;
 const auto b=l.POR.right;
 if(!integrity({a,true})||!integrity({b,true})) return false;
 return l.OR==(a|b) && l.NOR==(UNIVERSE ^ l.OR) &&
        l.OR==r.OR && r.XOR==(a^b) && r.AND==(a&b) &&
        r.XAND==(UNIVERSE ^ r.XOR) &&
        (l.NOR|r.AND)==r.XAND && (l.NOR&r.AND)==0;
}
constexpr bool valid_route(Route r) noexcept {
 const auto l=ORNORPOR(r.left,r.right);
 const auto w=ORXORANDXAND(r.left,r.right);
 const auto c=bigbang(r.left,r.right);
 return inverse_witness(l,w) && w.AND==0 && w.OR==w.XOR &&
        w.XAND==(UNIVERSE ^ w.OR) &&
        r.witness_id!=0 && c.valid && integrity(r.child) &&
        c.ancestry==w.OR && c.ancestry==r.child.ancestry;
}
struct Record { Route route; Metric metric; MODEL_MODEL::Point point; bool provenance; };
constexpr bool accepts(MODEL_MODEL::Channel channel,int anchor,Record r) noexcept {
 if(!r.provenance || !valid_route(r.route) || static_cast<unsigned>(r.metric)>2 ||
    r.point.numerator<0 || !r.point.denominator) return false;
 if(r.metric!=Metric::development_cost && r.point.numerator%r.point.denominator!=0) return false;
 return MODEL_MODEL::accepts(channel,anchor,r.point);
}
// Exact symbolic ancestry cardinalities, not material existence or forecasts.
constexpr LONGA combinations(unsigned k) noexcept {
 if(k>FOUNDERS) return 0;
 LONGA n=1;
 for(unsigned i=1;i<=k;++i) n=n*(FOUNDERS-i+1)/i;
 return n;
}
constexpr LONGA total() noexcept {
 LONGA n=0;
 for(unsigned k=1;k<=FOUNDERS;++k) n+=combinations(k);
 return n;
}
inline constexpr Route forward{founder(5),founder(13),bigbang(founder(5),founder(13)),1};
inline constexpr Route reverse{founder(13),founder(5),bigbang(founder(13),founder(5)),2};
static_assert(valid_route(forward)&&valid_route(reverse));
inline constexpr auto logic=ORXORANDXAND(forward.left,forward.right);
static_assert(logic.valid && logic.OR==8224 && logic.XOR==8224 && logic.AND==0);
static_assert(logic.XAND==UNIVERSE-8224);
inline constexpr auto left_logic=ORNORPOR(forward.left,forward.right);
static_assert(inverse_witness(left_logic,logic));
static_assert(left_logic.NOR==UNIVERSE-8224);
static_assert(left_logic.POR.left==32 && left_logic.POR.right==8192);
static_assert(ORNORPOR(reverse.left,reverse.right).POR.left==8192);
static_assert(inverse_witness(ORNORPOR(founder(5),founder(5)),
 ORXORANDXAND(founder(5),founder(5))));
static_assert(!inverse_witness(ORNORPOR(founder(36),founder(5)),logic));
static_assert(!inverse_witness({8224,0,{32,8192},true},logic));
static_assert(ORXORANDXAND(founder(5),founder(5)).AND==32);
static_assert(!ORXORANDXAND(founder(36),founder(5)).valid);
static_assert(forward.child.ancestry==reverse.child.ancestry && forward.witness_id!=reverse.witness_id);
static_assert(!valid_route({founder(5),founder(5),founder(5),3}));
static_assert(combinations(18)==9075135300ULL);
static_assert(total()==68719476735ULL);
static_assert(total()-FOUNDERS==68719476699ULL);
static_assert(accepts(MODEL_MODEL::Channel::cubic,2026,{forward,Metric::research_count,{2021,1,1,MODEL_MODEL::Evidence::historical},true}));
static_assert(!accepts(MODEL_MODEL::Channel::ninth,2026,{forward,Metric::research_count,{2026,1,1,MODEL_MODEL::Evidence::scenario},true}));
static_assert(!accepts(MODEL_MODEL::Channel::quadratic,2026,{forward,Metric::qualified_count,{2042,1,1,MODEL_MODEL::Evidence::scenario},true}));
}
// LOT 01: canonical COREAO composition unchanged. Route IDs are external
// custody references; uniqueness across records requires a separate ledger.
// Historical and future fixture values are synthetic, not evidence.
// No physical reaction, chemical feasibility, or predictive accuracy implied.
// Native MSVC compilation, attribution and chart runtime integration pending.
