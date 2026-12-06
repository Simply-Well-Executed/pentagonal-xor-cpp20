<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# OVULATIONMAXIS / GLONASS-073 integration

Baseline 000ad2eb725f083cb8685f40046012d5b2518039. EXPLORATORY; RELEASE=HOLD; native NOT_TESTED.

The [OVULATIONMAXIS adapter](../../diaery/ovulationmaxis.hpp) composes the existing [DIAERY longitudinal uncertainty contract](../../diaery/glonass_073_longitudinal.hpp) without changing it. [L01–L09](GLONASS_073_LONGITUDINAL.md) and [B01–B09](GLONASS_073_DIAERY_PROVENANCE.md) retain their existing identities and qualification limits.

A relative time interval is acquisition time minus ovulation origin, with conservative absolute timing bounds added. Both timestamps must share a documented time axis. The origin can be estimated or observed, with source, protocol, subject and cycle identity; symbolic or unknown origins are rejected. Within one identical cycle-origin record, the shared origin cancels for chronology, so acquisition bounds alone determine BEFORE, AFTER or OVERLAP. The existing scalar measurement comparison remains independent of chronological separation. No claim of causal phase effect, clinical significance or fertility prediction. Cross-cycle comparisons are deliberately HOLD pending a separate registration protocol. The symbolic 23-day interval is inherited from the existing header, never a clinical default. The superseded 23 Hz hypothesis remains historical evidence.

Synthetic static assertions exercise relative bounds crossing zero, chronological reversal, touching intervals, symbolic origin rejection, cycle mismatch, missing timing bounds and subject mismatch. Native execution and independent clinical review remain NOT_TESTED. Timing source handles and review flags are caller-supplied witnesses, not authenticated provenance. No actual patient records, phase classification, imaging registration solver or hardware integration is supplied.

Preserve PENTAPI four named direct actions, explicit activation, automatic ROOT return following actual completion and retained audit. Existing PDF, printer, scanner, sprayer inspection and fire investigation evidence custody are unchanged. No new dependencies or workflows. Attribution covers original project-local text and code only; external clinical references are not relicensed.
