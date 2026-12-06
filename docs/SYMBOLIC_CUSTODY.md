<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Symbolic observer net

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[Symbolic custody](../shared/symbolic_custody.hpp) provides an independent borrowed-source observation contract for any lvalue payload, with family, route, optional route index, optional degree and explicit evidence. The caller retains source identity, lifetime, exact code points/bytes, unit, revision and protocol. No parsing, allocation, mutation, implicit normalization or execution of symbolic text. Temporary borrowing is rejected. Missing source HOLD; explicitly undefined INVALID; defined unevaluated SYMBOLIC; evaluated but unverified HOLD; verified EXACT; contradictory present flags CONTRADICTED. All sixteen Boolean combinations are asserted. A degree of three or more does not imply symbolic-only: exact cubic and higher-degree evaluations remain eligible, and lower-degree or non-polynomial expressions may be symbolic. Degree is not dimensionality, route index or seal depth.

## VISTA and DENISTHEGRIPPER

[Adapter](../shared/vista_symbolic_custody.hpp) references the existing NETWORK_PRIME APIs. VISTA^0 RAW identity retains the original representation. Generic RAW uses the canonical DENISTHEGRIPPER object, preserves constness, array extent and object identity. Positive endpoint levels 1,2,3,4,5,23 reuse POWER/WORD. The adapter observes bounded WALK descriptors without executing the walk; level 23 WALK remains invalid because the existing WALK bound is five. Other nonnegative endpoint levels remain supported by the existing unsigned level contract. No inference of intermediate visits from an endpoint. Existing VISTA 9x9 capture/verify/synthesize is a separate family contract, not a power exponent. No processing speed or physical network claim.

## Wider net and migration

| Source family | Custody requirement |
| --- | --- |
| VISTA 9x9 | retain pass identity and original observation |
| GammaGamma | retain source spelling and symbolic_only vs exact status; evaluator status alone is not independent verification |
| LONGA and JEWELS | retain named type, units, width, exact scale and independent witness |
| Polynomial/cubic and beyond | retain coefficients, degree, domain, roots/solutions and evaluation state independently |
| SEAL OF SEALS OF SEALS | retain root/branch/page/action identity, visibility, activation and separate evidence; a hidden action is not authority |
| DUTCH_FOLD SEAL and codecs | retain original payload and reversible route; no implied authentication |
| Unicode and arbitrary symbols | retain canonical bytes and typed count, display separately |

These are explicit migration requirements and generic observer coverage, not a claim that every existing caller has been wired. No existing algorithm or UI semantics changed. Endpoint fixtures cover seven named levels across four coordinates and 256 words (1820 cases), plus invalid bounds, unevaluated walks and RAW reference identity. All C++ assertions are authored, not executed. Native MSVC compilation, integration, declaration-wide migration and attribution reconciliation remain HOLD.
