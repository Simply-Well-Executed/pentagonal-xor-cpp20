// SPDX-License-Identifier: 0BSD
#pragma once
#include "BETABEE.hpp"
namespace FEDRESERVEWIFIHOTSPOT {
    enum class Source : unsigned char {
        xe, cnbc, yahoo, fred, treasury, bls, amazon
    };
    enum class Evidence : unsigned char {
        missing, indicative, verified, stale, restricted
    };
    struct ObservationGate {
        Source source;
        Evidence evidence;
        bool provenance;
        bool units;
        bool time;
        bool authorized_use;
    };
    constexpr bool qualified(ObservationGate a) noexcept {
        return static_cast<unsigned>(a.source) < 7 &&
            a.evidence == Evidence::verified &&
            a.provenance && a.units && a.time && a.authorized_use;
    }
    // Required inputs depend on the scenario, not all seven publishers.
    // This gate accepts a prequalified economic input, never a market quote.
    struct EconomicGate {
        bool price, cost, volume, fixed, grade, yield, custody;
    };
    constexpr Result qualified_flight(EconomicGate g, Input a) noexcept {
        if (!(g.price && g.cost && g.volume && g.fixed &&
              g.grade && g.yield && g.custody))
            return {0, 1, Flight::hold};
        return BETABEE(a);
    }
    static_assert(!qualified({Source::amazon, Evidence::indicative,
                             true,true,true,true}));
    static_assert(qualified({Source::bls, Evidence::verified,
                            true,true,true,true}));
    static_assert(qualified_flight({true,true,true,true,true,false,true},
        {2275,180,10,2,-170667,100}).direction == Flight::hold);
}
// Native MSVC compilation pending. No network operations.
