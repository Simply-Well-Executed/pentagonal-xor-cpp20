<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# OVULATIONMAXIS independent channels

Baseline 32c0cdba3a3e6f6610efc0682564f850fe904a9b. EXPLORATORY; RELEASE=HOLD; native NOT_TESTED.

The [independent-channel header](../../diaery/ovulationmaxis_channels.hpp) composes the existing OVULATIONMAXIS timing and DIAERY measurement contracts. Electrical activity uses microvolts and force uses newtons. Each channel has its own subject, source, acquisition, protocol and uncertainty witnesses; different cohorts are never fused into a patient or a paired measurement. Only measured records with valid supplied bounds are admitted for comparison. Unknown, symbolic and derived inputs HOLD. One channel failing validation does not erase the other channel's result.

Structural stiffness, elastic modulus and displacement remain UNKNOWN in every output; no conversion from EMG to force or from either to tissue mechanics. The symbolic 23-day cycle remains inherited from the existing timing contract. No clinical coefficients, clinical records, or physical actuation added.

Synthetic static assertion fixtures cover independent separation and overlap, reverse chronology, wrong-unit rejection, symbolic evidence rejection, missing bounds and empty geometry. Compilation and independent clinical validation are NOT_TESTED. Source and reviewer identifiers are caller-supplied, not authenticated. No new dependencies, workflows, native UI changes or clinical qualification. Existing B01–B09 and L01–L09 registries and PRINTEXAS workstreams are retained. MAXIMUM ASSIST remains governed by ACCESSIBILITY.md and PENTAPI, with four named direct actions and retained audit.

Clinical reference pointers previously discussed: C03 https://pubmed.ncbi.nlm.nih.gov/26311960/ (electrical activity); C01 https://pubmed.ncbi.nlm.nih.gov/41851700/ (force). Exact extraction and cohort verification remain HOLD. These external publications are not imported or relicensed.
