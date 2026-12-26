# BIOFIZZ OSI R01 | SPERM60 / OVUM55 | TALON R10
SPDX-License-Identifier: 0BSD

EXPLORATORY architecture, RELEASE HOLD. User selects BIOFIZZ designations SPERM = CROWN60 / Layer 2 framing model; OVUM = CROWN55 / Layer 3 network-protocol model. Layer 4 transport is the preceding research stage in the user's design chronology, not a claim that the OSI standard was developed in that order. Actual sending encapsulates higher-layer data in lower-layer PDUs; receiving reverses this. Preserve CROWN R02/R03 source and prior test protocols. Starting HEAD 24279023f8cc33e4db70df407c74aa55cc2835c1. No R08/R09 native receipts supplied for this turn.

## Layer distinction
- L1: signaling, physical media; optical SONET/SDH timing and framing are useful lower-layer research, not OSI L4.
- L2: SPERM60 is our fixed-size link-record model; IEEE 802.3 Ethernet, local delivery, framing and link integrity are reference topics. CROWN60 is not an Ethernet MAC frame.
- L3: OVUM55 is our compact route-independent record model; IPX, IPv4, IPv6, AppleTalk DDP are reference network protocols. No real address, routing, TTL/hop-limit, fragmentation or next-header implementation yet. CROWN55 is not a valid IP packet by itself; 55 bytes is the custom codec floor, not a universal packet size or MTU. IPv6 has a 40-byte base header and 128-bit addresses; IPv4 has a minimum 20-byte header and 32-bit addresses; IPX uses distinct network/node/socket addressing. Keep actual protocol metadata separate from the canonical 32-byte TALON state and count it in later on-wire budgets.
- L4: TCP/UDP, IPX suite SPX, AppleTalk ATP/ADSP provide transport research references. Sequence, duplicate handling, flow control, endpoint multiplexing, bounded reassembly and retry policy require their own contract. No L4 implementation in R10.
- Application/OT: Modbus application service and BACnet objects/services. BACnet is a multi-layer suite including network and data-link mechanisms; Modbus serial and TCP mappings differ. Neither is simply an L4 protocol. ARPANET is a historic network architecture, with 1822 host access, NCP and later TCP/IP, not one L4 protocol.
- Management plane: NetBrain dynamic maps/path intents and control/data/management plane observations inspire offline evidence and route inventories. NetBrain is a product, not an OSI protocol. No product SDK, REST, live discovery or imported code.
- User explicitly distinguishes "Ethernet" from "ETHERNET". Preserve literal contrast as unresolved project terminology. IEEE 802.3 is the external standard reference; no new meaning or invented second standard assigned to uppercase label pending definition.

## References reviewed
Wikipedia orientation:
- https://en.wikipedia.org/wiki/OSI_model and https://en.wikipedia.org/wiki/Network_layer
- https://en.wikipedia.org/wiki/Internetwork_Packet_Exchange
- https://en.wikipedia.org/wiki/Ethernet
- https://en.wikipedia.org/wiki/AppleTalk (DDP network layer; ATP/ADSP transport; EtherTalk/LocalTalk link)
- https://en.wikipedia.org/wiki/ARPANET
- https://en.wikipedia.org/wiki/Synchronous_optical_networking (125 microsecond frame cadence; not a TALON timing requirement)
- https://en.wikipedia.org/wiki/BACnet and https://en.wikipedia.org/wiki/Modbus
Primary/reference authorities:
- RFC 791 IPv4 https://www.rfc-editor.org/info/rfc791 ; RFC 8200 IPv6 https://www.rfc-editor.org/info/rfc8200
- RFC 9293 TCP https://www.rfc-editor.org/info/rfc9293 ; RFC 768 UDP https://www.rfc-editor.org/info/rfc768
- RFC 1553 IPX header compression https://www.rfc-editor.org/info/rfc1553 (specific compression method, not the entire IPX specification)
- RFC 1742 historic AppleTalk MIB II https://www.rfc-editor.org/info/rfc1742 (management, not a complete wire spec)
- RFC 851 ARPANET 1822L host access https://www.rfc-editor.org/info/rfc851
- RFC 2615 PPP over SONET/SDH https://www.rfc-editor.org/info/rfc2615
- https://www.modbus.org/modbus-specifications Modbus application and serial/TCP guide; https://bacnet.org/ ASHRAE SSPC 135 authority
- https://www.netbrain.com/features/live-network-context/ vendor documentation for dynamic topology, path and intent observations.
No conformance inferred from research; no external source code copied.

## R10 implemented boundary
SPERM and OVUM are project-local profile aliases, not biological entities or new biological claims. Existing repo docs/ACCESSIBLE_PUNNET.md blob 67d0fa0ccb547303ac18e6cbfff4a58ed3963a32 and shared/GLONASS_JEWELAJEWLA.hpp blob ff0130680e048ea1c63e4e5293438f6a0dc76fa4 preserve distinct gamete-model provenance and metaphor boundary; neither changed or merged. No biological inference from bytes or erasures.

New include/NUTMEG_BIOFIZZ_OSI.hpp uses both unchanged CROWN codecs. Route 0 L2_TO_L3: recover canonical 32 bytes from a 60-byte SPERM frame given known availability, check against external ALPINE expected gate, re-encode as 55-byte OVUM. Route 1 L3_TO_L2: reverse. Exact lengths and five-bit mask required; any three valid survivors suffice; fewer than three -> HOLD; contradictions -> REJECTED. The input must provide readable present spans; missing slots ignored. Output staged and checked against scalar GF256 oracle and required padding before any publication. No tick advance, no address mutation, no application witness. This is reversible representation conversion, NOT actual OSI encapsulation or an IP-to-Ethernet gateway. New wire bytes and previous received encoded bytes are distinct provenance; regeneration is not original custody. Callers retain route/availability, gate authority, external profile and frame identity. Real encapsulation will require separately specified headers, addressing, lengths, checksum and MTU policy. All existing five-gate tick paths remain unchanged; conversion is not a tick or alternate admission permit.

64 authored boundary mask cases (32 each direction), plus poisoned missing slots, unchanged output on HOLD/REJECTED, malformed route/mask/length, stale state, wrong candidate with exactly three survivors, in-place roundtrip. Both underlying codecs retain prior fixtures, including R03 2560 basis cases. New native AMD64 MSVC R10 adapter exposes nutmeg_biofizz_osi_convert only. Qualification collector pins 24 selected inputs, generates independent modular and preprocessed monolith objects using pinned MSVC/dumpbin, /GS /WX /X, finite constexpr budget. Selected sources include continuity inputs that are not necessarily transitive dependencies. No native compile, link, execution, timing, aggregate admission, durable recovery, actual routing, protocol conformance or physical safety certification established. No network calls, no changes to historical R08/R09 collectors. RELEASE HOLD.

## Next lots
1. Offline bounded protocol header parsers and address families: IPv4/IPv6 first, IPX/DDP research separately; no implicit cross-family identity conversion.
2. Real L2 encapsulation and MTU budgeting; keep CROWN erasure code distinct from link CRC and authentication.
3. L4 end-to-end transport state, explicit sequence/duplicate and timeout policy; separate qualification.
4. Modbus/BACnet offline object/register mappings and read-only management plane route witnesses. No live device I/O.
5. Same-host OCTANE measurement for CROWN55/CROWN60 and boundary overhead, under separately approved native execution protocol.
