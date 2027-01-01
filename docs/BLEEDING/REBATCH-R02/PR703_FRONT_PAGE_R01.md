# BLEEDING R01 — Universal Bleed program outlook

**DRAFT. RELEASE HOLD.** This PR proposes one program for three operand cases, with a distinct implementation station and validation station for each. The scope is the plan, the reference data and review criteria. The program has **3 projects, 6 stations, 6 batches, 36 planned lots, 57 dependency edges and 64 literal test vectors**. Independent acceptance is **0/36**.

Start with the [program index](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/README.md). The [operand contract](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/CONTRACT.md) defines what the cases mean. The [lot register](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/LOTS.tsv) and [expected vectors](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/VECTORS.tsv) are committed at this exact revision so later reviews can reconstruct the proposed work without relying on the PR text.

## What changed

The two numeric requests name one concrete target apiece. The null request has its own identity. The proposed result for null preserves both records and leaves the choice open. This gives the reviewer a way to compare two builds without silently issuing an instruction to use either of them.

| Request | Project | Implementation | Validation | Exact expectation |
| --- | --- | --- | --- | --- |
| `0` | [PE32](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/PE32.md) | P0-I | P0-V | Win32 x86, `014C / 010B`, MATCH_0 |
| `1` | [PE32+](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/PE32_PLUS.md) | P1-I | P1-V | AMD64, `8664 / 020B`, MATCH_1 |
| Explicit null operand | [PE64](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/d6e0b367d0c98f492fbd8cc8a45b32c2d6be2745/docs/BLEEDING/PE64.md) | PN-I | PN-V | Ordered observation of both records, PAIR_ONLY, no selected member |

**Open design decision for L05 and L06.** PE64 is the requested project-local name for the third case. Ordered observation is the proposed behavior. An empty input, unknown tag, numeric zero or missing member cannot trigger a default 64-bit choice. [Microsoft PE Format](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format) defines PE32 and PE32+ image Magic values. This proposal creates no new Machine assignment, Magic number, third binary ABI or executable loader.

## Why the XOR needs an exact check

