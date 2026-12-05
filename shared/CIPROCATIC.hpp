// SPDX-License-Identifier: 0BSD
#pragma once

// CIPROCATIC METHOD C++20
// EXPLORATORY / LAB extension of diaery/ARTISM.md.
//
// Artistic source of this method: a newly generated watercolor study of a
// Nile-inspired nature vista with soft edges, even brush rhythm, river,
// vegetation, birds, sailboat, distant architecture and atmospheric depth.
//
// Historical boundary:
// Ancient Egyptian and later Nilotic art do contain Nile scenes rich in
// plants, animals and water imagery. Ancient Egyptian painting, however, is
// generally graphic/symbolic and commonly uses bold outlines and flat areas;
// this method therefore does NOT claim that modern watercolor soft-edge
// handling was the canonical ancient-Egyptian vista technique.
// "vista" is an Italian-derived word meaning view/sight, from vedere/Latin
// videre; its English etymology is not assigned to ancient Egypt here.
//
// ARTISM custody remains:
// observation — constructive suggestion — provenance.
// No score of artistic worth and no compulsory correction.

namespace SWE::ARTISM::CIPROCATIC {

enum class Edge : unsigned char { soft, firm };
enum class Stroke : unsigned char { even, accented };
enum class Plane : unsigned char { foreground, river, distance, sky };
enum class Crescendo : unsigned char { quiet, rising, crest, release };

struct BrushPass {
    Plane plane;
    Edge edge;
    Stroke stroke;
    Crescendo crescendo;
    unsigned weight;
};

struct Vista {
    BrushPass passes[9];
    unsigned count;
    bool provenance;
};

// CIPROCATIC is a compositional method, not a physical paint simulator.
// "Crescendo" means increasing/decreasing visual emphasis across passes.
constexpr bool VALID(const Vista& v) noexcept {
    if(!v.provenance || v.count==0u || v.count>9u) return false;
    bool has_soft=false, has_even=false, has_river=false;
    bool has_rise=false, has_crest=false, has_release=false;
    for(unsigned i=0u;i<v.count;++i) {
        const auto& p=v.passes[i];
        if(p.weight==0u) return false;
        has_soft |= p.edge==Edge::soft;
        has_even |= p.stroke==Stroke::even;
        has_river |= p.plane==Plane::river;
        has_rise |= p.crescendo==Crescendo::rising;
        has_crest |= p.crescendo==Crescendo::crest;
        has_release |= p.crescendo==Crescendo::release;
    }
    return has_soft && has_even && has_river &&
           has_rise && has_crest && has_release;
}

// A bounded nine-pass watercolor vista witness:
// quiet foreground — rising river — visual crest — atmospheric release.
// The repeated even/soft passes keep the transition continuous while
// accented crest passes provide contrast without redefining source geometry.
inline constexpr Vista NILE_INSPIRED_WATERCOLOR{{
    {Plane::foreground,Edge::soft,Stroke::even,Crescendo::quiet,1u},
    {Plane::foreground,Edge::soft,Stroke::even,Crescendo::rising,2u},
    {Plane::river,Edge::soft,Stroke::even,Crescendo::rising,3u},
    {Plane::river,Edge::soft,Stroke::even,Crescendo::crest,4u},
    {Plane::river,Edge::firm,Stroke::accented,Crescendo::crest,5u},
    {Plane::distance,Edge::soft,Stroke::even,Crescendo::release,4u},
    {Plane::distance,Edge::soft,Stroke::even,Crescendo::release,3u},
    {Plane::sky,Edge::soft,Stroke::even,Crescendo::release,2u},
    {Plane::sky,Edge::soft,Stroke::even,Crescendo::quiet,1u}
},9u,true};

static_assert(VALID(NILE_INSPIRED_WATERCOLOR));
inline constexpr bool ANCIENT_EGYPTIAN_WATERCOLOR_TECHNIQUE_INFERRED=false;
inline constexpr bool EGYPTIAN_ORIGIN_OF_WORD_VISTA_INFERRED=false;
static_assert(!ANCIENT_EGYPTIAN_WATERCOLOR_TECHNIQUE_INFERRED);
static_assert(!EGYPTIAN_ORIGIN_OF_WORD_VISTA_INFERRED);

} // namespace SWE::ARTISM::CIPROCATIC
