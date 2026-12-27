<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
SPDX-License-Identifier: 0BSD

# IBOIOT-2100 slide custody and engineering dispositions
Erika Franco and Albert Mitchell, Cisco Live 2025, https://www.ciscolive.com/c/dam/r/ciscolive/emea/docs/2025/pdf/IBOIOT-2100.pdf. User PDF SHA-256 dd42c57c5491ae48d9adfe549f07e148c470ca079aecf382d7c71d483e06a3d4; 57 PDF pages, all extracted and visually reviewed (contact sheets plus selected larger diagrams). Use physical PDF page indices below: printed slide numbers skip one after p26. No speaker audio, animation or audience poll outcomes available; no participation inferred. All slide contents remain Cisco's material, not 0BSD source; this is original review, not reproduction.

| PDF page | Engineering disposition |
|---|---|
| 1 | Source title and authors; scope industrial LAN redundancy. |
| 2 | Session discussion logistics; no runtime requirement. |
| 3 | Audience polling setup; no runtime requirement. |
| 4 | Scope includes link and gateway boundary, not exclusively REP. |
| 5 | Interactive session constraints; no runtime requirement. |
| 6 | Compare alternatives; benchmark figures are vendor/context dependent. |
| 7 | Check features, interoperability and scale before selecting. |
| 8 | Audience familiarity question; no empirical result. |
| 9 | Poll placeholder; no result supplied. |
| 10 | STP section marker. |
| 11 | Select spanning-tree mode using topology and interoperability. |
| 12 | Consider reconvergence versus flooding in a nonredundant tree. |
| 13 | Question only; no observed poll result. |
| 14 | Case-specific preference for less disruptive flush, not universal STP rule. |
| 15 | REP section marker. |
| 16 | Distinguish edge, alternate, forwarding and notifications; R10 single-cut graph. |
| 17 | Compare mixed-domain topologies; future cross-domain validation. |
| 18 | Question only. |
| 19 | A loop-free segment need not protect an external domain. |
| 20 | Separate ownership of shared link by STP; reject mixed-domain shortcut. |
| 21 | Topic selection marker. |
| 22 | Neighbor beacons versus manager beacons; defer timers and beacon protocol. |
| 23 | Replication topology versus path recovery; separate contracts. |
| 24 | Audience choice placeholder. |
| 25 | Distinguish replication from beacon recovery. |
| 26 | Replication section marker; no unconditional loss-free promise. |
| 27 | PRP two independent LANs and duplicate elimination; future design, not R10. |
| 28 | HSR two directions and duplicate elimination; not token ownership. |
| 29 | Application requirements before redundancy choice. |
| 30 | Hardware and ownership cost; no platform implementation claim. |
| 31 | Header versus trailer metadata; no third-party wire format copied. |
| 32 | Layer boundary transition. |
| 33 | MRP/DLR section marker. |
| 34 | MRP recovery profiles depend on size and configuration. |
| 35 | Manager/client roles; different from peer adjacency. |
| 36 | Manager tests both directions; defer failure detection. |
| 37 | DLR supervisor role and loop prevention; separate alternative. |
| 38 | Device versus switch placements; separate capability constraints. |
| 39 | Gateway boundary marker. |
| 40 | Gateway election independent of link redundancy; RFC 9568 reference. |
| 41 | DLR active uplink vs backups; separate uplink and ring failure budgets. |
| 42 | Physical stack vs logical gateway; do not assume fault independence. |
| 43 | Incorrectly interconnected PRP without independent LANs can create loop. |
| 44 | Supplemental case-study section marker. |
| 45 | Shared VLANs, inter-ring delay and distribution availability are requirements. |
| 46 | Remote-ring detour affects route cost; future explicit paths. |
| 47 | Two open segments plus closed distribution segment; future multi-ring graph. |
| 48 | Closing section marker. |
| 49 | Vendor reference figures not measurements of BIOFIZZ. |
| 50 | Deadline, standards, cabling, aggregation, scale and topology drive admission. |
| 51 | REP convenient for Cisco-only deployment, replication or other standards for other needs. |
| 52 | Further education tracks; no engineering gate. |
| 53 | Discussion logistics; no runtime requirement. |
| 54 | Survey logistics; no runtime requirement. |
| 55 | Further education; no runtime requirement. |
| 56 | Closing slide. |
| 57 | Closing branding. |

R10 only implements an offline single-cycle graph and ordered token handoff; slide 16 informs alternate path, slides 19–20 and 43–47 remain future topology/partition fixtures. Slides 6–7 and 49–51 are selection evidence, not a timing acceptance oracle. Preserve requirements and counterexamples. No Cisco code or images in repository.
