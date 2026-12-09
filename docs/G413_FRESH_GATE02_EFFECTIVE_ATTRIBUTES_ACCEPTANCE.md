# G413 FRESH GATE 02 — effective attributes and raw checkout acceptance

SPDX-License-Identifier: 0BSD

Status: TRACKED_POLICY_PASS; LOCAL_EFFECTIVE_ATTRIBUTES_UNOBSERVED; NATIVE_EXECUTION_PENDING; RELEASE=HOLD.

## Pinned evidence

Audited head e91056e76bc62c1ae5c1598177caf3f27c965522.
Root .gitattributes blob 7965ef3d45083fc5fe04c2f6cdf49b4fd8c592f6.
Manifest include/FRESH_GitBlob_Historical.hpp blob d84dc721ca7d2f9f79c3ebd3bd9c90a12f794d0d.
Exact reconciliation: 24 unique manifest paths, 24 matching preservation rules, 219969 bytes, 3677 LF. Existing license rules preserved.
At pinned ref, Archive/.gitattributes, Archive/Retired/.gitattributes, Archive/Retired/ci/.gitattributes, Archive/Retired/ci/docker/.gitattributes returned 404. These observations concern tracked files only.

## Precedence and acceptance contract

From highest to lowest: repository-local info/attributes; nearest directory attributes and then each parent up to root; user attributes (core.attributesFile or default); system attributes. Later matching rules within a file win independently per attribute. During checkout the index attributes are consulted first with working-tree fallback; ordinary attribute lookup uses working tree with index fallback. Local configuration, linked-worktree Git directory resolution, environment and installed Git version must be captured from the actual approved workstation, not inferred from GitHub.

For every manifest path, effective text, filter and ident must be unset; working-tree-encoding and eol must be unspecified (or a separately reviewed equivalent disabling state). The explicit tracked ! attributes reset lower-precedence values; they do not defeat higher-precedence rules. Record core.autocrlf, core.eol, core.attributesFile and origins, applicable filter settings and environment, without invoking filters or disclosing unrelated secrets. Check both working-tree and cached attribute views; check pinned tree view where supported, noting local/global layers may still apply. An approved local Git client may provide read-only check-attr receipts; no Git subprocess is required in the native verifier, and no Git execution is authorized by this design. Record actual client version and query mode. Missing, duplicate, malformed or unexpected attribute rows HOLD; require 120 unique path/attribute pairs per view (24 x 5). Do not treat a repository-only view as effective local state.

References: https://git-scm.com/docs/gitattributes ; https://git-scm.com/docs/git-check-attr ; https://git-scm.com/docs/git-config.

## Native acceptance test design

Existing fresh_gitblob_historical_test and FRESH_QUALIFICATION are the positive raw-byte execution path. Native MSVC C++20, CMake exactly 3.30.0, offline trusted local NTFS; no shell or Git dependency in the verifier. Freeze source commit, manifest identity, attributes identity, executable identity, Windows/SDK/compiler versions, checkout root, configuration and protocol before execution. Keep evidence paths read-only, retain custody handles and use both complete raw hash passes. A per-entry PASS requires stable observation, verified expected Git SHA-1, exact expected size, expected LF count, zero CR/CRLF/NUL and terminal LF. Require 24 distinct IDs, 24 corresponding complete newline receipts, 219969 accepted bytes, 3677 accepted LF, zero duplicate/missing/unexpected rows, exit 0 and successful CTest. Store raw stdout/stderr and exit status with run provenance. Exit 42 or other nonzero, missing receipts or uncertain effective attributes HOLD. Separate attribute-policy and raw-content outcomes; identical bytes do not prove effective policy.

Negative fixtures must use isolated disposable copies, never the archived originals. For each of 24 manifest entries, design the following cases (fixtures not yet generated or executed):

| ID | Fixture | Expected |
|---|---|---|
| N01 | Exact copied payload | verified, LF_SHAPE, PASS |
| N02 | All LF replaced by CRLF in fixture | HOLD, CRLF_FULL_SHAPE, size + expected LF |
| N03 | One LF replaced by CRLF in fixture | HOLD, CRLF_PARTIAL_SHAPE, size + 1 |
| N04 | Same-size non-newline payload byte change | HOLD even if LF_SHAPE |
| N05 | Removed final LF | HOLD, OTHER_DISCREPANCY |
| N06 | Added isolated CR | HOLD, OTHER_DISCREPANCY |
| N07 | Embedded NUL replacing ordinary byte | HOLD, OTHER_DISCREPANCY |
| N08 | Missing fixture | HOLD, UNAVAILABLE |
| N09 | Inconsistent or failed second pass | HOLD, UNAVAILABLE |

216 designed per-entry cases (24 x 9), of which 24 positive archive checks are already registered in one historical CTest executable; negative fixture harness remains unimplemented. For deterministic repeat-pass tests use an injected test-only reader, not uncontrolled races. Add independent CRLF split-at-buffer-boundary fixture; test attribute receipt parser with missing/duplicate/path mismatch and overriding text/eol/filter/encoding/ident values. Attribute precedence experiments belong to disposable synthetic repositories, with no actual external filter execution. No automatic repairs, checkout, reset, add --renormalize, or changes to historical sources in this audit.

## Qualification boundary

No local Git configuration, local effective attributes, working-tree bytes, MSVC build or CTest run observed. No new runtime claims. Main and frozen PR #410 must remain unchanged. The preceding 24/24 connector-reported blob matches and byte-equivalence receipts are retained, not promoted to native verification.
