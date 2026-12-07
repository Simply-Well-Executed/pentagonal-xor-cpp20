// SPDX-License-Identifier: 0BSD
#pragma once
#include "COREAO.hpp"
#include "COTS_CAPABILITY.hpp"
#include "../FEDRESERVEWIFIHOTSPOT/MODEL_MODEL.hpp"
namespace COOKBOOK_TEMPORAL {
enum class Metric : unsigned char { commodity_price, usable_yield, freight,
 wage, cots_price, revenue, variable_cost, fixed_cost, operating_profit };
struct Record {
 Metric metric;
 MODEL_MODEL::Point point;
 unsigned material_id;
 unsigned capability_id;
 bool provenance;
 bool grade_verified;
};
constexpr bool accepts(MODEL_MODEL::Channel channel,int anchor,Record r) noexcept {
 if(static_cast<unsigned>(r.metric)>8 || !r.provenance ||
    r.material_id>COOKBOOK_PHYSICS::FOUNDERS ||
    r.capability_id>COOKBOOK_COTS::capabilities) return false;
 if((r.metric==Metric::commodity_price || r.metric==Metric::usable_yield)
     && (!r.material_id || !r.grade_verified)) return false;
 if(r.metric==Metric::cots_price && !r.capability_id) return false;
 return MODEL_MODEL::accepts(channel,anchor,r.point);
}
// Existing COTS_ROI.md baseline: hypothetical monthly USD 265.
// Annual operating surplus, USD, constant scenario. Not observed history.
constexpr MODEL_MODEL::Point baseline(int anchor,int year) noexcept {
 return MODEL_MODEL::forecast(anchor,year,0,0,3180,1);
}
static_assert(baseline(2026,2041).numerator==3180);
static_assert(!MODEL_MODEL::accepts(MODEL_MODEL::Channel::ninth,2026,baseline(2026,2026)));
static_assert(accepts(MODEL_MODEL::Channel::cubic,2026,
 {Metric::commodity_price,{2021,100,1,MODEL_MODEL::Evidence::historical},1,0,true,true}));
static_assert(!accepts(MODEL_MODEL::Channel::cubic,2026,
 {Metric::commodity_price,{2021,100,1,MODEL_MODEL::Evidence::historical},1,0,true,false}));
static_assert(!accepts(MODEL_MODEL::Channel::ninth,2026,
 {Metric::cots_price,{2026,100,1,MODEL_MODEL::Evidence::current},0,19,true,true}));
static_assert(COOKBOOK_PHYSICS::FOUNDERS==36);
static_assert(COOKBOOK_COTS::capabilities==18);
}
// LOT 00: additive adapter. Existing material, energy, readiness and ROI
// algorithms unchanged. Identity fields use 1-based IDs; zero is not applicable.
// Metric-specific units, currency, exact date, vintage and evidence hash must
// be checked by external custody before setting provenance=true.
// Native MSVC compilation and rendering integration remain pending.
