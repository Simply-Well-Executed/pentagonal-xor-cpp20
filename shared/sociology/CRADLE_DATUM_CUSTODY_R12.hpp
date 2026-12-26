// SPDX-License-Identifier: 0BSD
#pragma once
#include "CRADLE_DATUM_HAZARD_R11.hpp"
namespace SWE::sociology::CRADLE_DATUM_CUSTODY_R12 {
namespace H=CRADLE_DATUM_HAZARD_R11;
namespace R=H::R;
// Supplemental snapshot, not a HAODA wire field or authenticated receipt.
// Preserve even malformed raw observations. No normalization or promotion.
struct Snapshot final {
 H::Datum datum;
 R::Value observation;
 bool review_asserted;
 H::Flag annotation;
};
constexpr Snapshot retain(H::Datum d,R::Value v,bool review) noexcept {
 return {d,v,review,H::annotate(d,v,review)};
}
constexpr bool same_datum(H::Datum a,H::Datum b) noexcept {
 return a.source==b.source&&a.revision==b.revision&&a.id==b.id&&
 a.dates.first==b.dates.first&&a.dates.last==b.dates.last&&
 a.dates.target==b.dates.target;
}
constexpr bool same_value(R::Value a,R::Value b) noexcept {
 return a.status==b.status&&a.numerator==b.numerator&&a.denominator==b.denominator;
}
constexpr bool same_flag(H::Flag a,H::Flag b) noexcept {
 return a.reasons==b.reasons&&a.time.coverage==b.time.coverage&&
 a.time.gap_days==b.time.gap_days&&a.time.yellow==b.time.yellow&&
 same_datum(a.subject,b.subject);
}
// Internal consistency is not evidence validity or independent review.
constexpr bool consistent(const Snapshot& s) noexcept {
 return same_flag(s.annotation,H::annotate(s.datum,s.observation,s.review_asserted));
}
// Requires a separately retained reference; not cryptographic authentication.
constexpr bool matches(const Snapshot& candidate,const Snapshot& retained) noexcept {
 return consistent(candidate)&&consistent(retained)&&
 same_datum(candidate.datum,retained.datum)&&
 same_value(candidate.observation,retained.observation)&&
 candidate.review_asserted==retained.review_asserted&&
 same_flag(candidate.annotation,retained.annotation);
}
inline constexpr bool AUTHENTICATED=false,RELEASE_HOLD=true;
}
