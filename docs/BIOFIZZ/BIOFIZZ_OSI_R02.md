# BIOFIZZ OSI R02 | CHROMATIDS / CHROMOSOMES | TALON R11
SPDX-License-Identifier: 0BSD

EXPLORATORY computational analogy; RELEASE HOLD. User-selected layer assignments supersede only the open L4-L7 research designations of BIOFIZZ OSI R01, not prior source formats, test results or standards. Starting PR #458 HEAD 769af2086b1866b64a813cd83cf235996a7b1ed0.

| OSI layer | BIOFIZZ designation | Computational scope |
|---|---|---|
| 7 Application | US / entire organism | Proposed application services; person is not an application or owned resource |
| 6 Presentation | DNA / proteins | Proposed information representation and translation; not molecular simulation |
| 5 Session | CHROMOSOMES / TALON32 | Existing 32-byte canonical state; proposed session continuity, not complete session protocol |
| 4 Transport | CHROMATIDS / SAPPHIRE162 | Existing five 32-byte lanes + 2 framing octets; new single-limb serialized grant model |
| 3 Network | OVUM / CROWN55 | Existing exact known-erasure codec; not a network packet |
| 2 Data link | SPERM / CROWN60 | Existing exact known-erasure codec; not an Ethernet frame |
| 1 Physical | Not yet selected | Signaling and medium research only |

## Scientific distinction
NHGRI Chromatid https://www.genome.gov/genetics-glossary/Chromatid and Centromere https://www.genome.gov/genetics-glossary/Centromere: replicated chromosomes contain sister chromatids associated at a centromere; spindle machinery mediates separation. Chromosomes https://www.genome.gov/genetics-glossary/Chromosome contain DNA and associated proteins. DNA and proteins are distinct molecular classes; transcription and translation connect genetic information with protein synthesis via RNA, not a general reversible identity (https://www.genome.gov/about-genomics/teaching-tools/Transcription-Translation). No biological assertion that chromatids arbitrate a digital bus or control one human limb at a time; human motor control can be simultaneous. The single-active-limb rule is a user-defined computing constraint. OSI reference https://en.wikipedia.org/wiki/OSI_model and https://www.ibm.com/think/topics/osi-model distinguish transport, session, presentation and application services. No biological hierarchy is claimed to be the OSI standard.

## Implemented computational rule
New include/NUTMEG_BIOFIZZ_CHROMATIDS.hpp aliases preserved layer sizes and defines CENTROMERE, an offline serialized single-active-limb grant model. Name CENTROMERE is author-selected analogy, not an existing biological mechanism or a new wire protocol. Bind once to externally supplied nonzero authority and trusted ALPINE gate; acquire a grant for one lane 0..4; competing acquire returns HOLD without changing output; grant contains authority, monotonically increasing serial and lane index. Stale/foreign/wrong lane grant rejected. Check exactly 32 bytes of granted lane using existing SAPPHIRE162 scalar expected-byte oracle. Release matching grant; no automatic handover. Full 162-byte witness including two framing octets remains independently required at quiescence; partial lane match does not admit a frame. No TALON tick advance, writes to lane bytes, actual transport scheduling, shared-memory arbitration, real lock or cross-thread safety. Caller supplies serialized access, stable readable frame and authority unique for the object lifetime. Tokens are model capabilities only, not authentication or replay protection across restart. Authority/serial/gate metadata outside canonical 32-byte state. No new persisted bytes mandated.

SAPPHIRE162 retains the R07 stencil, L0 canonical producer dependency and full comparison semantics. Does not inherit CROWN55/60 known-erasure recovery merely by mapping to a different OSI layer. No size summation or literal nested encapsulation assumed. R10 L2/L3 boundary remains unchanged. L6/L7 are design assignments only; exact codec/session lifecycle/application behavior remains outstanding. L1 and Ethernet versus ETHERNET contrast unresolved.

R11 native MSVC AMD64 adapter nutmeg_chromatids_scan executes a local sequential scan of all five lanes, releases each grant, then performs full frame proof; no real transport I/O. Compile-time fixture authors busy, stale, malformed, poisoned lane, invalid frame metadata and quiescent complete cases. Pinned R11 modular/monolith collector has 27 selected inputs and 1 expected export; historical collectors unchanged. No native compilation, runtime, latency, atomic enforcement, aggregate 4 GiB admission, actual networking or durable recovery established. RELEASE HOLD.
