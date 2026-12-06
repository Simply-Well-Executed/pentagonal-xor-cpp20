<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS-027: DREAM BYLIGHT
Baseline 1a597fca5a83f1dca8ebe9a5ed84c8f0c11a08ed. RELEASE=HOLD.

HEAD -> CHROMATIX TORIX -> bounded BYLIGHT encoded prefix -> backpressure ->
RX at destination -> TAIL. Staging encodes once per segment; TRANSMIT offers
only the permitted prefix and retains the encoded suffix, epoch, mask and offset.
The destination adapter must decode before ordinary JSON publication.
The actual NETWORK_PRIME TX and inverse primitives are reused; no MPEG
conformance, compression, physical light, encryption or authentication claim.

Credit grants are single-use and monotonically ordered per session; unused grant
capacity is not automatically carried forward. Fresh grants require external
verification of actual available capacity. Monotonic resource and epoch IDs are
a local protocol assumption. Matching ACTIVE reservation is checked on stage
and every transmission; RELEASED completion evidence is required at TAIL.
Pool mutation, trusted source bytes, credit issuance, destination transaction,
aborting failed IO, and serialized ownership are external responsibilities.
No claim of crash recovery, persistent JSON cursor, or durable audit history.
Fixed staging array reserves its full template capacity; pool demand accounts
for logical payload only. Bus width is metadata, not physical transfer execution.

Nine TORIX families: six pure fixtures plus dynamic stability, all-byte
neutrality and feedback in the integrated transport fixture. Runtime probe
enumerates 65536 source/mask combinations and tests stale epoch, changing
apertures, zero credit, replay, partial acceptance, exact 256-byte restoration,
count growth and release. Native MSVC NOT_TESTED; probe not registered in CTest.
Source include closure uses NETWORK_PRIME -> SEPTOGONAL_XOR -> SIGNAL.
Full MEDIA/PRIMAGON topology adapter remains separate and pending;
existing PENCE rights dispositions unchanged. No release or merge.
