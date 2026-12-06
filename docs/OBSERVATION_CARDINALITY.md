<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Observation cardinality and VISTA scheduling custody

EXPLORATORY | RELEASE=HOLD | 2026-12-05

[Checked cardinality](../shared/observation_cardinality.hpp) preserves the source parameters and distinguishes missing input, overflow and valid finite planned counts. Each observation pass reads every saved gate: E=loops*gates; P=loops*passes; snapshots=E*passes; scheduled steps=E+P. The model checks each multiplication and addition before use; explicitly supplied zero is valid. Counts are typed by field, not interchangeable. It adds no standard-library dependency.

[ VISTA observer](../shared/vista_cardinality_observer.hpp) derives its plan from the actual VISTA 9x9 constants, rather than redefining the scheduler. The plan is 54 gate executions, 27 observation passes, 162 snapshot reads and 81 scheduled steps. The observer borrows an existing Report without re-executing it and compares its counters only when explicit report presence and protocol agreement are supplied. The original report and separate flow consistency flag remain available. The existing VISTA header uses standard-library types; the generic cardinality header does not add them.

A five-bit mismatch mask retains all individual mismatches. Conformance uses the existing classifier, with explicit expected outcome; a negative control may pass while a mismatch remains visible. Matching counts do not prove correct order, complete source coverage, independent measurements, CPU cycles, authenticated execution or release eligibility. Flow consistency is a separate reported property, not an independent attestation. The caller retains exact source revision, workload, protocol, report lifetime and actual execution evidence. No original scheduler, workflow or source model modified. Twenty generic and three adapter assertions authored, not executed. Native MSVC compilation, runtime adapter tests, integration and attribution reconciliation remain HOLD.
