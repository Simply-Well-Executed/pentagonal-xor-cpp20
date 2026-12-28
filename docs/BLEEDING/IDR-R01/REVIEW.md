<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# IDR R01 approval preparation and independent review

Status: DRAFT / REVIEW REQUIRED / EXECUTION BLOCKED. Entry HEAD 4e3bb3557505ce41702654b5c4deec2b34833b4a, tree ecab3e29eee0b6328ce5792e35cbd48b00319f34, collector c9df9f64c973fa0ae1b9279644935929c530bca5, execution contract 30e172848e4abcaac8281c8e9a69936305b86107. The collector deliberately pins qualification source_revision d36b1ccbb35234cb0f4e5362d32ab02ffd749c98, not the current template commit. Preserve that exact distinction. No existing source or packet changed.

## Files and scope

- [Approval wire schema](approval.schema.json) and [corpus wire schema](corpus.schema.json) use JSON Schema draft-07 syntax with local constraints only; no new package, runtime validator or remote schema retrieval is introduced. They are stricter proposed preflight shapes, not changes to R01 collector enforcement.
- [Build template](approval-build.template.json), [Run template](approval-run.template.json), [inventory worksheet](tool-inventory.template.json), [post-build corpus template](post-build-corpus.template.json) are intentionally non-admissible. Blank host paths, pins, reviewer, lease, budget and independent vectors are null, not invented values. _template is an intentionally forbidden extra field in final wire records and carries exact root grant; retain original templates and derive new records, never edit them into receipts. No authentication assertion.
- Templates are data only. No invocation, manifest enrollment, digital signature, validator installation or approval is performed. Independent review is a real separate authorized reviewer action; no reviewer identity or vote inferred.

## Five preparation stations

1. SOURCE: verify byte-exact source and collector using the actual immutable blobs (header ff008736551a7cfd9d987667c8b5017909bda391; original test 772595601fcc6d019f76fc1fe0859cd5b696f596; runtime test 7c8aca7cd70cab7e357bb78f9d8f5acfe46fe7f0). Independent SHA256 for source/collector must be supplied out of band. Git SHA1 identity is not approval. No CRLF normalization.
2. INVENTORY: independently resolve each actual local file and version/rights provenance. Expand every worksheet role to one row per file, include actual loaded dependencies, not just names. Pin exact tools and closure; inventory projection only {path,sha256} for approved participating files, with worksheet retained separately. Oracle scope is separate from candidate execution and may use independently authorized tools without linking or adding repo dependencies. No role listing proves completeness. Verify no reparse points, mapped network storage, alternate streams or unexpected resolution; compare resolved path identities case-insensitively on Windows, detect duplicates/conflicting pins, check pinned tools and host are represented in closure. Independently establish isolated environment and reject overrides per collector.
3. ALONZ: fill seven disjoint budget categories as canonical decimal strings. For every value reject >U64_MAX; timeout 1..86400; each charged page ceil(bytes/4096), subtract from 1048576 before addition; grounding charge positive. Explicitly document all process/stack/cache/IO charges, native address space, original/replacement overlap and protected grounding reserve. Budget math is not reservation. A qualified outer supervisor must admit collector and broker before launch; neither broker nor live admission established. STOP if absent. Do not hash enroll unknown executables.
4. BUILD/RUN: separate approvals for x86/O2, AMD64/O2, x86/Od, AMD64/Od and each phase (eight approvals). Build approval excludes binaries/corpus. Review actual build receipts, image Machine/Magic and artifacts before deriving Run approval with exact original/runtime executable hashes. Same independently frozen cohort across architectures, diagnostic vs release evidence separate. Supply approved SHA256 of the final manifest through a separately trusted channel, never inside manifest as self-approval. Do not remove _template or fill reviewer with a placeholder and call approved.
5. REVIEW: retain original template, inventory and approval/corpus exact bytes, evidence refs, author and independent reviewer identities, UTC ZULU review times, findings/dissent, source/collector and binary binding, independent authority decision. Explicit approval only after verification, not a populated field, checkbox, schema match or hash. No automated signature or acceptance.