The [ACL wildcard analogy](https://www.cisco.com/c/en/us/support/docs/security/ios-firewall/23602-confaccesslists.html) yields a useful population of counterexamples. Machine words differ in six positions. Treating all six positions as independent wildcards admits 64 values. The project needs the two named endpoints.

| Evidence | Zero | One | XOR |
| --- | --- | --- | --- |
| Machine | `0x014C` | `0x8664` | `0x8728` |
| Image Magic | `0x010B` | `0x020B` | `0x0300` |
| Logical field key | `0x014C010B` | `0x8664020B` | `0x87280300` |

- The predicate `(machine & 0x78D7) == 0x0044` has **62 extra matches**. It belongs in the diagnostic tests only.
- Fixture **N08** demonstrates that `0x0044 XOR 0x876C` also equals `0x8728`. Both full keys in that example are outside the requested set even though their combined XOR matches. Check both exact roles first.
- The proposed PN projection is `0x014C010B8664020B`. Recover the left and right halves separately. Keep the original inputs, revision, provenance and null tag outside that word. Never derive a missing artifact from its numeric peer.
- The logical keys are comparison values. The fields live in separate header locations. A successful comparison cannot authenticate, rewrite, translate, install or launch an image.

## Reading the work breakdown

Each batch contains three implementation lots and three independent validation lots. Each project owns 12 lots. The station chapters specify the entry, procedure, evidence, exit and withdrawal path for every lot. The matrix below is the original acceptance checklist. Each box remains open until its original entry and exit requirements are independently evidenced.

L01 and L03 are the independent roots. A validator may prepare an oracle before examining the candidate. Each dependent acceptance requires its listed predecessors. A failure on one native path blocks the affected join while unrelated work may continue. A change after freeze receives its own run record and retains the original failure.

**Current closure audit:** [all 36 lots and blockers](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c28555834f86d61e0ad90a679c5a90cfaedec43b/docs/BLEEDING/FRONT_PAGE_CLOSURE_AUDIT_R01.md). Author work only (not acceptance):

- [x] L01 specification delivered
- [x] L03 specification delivered
- [x] L02 challenge preparation delivered
- [x] L04 challenge preparation and freshness supplement delivered
- [x] [B01 L01/L03 runtime review preparation](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/38cacfcad3aac471f8f9f3bcf90f3dd95edf5e8d/docs/BLEEDING/DEBATE_B01_ROOT_RUNTIME_R01.md): 1,308 authored cases, model 0 mismatches; MSVC NOT_TESTED.

- [x] [B01 root review handoff and 24 transport challenges](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/DEBATE_B01_ROOT_REVIEW_HANDOFF_R01.md) delivered; 24/24 author model expectations matched; native NOT_TESTED.
- [x] [Previous full PR description preserved verbatim](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/PR703_DESCRIPTION_ARCHIVE_R01.md) before front-page compaction.

User authorized continuation in chat; this is not an independent review or release decision.

Original acceptance boxes below remain open: 0/36 accepted. L01/L03 independent review first; 34 dependent lots blocked. Release HOLD.

### B01 — Request semantics and review

- [ ] **L01 P0-I** — Define the zero request. Start from the pinned brief. *P0 operand specification and annotated example.*
- [ ] **L02 P0-V** — Challenge zero and absence. Requires L01. *Independent request truth table and review notes.*
- [ ] **L03 P1-I** — Define the one request. Start from the pinned brief. *P1 request specification and named example.*
- [ ] **L04 P1-V** — Challenge the right-hand role. Requires L03. *Independent one-case decision table and preserved sentinels.*
- [ ] **L05 PN-I** — Specify the null operand. Requires L01, L03. *PN proposal, alternatives and explicit decision request.*
- [ ] **L06 PN-V** — Review null semantics independently. Requires L02, L04, L05. *Null-state truth table, decision and dissent record.*

### B02 — Record layout and exact inversion

- [ ] **L07 P0-I** — Represent the Win32 source. Requires L02. *P0 record definition and checked conversion specification.*
- [ ] **L08 P0-V** — Reconstruct Win32 independently. Requires L07. *Field trace, inverse results and negative controls.*
- [ ] **L09 P1-I** — Represent AMD64 without implicit widening. Requires L04. *P1 layout rationale and inverse examples.*
- [ ] **L10 P1-V** — Audit high-bit handling. Requires L09. *High-bit challenge trace and output deltas.*
- [ ] **L11 PN-I** — Encode the ordered observation. Requires L06, L07, L09. *PN projection definition, inverse and sidecar schema.*
- [ ] **L12 PN-V** — Recover and challenge both roles. Requires L08, L10, L11. *Round-trip trace, order mutations and provenance controls.*

### B03 — Comparator and negative controls

- [ ] **L13 P0-I** — Implement exact P0 matching. Requires L08. *P0 candidate diff and reviewable branch table.*
- [ ] **L14 P0-V** — Enumerate the P0 boundary. Requires L13. *P0 enumeration receipts and first differing input.*
- [ ] **L15 P1-I** — Implement exact P1 matching. Requires L10. *P1 comparator and named exclusion list.*
- [ ] **L16 P1-V** — Enumerate the P1 boundary. Requires L15. *AMD64 enumerations and exclusion receipts.*
- [ ] **L17 PN-I** — Compose the reversible witness. Requires L12, L13, L15. *Pair comparator design and rollback witness.*
- [ ] **L18 PN-V** — Measure wildcard overreach. Requires L14, L16, L17. *Wildcard census, false-pair example and corruption trace.*

### B04 — TARGETTING integration contract

- [ ] **L19 P0-I** — Bind the x86 build to TARGETTING. Requires L14. *Win32 manifest, field mapping and rollback procedure.*
- [ ] **L20 P0-V** — Check x86 numerical invariants. Requires L19. *Per-case Win32 comparison and ledger snapshots.*
- [ ] **L21 P1-I** — Bind AMD64 to its controls. Requires L16. *AMD64 source map and control-to-candidate comparison.*
- [ ] **L22 P1-V** — Check AMD64 numerical invariants. Requires L21. *AMD64 field trace and reconciliation report.*
- [ ] **L23 PN-I** — Reconcile the two TARGETTING traces. Requires L18, L19, L21. *PN comparison report specification and discrepancy example.*
- [ ] **L24 PN-V** — Validate cohort isolation. Requires L20, L22, L23. *Negative cohort fixture report and ordered difference list.*

### B05 — Native qualification and recovery

- [ ] **L25 P0-I** — Stage the 32-bit build. Requires L20. *Win32 build recipe and revision-bound output inventory.*
- [ ] **L26 P0-V** — Qualify Win32 execution. Requires L25. *Raw x86 configure, link, CTest and process evidence.*
- [ ] **L27 P1-I** — Stage the 64-bit build. Requires L22. *AMD64 build recipe, artifact inventory and instruction log.*
- [ ] **L28 P1-V** — Qualify AMD64 execution. Requires L27. *Native AMD64 logs, control receipts and memory evidence.*
- [ ] **L29 PN-I** — Prepare the paired evidence set. Requires L24, L25, L27. *Evidence manifest, bounded staging plan and interruption schedule.*
- [ ] **L30 PN-V** — Exercise recovery and limits. Requires L26, L28, L29. *PN failure-injection, accounting and recovery receipts.*

### B06 — Evidence handoff and disposition

- [ ] **L31 P0-I** — Assemble the P0 handoff. Requires L26. *P0 handoff manifest and withdrawal record.*
- [ ] **L32 P0-V** — Decide P0 readiness. Requires L31. *P0 disposition, reviewer identity, dissent and residual risks.*
- [ ] **L33 P1-I** — Assemble the P1 handoff. Requires L28. *P1 handoff manifest and invalidation exercise.*
- [ ] **L34 P1-V** — Decide P1 readiness. Requires L33. *P1 decision with reviewer scope, evidence and exceptions.*
- [ ] **L35 PN-I** — Assemble the program review. Requires L30, L32, L34. *Program dossier, dependency closure and proposed disposition.*
- [ ] **L36 PN-V** — Decide the three-project scope. Requires L32, L34, L35. *Signed or otherwise attributable decision and retained exceptions.*


## Current evidence and historical custody

- [Full previous PR description, verbatim](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/PR703_DESCRIPTION_ARCHIVE_R01.md) retains every earlier supplement and link, including BIOFIZZ/DEBATE/STATISTA, NOP-CX, LADDERDI, NORP, GROUND XI, VOXUM, UNBLOCKEDNCHANGE, IDR and SILVERTHREAD. Historical claims are not current qualification.
- [All 36 lots and their unmet dependencies](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/FRONT_PAGE_CLOSURE_AUDIT_R01.md).
- [B01 root runtime corpus and native handoff](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/DEBATE_B01_ROOT_RUNTIME_R01.md); [new separate root review handoff](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/DEBATE_B01_ROOT_REVIEW_HANDOFF_R01.md).
- [SDC04 abstract raw-byte qualification overlay](https://github.com/Simply-Well-Executed/pentagonal-xor-cpp20/blob/c6800f791a086416d9023a37d30bd8512adac1c6/docs/BLEEDING/SILVERTHREAD-DURABLE-R01/SDC04_PERSISTENCE_QUALIFICATION_R01.md); SDC01 not frozen, SDC04 remains PLANNED. Separate SDC 15-lot/28-edge graph unchanged.

Current commit for this index: `c6800f791a086416d9023a37d30bd8512adac1c6`. No native MSVC execution or independent PENCE claimed. No merge or release. The authoritative lot and vector registers, original dependency edges, exact offline MSVC C++20 toolchain requirements, ALONZ WIDE64 and aggregate 4GiB limit remain unchanged. Failure never becomes policy.
