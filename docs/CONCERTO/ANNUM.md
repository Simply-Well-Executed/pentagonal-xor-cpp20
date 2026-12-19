# ANNUM / JUNGIAN ROOF
SPDX-License-Identifier: 0BSD

User directive 2026-12-18: one temporal degree equals one calendar month;
maximum forward forecast is one rolling annum from issuance. Observation
aperture and physical/presentation rotation remain independent.

DEKATONGUE review: separate observation from prediction, calendar months from
fixed seconds, eligibility from empirical confidence. DEKATANA pass 1:
reject past targets and targets one second beyond the anniversary; invalid
coordinates HOLD. Pass 2: clamp leap-day and month-end from original date,
reject unrepresentable anniversary, preserve original issuance for descendants.

UTC civil calendar chosen for deterministic offline computation; leap seconds
excluded. Local civil anniversary/DST policy not established. No forecast
validity or probability guarantee follows from admission. Exact monthly
boundaries are computed from the original anchor; no fractional degree policy.

RUSHHOUR and CONCERTO_RUSHHOUR enforce direct issuance limits using existing
as_of and target epoch coordinates. The root-aware helper supports descendant
admission, but authenticated lineage persistence and enforcement at consumers
remain open. A new forecast must not relabel a chained forecast as independent.

BIOMIZZ: apply only to forecast admission, not retrospective valuation,
contractual maturities, reserves or liabilities beyond one year. Do not zero
or omit longer liabilities. Existing actuarial calculations unchanged pending
consumer audit and explicit forecast-versus-valuation interface.

Regression source: ANNUM.hpp static_assert; authored, not compiled here.
Required: native MSVC C++20 and CTest, direct and wrapper integration
fixtures, unchanged output on rejection, authenticated root provenance,
review of all forecast entry points and existing test compatibility.
No new external dependency, runtime network call or toolchain.
RELEASE HOLD. No changes to main or prior PR heads.