## Post-build corpus

The committed template carries 42 complete author-side example cases (33 expected successful comparisons including final recovery; 9 expected rejections), plus two deliberately incomplete POSTBUILD cases. The 23 pattern digests and five tree/deep rows are transcribed mechanically from native qualification contract 7c32bde3dd226de327868514fceecaf0cbc766ed; raw empty, abc, 56-byte multiblock; 4097 raw bytes use (29*j+7) mod256 with 8194 lowercase hex characters, SHA256 equal to the existing length4097 seed7 value. Fresh separate analysis hash check of raw56 and raw4097 matched (not native or independent human review). Wrong first digest byte ba->bb expects64; malformed hex, uppercase digest, missing/extra hex, empty arg, seed256, length4098, extra argv and nonhex expect2 according to authored CLI contract. These expectations have not been tested on MSVC. No original case altered.

After exact build, independent reviewer freezes at least two distinct previously unseen messages of same supported positive length and expected digests using separate approved oracle. Fill POSTBUILD-A/B, retain independent oracle provenance, add further required cases within 512 count and 1 MiB. Final case must be valid recovery; test the actual empty-string argument and 8194-character raw argument transport without cmd.exe. Author baseline may be reused only as labelled regression; post-build independence cannot be achieved merely by copying baseline. Full original fixture runs separately. No actual observations regenerated. SHA-256 and Merkle consistency are not source authentication.

## Schema versus semantic enforcement

Reject duplicate JSON keys (including case-fold collisions where consumer lookup is insensitive) before deserialization, UTF8 malformed bytes, unexpected members, >1MiB, depth>9, invalid exact decimal strings including signed/fractional/exponent, U64 overflow, timeout>86400, out-of-scope paths or noncanonical spelling. Schema validates shape only, not numeric cross-field sums, unique case IDs by case-fold, exact file identity or authorization. Check cross-file cohort, build receipt identity, actual argv grammar/exit contract, every required boundary, four positive modes, at least two negatives and final valid recovery. Negative cases may deliberately violate the candidate CLI grammar but not collector wire grammar. Schema does not establish those cross-field obligations. Final approvals must be checked against actual collector contract and separately approved supervisor; schemas are not called by existing collector. No actual schema engine run: author-side JS structural keyword model executed 17 controls including intentional template rejection, baseline corpus shape, invalid wire cases and duplicate-ID/final-negative semantic failures. 1000 exact page-admission comparisons against independent BigInt sum (152 admitted, 848 denied) were arithmetic model only, no OS allocations or leases. No valid host approval was created or tested. A schema-valid unauthorized manifest remains unauthorized.

## Independent review record (fill separately; not a receipt)

| Field | Required independent evidence | Present status |
|---|---|---|
| Reviewer identity and authority | separate accountable reviewer, conflict check | PENDING |
| Source + collector | actual immutable bytes and approved SHA256 | PENDING |
| Native inventory and rights | complete actual closure, POSH/PENCE | PENDING |
| Build / runtime cohort | binary hashes and independently frozen vectors | PENDING |
| ALONZ | live reservation, measured aggregate and containment | PENDING |
| Authentication | independently authorized channel, evidence provenance | PENDING |
| Native acceptance | real MSVC/DUMPBIN/runtime/stack receipts | NOT_TESTED |
| Disposition | explicit scope decision, dissent, UTC ZULU | HOLD |

No independent reviewer approval was available (entry reviews, threads and comments empty). Entry workflow snapshot five successes, three failures EXCITE 52236224075, HEXADI 52236218638, LADDERDI 52236218660, three unfinished. Native collector parser and runtime, actual schema validator, actual broker/supervisor and stack/ISA remain NOT_TESTED. This is documentation and data preparation only. No merge, no weakening or new CI registration, no release, no change to existing 36 lots or frozen protocols. SILVERTHREAD remains serial ROTAM BUS, UNBLOCKEDNCHANGE JOURNAL. Independent PENCE pending; full first-party root grant on these files. Text IDs/statuses permit copy and review without color; assistive testing pending. Failure never becomes policy. Chosen, never assumed.
