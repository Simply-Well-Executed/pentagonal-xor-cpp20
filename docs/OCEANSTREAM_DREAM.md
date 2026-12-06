<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS-022 DREAM streaming integration

STREAM + STREAM = DREAM. Individual transport primitives retain STREAM names.
The paired measurement and emission coordinator is OCEANSTREAM_DREAM.hpp;
its acceptance root is OCEANSTREAM_DREAM_VALIDATION.hpp. No legacy
OCEANSTREAM_STREAM_VALIDATION header was committed or deleted.

The COUNT pass uses a 128-bit bounded CHIPS counter, with lossless JEWEL
projection. The same deterministic emitter is replayed into a caller-owned
bounded staging buffer. PHOTON proposes payload capacity and one abstract
bus token through GOLGEYE. WRITE checks the matching ACTIVE reservation and
counted source identity before emitting. No network or hardware IO is added.
UTF-8 spans are validated before encoding; embedded NUL is escaped.
Destination writes must be provisional and all-or-failure. On failure the
external owner must abort, not retry blindly. PROVISIONAL means count agreement
only; it does not mean matching digest, valid schema, or publication.

The fixtures cover five segment capacities, failure, invalid UTF-8, missing
admission and source mismatch. No native MSVC compilation or CTest registration
has occurred. The source and destination must remain externally frozen and
serialized; the value handles are not authentication. Full workspace accounting,
actual backpressure, transaction release/abort, source hashing, independent
schema validation and the two production SBOM emitter adapters remain pending.
SPDX CC0-1.0 dataLicense policy remains HOLD. RELEASE=HOLD.
