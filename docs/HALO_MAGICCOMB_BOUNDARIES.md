<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->
# HALO / MAGICCOMB boundary reconciliation

Status: EXPLORATORY synthetic local inspection; native execution NOT_TESTED; RELEASE HOLD.

Source baseline: 07d824db51da17bfa39ae7d0cf4cdc2da46335c1.

## Existing implementations (unchanged)

| Source | Blob at baseline | Responsibility |
|---|---|---|
| ci/Invoke-MagicComb.ps1 | d9e613fa34b6c81251c180906a297c4145962317 | Repository text at rest; NFKC and zero-width removal; Apply mutates eligible files. Verify writes an audit report. Neither is an immutable evidence ingestion API. |
| ci/Invoke-GammaMagicComb24.ps1 | cf5b50d141cf0a9c099d9163e9f2ded33aac74cc | Read-only forward/reverse inspection of 24 explicit source files; separate output receipts; excludes Archive paths. |
| ci/Invoke-CoreaoAirgapMagicCombV1.ps1 | 44eee1136dbaf48de1eefb90f3c2233fa695787f | Historical build/custody experiment with clang and Docker; not invoked or approved by this integration. |
| docs/MAGICCOMB_FILTERPASS_CURRENT.md | 85a2ba55388ac312d5f46de73a69219a0ccb0a4c | Exploratory independent telemetry trust-boundary contract; not a deployed collector. |

No existing source, receipt, archived model or legal reference is changed by HALO. In particular the older Apply mode must not be used on evidence, signed bytes, private inputs, or historical records. A derived normalization view is not canonical source.

## HALO contract

- shared/HALO.hpp implements a bounded 4096-byte synthetic-only inspection model with const input, strict UTF-8 decoding, isolate nesting checks, explicit newline/paragraph boundary rejection, joiner counting and control rejection.
- HEAD is a borrowed pointer and length, not a cryptographic custody receipt. The caller must supply an actual readable immutable buffer of that length. Binary input is held rather than interpreted as text.
- REVIEW flags are caller assertions, not authentication or proof of consent. They must never be manufactured for actual private data. HALO is not a production redaction engine or proof that arbitrary text is anonymous.
- TAIL is local derived metadata, not source identity, a signature, or a finding of human misconduct. PUBLIC_DECISION returns a coarse state only; the state is not permission to publish, and a caller-created TAIL is not a trusted receipt.
- Literal markup remains inert; no normalization, entity expansion, rendering, network, file I/O, logging, dynamic allocation, identification or attribution is performed.
- All fixtures are invented bytes. No original private artifact is embedded, transmitted or copied into this repository.

## Acceptance and integration

tests/halo_synthetic_test.cpp checks all 32 review-flag combinations, malformed and valid UTF-8, nested isolates, joiners, paragraph boundaries, control characters, original byte preservation, length limits and coarse decision rejection. CTest name: halo_synthetic_integrity. PRECISION includes the ordinary executable through existing aggregate discovery. The existing component admission gate remains independent and may hold the aggregate before CTest runs. Tests can be run independently in an approved native build.

This does not implement FILTERPASS's collector authentication, replay defense, signature verification, spool, access controls, retention, remote forwarding, independent monitoring, or containment rollback. Those are separate requirements and remain HOLD. No live telemetry, private data, automatic disclosure or native execution is claimed.

Chosen, never assumed.
