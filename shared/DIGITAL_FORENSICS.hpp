// SPDX-License-Identifier: 0BSD
#pragma once
#include "FORENSIC_SCIENCES.hpp"

// DIGITAL_FORENSICS C++20
// Project model:
// FILE -> COPY/SHARE/OBSERVE (TWITCHING) -> FINGERPRINTS
//      -> REVERSE_ETCHING -> candidate provenance route.
//
// A digital fingerprint is an evidence witness. It does not by itself prove
// a person's identity, authorship, intent, consent, ownership, or causation.
namespace DIGITAL_FORENSICS {

using U64=unsigned long long;

enum class EVENT : unsigned char { COPY, SHARE, OBSERVE };

struct FILE_WITNESS {
    U64 content;
    U64 source;
    U64 destination;
};

struct FINGERPRINTS {
    U64 content_witness;
    U64 source_witness;
    U64 destination_witness;
    U64 observation_witness;
    bool provenance_preserved;
};

constexpr U64 ROTL(U64 x,unsigned r) noexcept {
    r&=63u;
    return r==0u?x:(x<<r)|(x>>(64u-r));
}

// Deterministic audit fingerprint only. Not a cryptographic hash.
constexpr U64 FINGERPRINT(U64 x) noexcept {
    x^=x>>30u;x*=0xBF58476D1CE4E5B9ULL;
    x^=x>>27u;x*=0x94D049BB133111EBULL;
    return x^(x>>31u);
}

struct TWITCHING {
    FILE_WITNESS file;
    EVENT event;
    U64 observation;

    constexpr FINGERPRINTS WATCH() const noexcept {
        return {FINGERPRINT(file.content),
                FINGERPRINT(file.source),
                FINGERPRINT(file.destination),
                FINGERPRINT(observation^ROTL(U64(event),17u)),
                true};
    }
};

struct ETCHING {
    U64 source;
    U64 destination;
    FINGERPRINTS fingerprints;
};

struct REVERSED_ETCHING {
    U64 candidate_source;
    U64 observed_destination;
    FINGERPRINTS fingerprints;
    bool candidate_route_only;
};

constexpr ETCHING ETCH(FILE_WITNESS file,
                       EVENT event,
                       U64 observation) noexcept {
    const TWITCHING twitch{file,event,observation};
    return {file.source,file.destination,twitch.WATCH()};
}

constexpr REVERSED_ETCHING REVERSE_ETCHING(ETCHING e) noexcept {
    // Reverse the audit direction while preserving the original fingerprints.
    // This reconstructs a candidate route, not a human attribution.
    return {e.source,e.destination,e.fingerprints,true};
}

constexpr bool REGRESSION() noexcept {
    constexpr FILE_WITNESS file{0x434F4E54454E54ULL,11u,29u};
    constexpr auto etched=ETCH(file,EVENT::COPY,7u);
    constexpr auto reversed=REVERSE_ETCHING(etched);
    return etched.fingerprints.provenance_preserved&&
           reversed.candidate_route_only&&
           reversed.candidate_source==11u&&
           reversed.observed_destination==29u&&
           reversed.fingerprints.content_witness==
               etched.fingerprints.content_witness;
}
static_assert(REGRESSION());

inline constexpr auto UMBRELLA=FORENSIC_SCIENCES::FORENSIC_DOMAIN::DIGITAL_FORENSICS;
inline constexpr bool TWITCHING_IS_COPY_SHARE_OBSERVE_MODEL=true;
inline constexpr bool FINGERPRINT_IS_CRYPTOGRAPHIC_HASH=false;
inline constexpr bool MATCH_PROVES_HUMAN_IDENTITY=false;
inline constexpr bool MATCH_PROVES_AUTHORSHIP=false;
inline constexpr bool MATCH_PROVES_INTENT=false;
inline constexpr bool MATCH_PROVES_CONSENT=false;
inline constexpr bool MATCH_PROVES_OWNERSHIP=false;
inline constexpr bool SAME_BYTES_ERASE_PROVENANCE=false;
inline constexpr bool REVERSE_ETCHING_PROVES_CAUSATION=false;
inline constexpr bool FAILURE_BECOMES_POLICY=false;
inline constexpr bool RELEASE_AUTHORIZED=false;

} // namespace DIGITAL_FORENSICS
