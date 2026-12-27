<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# BIRD R20 | ROOT BRIDGE, absolute twin height and paired namespace
RELEASE HOLD. Parent 40955ccf83ba70e76c5eadbbf60b1bb7abb86299, UTC 2026-12-27T00:21:03+00:00. Existing PR #458. User directs MAP index 0 and ROOT index 1 to refer to the same canonical root. R19 bytes unchanged. R20 retains two physical views, but one identity (source, canonical index 1). MAP alias is not a self-edge, separate node, person or authority. Full map: 64 slots, 63 structural identities, 62 parent-child edges. A pair of model twins must have exactly equal positive stored HEIGHT, distinct child IDs and same parent; no tolerance. Signed height coordinate remains a separate sampling variable, signed WEIGHT independent. Biological twin identity is not determined by equal stature: original counterexample https://pubmed.ncbi.nlm.nih.gov/11665320/. This is a model invariant, not a clinical or genetic claim.

## Network reference
IEEE 802.1Q bridges and VLANs https://1.ieee802.org/maintenance/p802-1q-rev/ ; Cisco MST https://www.cisco.com/c/en/us/support/docs/lan-switching/spanning-tree-protocol/24248-147.html ; Cisco MST region/instance mapping https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst2960l/software/15-2_7_e/layer2/b_1527e_layer2_2960l_cg/configuring_multiple_spanning_tree_protocol.html . STP/RSTP/MSTP operate at Layer 2; Rapid PVST+ is per VLAN, MST maps VLANs to instances, which can have distinct roots. The structural root alias is an analogy, not actual BPDU election, forwarding or a new layer-3 protocol. No operational integration with R10 ring.
RFC 5517 https://www.rfc-editor.org/rfc/rfc5517.html describes 4094 usable VLAN identifiers; RFC 7133 https://www.rfc-editor.org/rfc/rfc7133.html describes S/C tag fields. IEEE 802.1ad provider bridging incorporated into 802.1Q is the QinQ basis. Two independent usable tags give 4094^2=16,760,836 ordered tag combinations, not guaranteed simultaneously supported VLANs. Offline reversible address=(outer-1)*4094+(inner-1), range 0..16,760,835. 4094^4094 is abstract fixed-length sequence cardinality with 4094 symbols per position, not an Ethernet tag capacity. No allocation of full space.

## Selected uploaded mathematics (authoring derivations)
Problem 5.12: a_next=sqrt(4a-a^2), 0<c=a_1<2. From 4a-a^2=4-(2-a)^2, obtain 0<a<a_next<2 and e_next=e^2/(2+a_next), e=2-a. Thus e_next<((2-c)/2)*e and limit a_n=2. This illustrates recursive convergence, not genetic equality or a new BIRD curve.
Problem 138: integration by parts gives n I_n=(n-1) I_(n-2)-2^(-n/2), I_2=pi/8-1/4, I_4=3pi/32-1/4.
Problem 131: integral of sin x from 0 to pi is 2; exponential-sine integral J=(exp(2pi)+1)/5. Integral equation has f(x)=exp(2x)-J. Fixed point algebra, not blind iteration (iteration slope 2).
Problem 147: f(x)=atan x; normal at x=1 is y=pi/4-2(x-1), enclosed area pi/4-ln(2)/2+pi^2/64.
Handwritten two-body collision: conserve m*u+M*v, coefficient of restitution e imposes v'-u'=e*(u-v). Positive physical masses separate from signed BIRD weights. Chemistry image: C:H:O approximate atomic count ratio 9:8:3, nominal mass 164. Approximate percentages are not exact integer ratios without rounding evidence.
Selected derivations only, no comprehensive solution transcription or new native calculus kernel.

## Qualification
Executed separate authoring oracle: 20,470 tag-pair round trips (all outer IDs, five inner test values); all matched. Native fixtures authored for all 16,760,836 pairs, root alias, exact twin height, no self-edge, full MAP64 counts, invalid inputs. Native MSVC compile/link/CTest NOT_TESTED. Plaintext outputs, no color dependence; no new runtime network, libraries, workflows, original lot denominator or frozen source changes. PENCE, aggregate memory admission and broader mathematical integration outstanding. RELEASE HOLD.
