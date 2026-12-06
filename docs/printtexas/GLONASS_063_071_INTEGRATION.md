<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# PRINTEXAS GLONASS-063 through 071

Baseline 650c3bb1b25a5df6c82f21ca482c03d1a019525f. Additive project-local 0BSD contracts; native NOT_TESTED. Prior GLONASS-062 routing and historical PDF evidence remain unchanged.

| ID | Scope | Source |
|---|---|---|
| 063 | RX source custody and signed residual | shared/PRINTEXAS_RX_DREAM.hpp |
| 064 | COREAO optical reference and mirror | shared/PRINTEXAS_COREAO_MIRROR.hpp |
| 065 | Actual DREAM destination signature and BYLIGHT decoder | shared/PRINTEXAS_RX_DREAM.hpp |
| 066 | Four NOREAD guards, one protected PYREAD | shared/PRINTEXAS_NOREAD.hpp |
| 067 | Z-WALKER flat ring table and two NULL terminals | shared/PRINTEXAS_Z_WALKER.hpp |
| 068 | Persistent transaction recovery decisions | shared/PRINTEXAS_DREAM_PERSISTENT.hpp |
| 069 | WINKLE retained landing and separate geometric coordinates | shared/PRINTEXAS_DREAM_WINKLE.hpp |
| 070 | WINKLE checkpoint reconciliation and generation succession | shared/PRINTEXAS_DREAM_WINKLE.hpp |
| 071 | Alternating WINKLE DIMPLE WINKLE and crest-tip coordinates | shared/PRINTEXAS_WINKLE_DIMPLE.hpp |

TX remains printer output; RX is acquisition, digital CMY transport, reconstruction and optional PDF packaging. Sensor RGB acquisition precedes CMY conversion; mirrors redirect optical light before digital decoding. The RX adapter expects interleaved digital CMY input to DREAM STAGE. Retain independent ORIGINAL, ACQUISITION, RECONSTRUCTION and PUBLICATION identities. Compare acquisition against reconstruction separately from original versus acquisition and PDF packaging fidelity. No physical scanner, printer or PDF codec is implemented.

COREAO palette is illustrative: black core, white center, yellow/magenta YIN, purple/lilac YANG, cyan wrapper, French cold grey reference AIRGAP. Actual optical calibration and actual isolation not established.

NOREAD guards 01/02 inbound, 03/04 outbound. Pair receipts are checked for roles, distinct guard/reviewer handles, matching segment coordinates, and mandatory checks; unknown HOLD, explicit failure quarantine. No guard executes payloads. Pair reviewability is not proof of authenticated independent validation or permission to execute. XOR is not a majority vote or bypass. NULL FRONT and NULL REAR terminate forwarding without automatic evidence erasure. No real media filter, steganography detector, OS sandbox or hardware isolation implemented. Prime numbers do not establish visual hazard; use independently verified presentation criteria, static previews and no autoplay. Z-WALKER coordinates are descriptive and do not grant access.

Persistent DREAM: durable intent before effects, independently observe destination, reconcile exact accepted prefix and independently derived digest, persist candidate coordinate, then reconcile reservation release. Unknown is not absent. Retry only same transaction identity after authoritative absence; a matching commit is reconciled rather than replayed. Proposed append-only journal plus A/B checkpoints require native durable serialization, flush ordering, crash recovery and transaction identity enforcement. No exactly-once claim. Physical print effects are separately uncertain.

WINKLE: ASCEND, CREST, CRESTFALL, LAND, WINKLE. LAND is candidate; WINKLE requires independent persisted readback. Generation must advance exactly one; actual predecessor checkpoint identity/authentication still pending. Coordinates are not authorization. Zero acceptance does not create a positive landing. Geometric table depth and exact transaction byte offset remain distinct.

GLONASS-071 authored geometry baseline +360,-180,+360 radius 300. Last observed interactive UI +60,-180,+60 radius 300 retained separately; not a physical measurement or a silent baseline mutation. Tips at outer crests only. Geometry cannot establish nozzle PSI. Inkjet droplet ejection and laser toner deposition are distinct. No actuation.

Review refinements: consolidate 063/065 into RX_DREAM; bind independent reference to acquisition/revision/protocol/offset; check total measured length; explicit failure dominates unknown in NOREAD; distinct guard and reviewer handles; bind prefix digest to transaction and prefix length; recompute recovery before LAND; check generation succession. All are draft source-level changes, not executed tests.

Qualification HOLD: native MSVC/CTest, actual DREAM reservation orchestration, crash tests before/during/after destination commit and checkpoint write, corrupt/replayed records, partial acceptance, reservation release, end-to-end page equality, native PDF fixture, guard isolation, independent accessibility testing, actual cryptographic verifier, third-party component admission. No imports of nginx or renderer code; no new external dependencies. Prior reported PDF pass remains unverified. No main merge or release.
