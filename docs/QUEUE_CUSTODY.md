<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# Queue admission custody

EXPLORATORY | RELEASE=HOLD

[Queue custody](../shared/queue_custody.hpp) reuses the existing CORNERSTONE FIFO. Each event binds the 100-byte ATOMIC BOND fingerprint, ticket, logical tick, workload, phase and explicit observation into a versioned 127-byte envelope. Each event requires separate ALONZ Jig/protocol evidence. WAITING precedes ADMITTED or WITHDRAWN; COMPLETED follows ADMITTED. FIFO admission is distinct from completion order. Replays do not append; conflicting ID reuse is rejected. Full history refuses further events without mutation. Ticket IDs are not reused within the bounded history. No automatic erasure or eviction.

[Queue BOND observer](../shared/queue_bond_observer.hpp) checks admission before positive LOIAG classification and requires the exact admitted fingerprint. For this adapter only, the workload handle equals the candidate handle; the external registry must bind it to the actual source/workload. Generic admission inspection is available for other callers. This is an opt-in logical boundary, not a replacement for BOND equality or ATOMICTOOLONG, not a global mandatory queue, and not a scheduler invocation. Parallel workers may complete in any order. Hardware and distributed schedulers need not have one global serial queue. External synchronization, durable publication, registered identities, actual workload dispatch, cancellation/fault handling, crash recovery, and native MSVC tests remain HOLD. No workflow or original scheduler modified. All fixtures synthetic.
