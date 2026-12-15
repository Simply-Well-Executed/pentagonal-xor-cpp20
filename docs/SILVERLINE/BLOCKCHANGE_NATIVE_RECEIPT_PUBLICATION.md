# THAIZARKEEPERS immutable receipt publication
SPDX-License-Identifier: 0BSD

Baseline PR #451 7b6831388f36a2eadb250f8374c609773eef7fce.
Fixed 4 GiB / 4096-byte page design unchanged. Receipt directory must be
separate from the pagefile directory to preserve exact inventory rules.
One 176-byte diagnostic receipt per source/revision. CREATE_NEW, exact
write, flush, extent check, byte-for-byte readback, decode, close.
Existing files are never overwritten; ambiguous partial files are
retained. Read-only retrieval checks the full expected request and
publishes output only on successful validation.
Caller provides trusted private stable directory and namespace custody.
Checksums and readback are not authentication or power-loss evidence.
No automatic retry, eviction, GAME acknowledgement or release admission.
Native MSVC/CTest execution and actual disk roundtrip remain unverified.
RELEASE HOLD.
