<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Reserved slot custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

Additive [C++20 witness](../shared/slot_custody.hpp) for the nine-position schema in [WEB9.X NiteRex](WEB9X_NITEREX_CURRENT.md) and [OSI7 non-loss](WEB9X_OSI7_NONLOSS_CONTRACT.md). Related: [audit topology cardinality](AUDIT_TOPOLOGY_CARDINALITY.md).

Slots 1 through 6 retain their historical proposed input roles (CSS, XHTML/HTML, inert JS reference, Java reference, CSV, SVN metadata). Slots 7 through 9 remain reserved with no active payload. Prior certificate-chain experiments remain retired and are not implemented here. Capacity, identity, occupancy, qualification and authorization are separate. The fixture records no observed live payloads or grants, not a claim about a running browser.

The eligibility predicate is a conservative structural check of supplied fields, not a trusted authorization service. It requires a qualified, occupied, explicitly authorized record in slots 1 through 6. Even a forged qualified record in 7 through 9 is rejected by this predicate; reassignment requires a new explicitly approved protocol. The positive test is synthetic and grants nothing. Retired evidence remains outside active schema payloads.

Static assertions check all nine positions, empty/unauthorized defaults, reserved positions, invalid identifiers and negative state/occupancy/authorization combinations. No renderer, certificate handling, network access, standard-library dependency or workflow is introduced. Native MSVC compilation, integration and full attribution reconciliation remain HOLD. This is a structural witness, not security certification.
