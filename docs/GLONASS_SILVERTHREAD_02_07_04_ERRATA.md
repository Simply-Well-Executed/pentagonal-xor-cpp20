# GLONASS SILVERTHREAD 02 through 07: additive ERRATA
SPDX-License-Identifier: 0BSD

Baseline: 025625e4d806672f1e8cff96b8d9184ad236c9d7.
Preserve E01-E32 and previous source blobs. Gates 03, 05 and 06 were not
implemented at baseline; lessons about those gates are design obligations,
not observed test results. 02 revision 02: 66885990fcc50d714b3ba0fe00f91b900ead2759.
04 commencement: ea1907323b318c434c84eb6d935c145b7df723aa.

E33: Shared validity in 02 masks isolated faults. New audit compares each
claimed aggregate against bounded recomputation and distinguishes NOT_EVALUATED.
E34: Untrusted aggregate arithmetic can overflow. Compare supplied values
without performing arithmetic on them; only recompute admitted inputs.
E35: Five arithmetic points are not independent source witnesses.
Claimed REPORT valid/qualified flags are not trusted or audited as claims;
the new bond is derived from recomputed numerical fields and domain checks.
E36: Gate 03 composition must prove disjoint observation identity and common
units/scales; additive sufficient statistics alone do not prove eligibility.
E37: Gate 04 multicast must retain source datum and revision; descriptor
count is transport occupancy, not sample size. Admission is all-or-none.
E38: Gate 04 buffer admission must reject insufficient capacity and duplicate
destinations before writing. Serial completion uses ticket, destination,
datum and revision; caller receipt is not authenticated.
E39: Routed mode in 04 only permits cross-domain delivery; no actual route
lookup, access control, hop limit, driver binding or network conformance.
E40: Frame sequence currently equals the next descriptor head; multicast
consumes multiple tickets. Gate 05 must distinguish frame and delivery
sequence spaces and bind them to epoch and source. No replay/rekey guarantee.
E41: Gate 06 must retain original ERRATA and bind durable commit receipts
to source snapshots; queue completion is not a durable or atomic commit.
E42: Gate 07 statistics must consume canonical source records once, not
transport copies. Preserve units, denominator, original order and outliers.
E43: Bounded TX storage is a project-local reference, not recovered MEMORY_JEWEL,
pressed GOLDENFOLD, DMA, or a physical silica airgap; these integrations remain open.
E44: Written fixtures, including negative cases, are not executed test evidence.
Native MSVC NOT_TESTED; independent rights review HOLD.

Release HOLD. No clinical data or physical hardware claims. No merge or deletion.
