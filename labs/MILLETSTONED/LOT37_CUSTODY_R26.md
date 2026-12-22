# LOT 37.12 SLEIGH and ANTLION protection custody
SPDX-License-Identifier: 0BSD
Readback baseline 912caa5243f8c4cf161686394f7cc787eb962649; R26 CTest registration and both custody headers confirmed.
SLEIGH record: 80 header, 296 before, 944 request, 1144 result, 32 seal = 2496 bytes. Canonical rational fields include all nine before/after queues, eight transfer efficiencies and loss witnesses, classification and FF BIPS. Result rederived through GRUVERNOR. Predecessor seal externally trusted; successor generation and complete queue continuity required.
ANTLION protection sidecar: 120 header, two 288-byte states, 32 seal = 728 bytes. Anchored to accepted-transfer receipt and exact resulting state. Latched protection only; no reset, no global fork prevention or enforcement against later accepted-transfer writes. External short assertion not hardware detection.
Both use dual SHA256 implementations, CREATE_NEW publication, flush/readback and prefix classification without modifying existing bytes. Trusted private directory and single writer assumptions. Digests are not signatures. Test digest is externally supplied; authenticity of qualification not proven.
Fixtures authored, native filesystem tests and power-loss fault injection remain OPEN. R15 historical optimizer fixture defect, commercial provenance, physical qualification and native MSVC/CTest remain OPEN. RELEASE HOLD.
