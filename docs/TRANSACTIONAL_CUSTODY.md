<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Transactional occupancy custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

The [C++20 witness](../shared/transactional_custody.hpp) models the capacity and occupancy prerequisite of [THAILONGA FREQ](../diaery/THAILONGA_FREQ.md). It preserves all three input lane records and distinguishes invalid capacity, unequal logical counts, exhausted capacity and structural eligibility. Capacity may differ across lanes; the logical counts must agree. Default zero capacity does not imply available storage. Maximum count cannot advance without overflow. No source is mutated.

This is not a transaction implementation. Before a real append the host must validate all observations, backing storage, lifetime, bounds, independent authorization where applicable and exclusive writer/transaction scope; reserve all required storage before publishing any count change; handle failure without partial logical publication. The predicate cannot prove those prerequisites. The original FREQ API and native host remain unchanged. No concurrency, memory allocation or scientific qualification is claimed.

Ten static assertions are authored for positive and negative controls, including empty storage, differing capacities, invalid state, mismatched counts, exhaustion, maximum count and retained source. Native MSVC compilation, integration and attribution reconciliation remain HOLD. No standard-library headers, runtime dependencies or workflows introduced.
