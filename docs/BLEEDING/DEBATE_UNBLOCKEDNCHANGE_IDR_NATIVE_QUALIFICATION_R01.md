<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# UNBLOCKEDNCHANGE IDR NATIVE QUALIFICATION R01

Separate prospective native qualification packet on PR703, entry HEAD b3aa12b8feaf86be8d6e0c1587a8618a577177a5, tree bea0df527a42d0398a9049f546f41c6473395b4a; immutable candidate header ff008736551a7cfd9d987667c8b5017909bda391, original test 772595601fcc6d019f76fc1fe0859cd5b696f596, contract 838df1123e89fddbfeaab5ba840f256090fef014. New [runtime CLI fixture](../../tests/BIOFIZZ_UNBLOCKEDNCHANGE_IDR_NATIVE_QUALIFICATION_R01_test.cpp). All original packets unchanged. No merge, release, native execution, authentication, transport or durable storage claims. SILVERTHREAD serial ROTAM BUS; UNBLOCKEDNCHANGE JOURNAL. This fixture handles synthetic inputs only. No new dependency, workflow, build registration or platform API imported. Existing [AGENTS](../../AGENTS.md), [STANDARD](../STANDARD.md), [BLEEDING qualification](QUALIFICATION.md) apply.

## NQ01 / Oracle separation and runtime custody

Freeze source tree, compiler and tool inventory, native target, optimization, corpus, expected exit codes and independent reviewer before execution. Reference answers below were freshly computed using separate standard hashlib SHA256 in the analysis environment, not native code and not independent human review. Recomputed prior deterministic page0 leaf and roots13/130 match original literals; separately counted proof lengths and original negative populations 81101/88312 (counting only, not re-running their classifiers). No revision to earlier evidence. Published mathematical references: https://csrc.nist.gov/pubs/fips/180-4/upd1/final and https://www.rfc-editor.org/rfc/rfc9162.html . No CAVP certification claim. Independent reviewer generates further raw bytes/expected digests AFTER build using separately approved offline oracle and freezes manifest before native run. No oracle linked to candidate. Supply same frozen argv corpus to both ABIs; compare each to expectation before cross-ABI comparison. Literal samples below are author-side, not independent acceptance. Reject a corpus containing unspecified lengths, missing arguments, malformed hex or unfrozen result expectations. CLI consumes actual runtime input; inspect optimized disassembly and execute multiple different messages of same length, including unexpected post-build corpus, rather than infer runtime work from exit code alone.

CLI: raw LENGTH HEX EXPECTED (empty uses hyphen instead of hex); pattern LENGTH SEED EXPECTED (byte j=(29*j+seed)%256); tree SEED ROOT5 ROOT8 ROOT13 (13 pages, first8 bytes LE ordinal i, remaining byte j=(31*i+17*j+seed)%256); deep SEED LEAF ROOT(2^50-1) ROOT(2^51-1) (every abstract page is 4096 copies of seed; index computes only complete-subtree digests). Length decimal 0,1,3,55,56,57,63,64,65,119,120,127,128,129,4095,4096,4097; seed 0..255; lowercase hex exact length; max four decimal digits. No actual huge file or generated observation. Deep inverse locator uses record-count binary search; all values within original MAX_PAGES; depth stress reaches 51-level frontier and near-max recursion, not actual storage. Independent root expectations from separate hash implementation; candidate internal deep digest hierarchy uses candidate hash, so not an independent full oracle. Verify actual stack at worst declared depth, not just short tree. Distinguish identical synthetic leaves from actual signed page identity.

Exit0 = scoped match, never release. Exit2 = malformed/unsupported. Raw/pattern mismatch returns 64+first differing digest byte (0..31). Tree stage failures20..27, deep30..35. Retain argv, exit, stdout/stderr even empty, exact binary hash and run ID; stage-level tree/deep failure needs further first-difference instrumentation (HOLD, not silent PASS). KAT wrong digest flip first hex byte -> exit64; malformed, truncated/extra/uppercase hex, invalid seed/length, extra argv -> exit2. Repeat valid case after negatives. Test actual raw argument payload at 4097 bytes as 8194 hex chars through PowerShell directly, not cmd.exe; preserve full argument bytes and command-line length. No standard-library source includes or external libs; CRT startup and compiler-generated helper imports still require native inspection and applicable gates.

## NQ02 / Frozen author-side example vectors (NOT_TESTED natively)

Raw: `raw 0 - e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855`; `raw 3 616263 ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad`. Multi-block raw 56 ASCII bytes abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq, expected 248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1. Encode exact ASCII to hex externally and verify raw length. These familiar known answers plus new padding-boundary samples below are not a complete cryptographic validation suite.

| Length | Seed | Expected SHA-256 |
|---:|---:|---|
|1|7|ca358758f6d27e6cf45272937977a748fd88391db679ceda7dc7bf1f005ee879|
|55|7|90049a7259f123e69f1cea2403d496ffa7b647cd45ea9f4487dd778f9578b246|
|56|7|40f60a3a579d89962bdffdbc476f9bd0d9a28231f4b65711c902127841d298e2|
|57|7|5f41070dcb2cf3aab44bb0eeef1e9c183d05ab9c5e64d73a2f6dbf3e5181f4e8|
|63|7|bfb702913b0eabf76eb88475599bd4932114c08fce4e205593d6b7a34eb85a2e|
|64|7|e7a402f6bfefa6ff48bc1fe1bb5b77e5c9c24ca9185937a8cf07a8fdaf2424f0|
|65|7|d1c3eeb9bcf3d1593eaddd2664f0adb6f4a9c0dc048012780e4b098d4c0aaca8|
|119|7|9dda2ff19b1a365f5a1aea438180f213ebd3b9471e96cb6eea744c0155a59a7e|
|120|7|0efebb7ad03dacd34c32e6fe6590e1536696faaad47d0bbe68c4c5898716d8dd|
|127|7|4c3c60813a50827cc68057ec8ae17d9806f6620a6c98d9be77d26b95b6972ffa|
|128|7|a1e19a9775b673aaeb645655cad464ac5cfed26e721f9eb068194c70af4119e9|
|129|7|5068a447ab2b324e59491e55149a9f597ca71fb2ead28bbb533d9549d388e35d|
|4095|7|8f18aa83f8a9b09a658ffdfc205282098397e1ee8f82d64685a70692dd7645e8|
|4096|7|4bdb590eaadb6efc9fc001b29f09b2af9edf289898cd204289fcf5557d97cb87|
|4097|7|1c33f7415ff963382f8b53da1b7c03352ab29641f939b0e47acdc99c1274e1f3|
|55|128|fca982680eb5bed9cd4f9e77e47e7bc9796c4b745af8749c1878d52d2de16c44|
|56|128|a0c2827444857aa38f73b4a5184380bdae2345d723dad5a05001da082d6d44b8|
|64|128|4bf02f8dbc6e7af110901bb6bd2902637fa83477c596b029ff589f11d9adeaee|
|4097|128|1a24da701989d88c39cef0f2f2e954d72d0cf8ac414e379f753f6fcbc7f6cb1c|
|55|255|db7203af303501f6c0b192028eedf76e51716f2753a63ff5bb76eb5c763cabde|
|56|255|d34abd11ecb556679bafb88fdecf8ca53a2bcaf8dd0f4007c4ebd9d92e1d2321|
|64|255|e09d2ef5c3b21b32bf13ab84f0dee6c4db62b11b5e0d6df42bced7e75d5de0b9|
|4097|255|70a16a6816b3b0cd2f622b4ee157650d184e9b7431710d62b495a0c723f9f1c9|

Tree argv after mode (three independently calculated expected roots per row):
```
7 6c46e05e85e8aa480ae511af3636f6436bb86063c5ceafab029e35e8cac709d4 8b5076cf062d6d80f411a9c2a70a3e72231b67bc4193d3410f8545ac8b8226b9 3efe50f0207e6e798278eef3aec02e7613ece0a592cf0f0c0ff4cb0c73282670
128 7000e0cf39a22784b5a8995ad669fa239714dd178091167d7dceb74c8f752729 a9ae59532fcc65cb7cea5c652780041ba10d815ec5383e8c065f36e7ad530dc9 bfead063fc774961a218aade545d86cd2e0b5d8fa52ddda6ba21dbd3d02e33fc
255 05b008d0959e51095f93ed0a46c5e2987b2eb863b51c0e22d84202a1172fbd5c ab6114efda519fc0f631bfaecc9d307a8510151778d4ea45bcd024a806d395b7 ba4a3ea15093df6e9a145197e9cf1a783886e411eaa268fef1cea8ba1c2f0279
```
Deep argv after mode (leaf, old and new root):
```
7 f1a5e14478579f24999a7e475668531331035d9ba57448a1563e4ddd79334fd7 80cccb208fa40566c4b17d4b89cf8e1c6002143037984ecbf3b0a19e54f3e41a 0c2bac1c2726f3c65d38f30067ef29e280bdbc3f6f9845ba471977f1fc58dc46
255 bf4de72ee0daaf988d9d3c964e6e3fab6d9ba9f7f3391f02568f2b47e1ab8d19 c23b6b82bea3d9b0b6fbdcb5ea4481efdd69cf577020830f5a5f3bf81abc3941 4eb45cf7d319cc976aaa00b6508ac8459b3c5ced0b9b592eb839f3181c4ea691
```
New computed population: 23 pattern hash answers, 9 tree roots and 6 abstract deep roots. 38 values (not native tests); original three literal digests and two negative population counts cross-checked separately. Source fixture authors 13 inclusion + 13 altered-page + 2 consistency and 2 wrong-root checks per tree invocation, plus depth stress on both ends and interior frontier boundary. Actual comparisons require execution.

## NQ03 / Offline native build and evidence procedure

Use approved isolated native Windows developer shells x86 and AMD64; PowerShell Core7.7.0, CMake/CTest3.30.0 if used; no downloads or substitute compilers. Verify tool versions AND pre-approved SHA-256 against independently retained allowlist, including cl, link, dumpbin, compiler backend, assembler if applicable, SDK headers/libs, CRT libs, PowerShell and build tools; capture effective environment, CL/_CL_/LINK overrides (reject unexpected), include/lib resolution, source hashes and executable dependency inventory. No authorization to weaken existing gates. Native tool hashes unavailable here. From clean disjoint run directories, absolute source and pinned tool paths, use commands equivalent to:

```powershell
# Illustrative commands only. Establish independently approved $Cl,$Dumpbin,$Source,
# $ArchFlags (x86: /arch:IA32 if supported; AMD64: empty), $Opt (/O2 or /Od) first.
Set-StrictMode -Version 2.0
& $Cl /nologo /Bv /c /std:c++20 /permissive- /Zc:__cplusplus /utf-8 /GS /W4 /WX /MT /Zi $Opt @ArchFlags /FAs /Faidr.asm /Foidr.obj $Source
# Stop and retain evidence on any nonzero exit.
& $Cl /nologo idr.obj /Feidr.exe /link /DEBUG /MAP:idr.map
# Stop and retain evidence on any nonzero exit.
& $Dumpbin /HEADERS /DIRECTIVES /SYMBOLS idr.obj
& $Dumpbin /HEADERS /IMPORTS /DEPENDENTS /DISASM idr.exe
& $Dumpbin /UNWINDINFO idr.exe # AMD64 only, record unsupported x86 separately
& .\idr.exe raw 3 616263 ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
# Capture actual exit for each command, each argv and first difference.
```

Do not combine incompatible dumpbin options if tool rejects; rerun separately as a new recorded attempt. Record every command and exit, stdout/stderr, file hashes, UTC ZULU start/end, effective optimizer/architecture, executable/OBJ/PDB/MAP/assembly hashes. /MT chosen as prospective explicit static CRT profile, not automatic approval; verify actual helpers/CRT licensing and existing gate scopes before admission. Build original R01 fixture separately, both opt profiles, as well as this runtime fixture; no alternate compiler or fake defines. Four profile combinations x86/O2, x86/Od, AMD64/O2, AMD64/Od, two fixtures each; /Od diagnostic only. PE Machine/Magic 014C/010B or 8664/020B. x86 /arch:IA32 capability not proof of i486 or i586; inspect opcodes including helper calls, SSE/SSE2 or later ISA use, CRT startup and reachable paths, /GS, __chkstk, arithmetic helpers, unwind and imports. Record unexpected findings as HOLD; no disabling /GS or replacing approved compiler. /FAs and map alone cannot prove peak stack; inspect call graph, recursion maximum, stack allocation, prolog/epilog and unwind, measure stack committed/high-water on actual native runtime with independent approved instrumentation (including near-max deep modes, fault paths and full original test). Record measurement method, accuracy, unmeasured kernel/driver scope. Microsoft DUMPBIN reference https://learn.microsoft.com/en-us/cpp/build/reference/disasm . No native ISA or stack evidence manufactured. No actual script executed; these are instructions requiring host-specific verified setup, log capture and supervisor described below.

## NQ04 / ALONZ memory admission

One aggregate 4GiB=4294967296 bytes=1048576 accounting pages of4096. Reserve before launch through existing independently qualified supervisor; do not launch uncontained worker then attach afterward. Use page charge q=b/4096+(b%4096!=0), check q<=remaining, deduct under synchronized lease; no overflow addition or reclaim on stale process claim. Count old and replacement processes, all child/helper workers, hash/recursive frames, runtime/CRT, evidence buffers, mapped views/caches and protected GROUNDING resources; explicitly define disjoint accounting boundaries and reconcile measured commit/resident/other charges without double counting. A Windows job-wide commit cap is only one possible mechanism, not full project accounting. Parent/supervisor, external tooling, build vs runtime scopes and orphan handling explicitly recorded; any unobservable required charge HOLD. Per-process address space independently admitted (x86 limits may be lower). No actual job handle or OS enforcement provided here. Reserve complete worst-case overhead before using cap; exact-cap mathematical fixture is not instruction to allocate all system RAM. Native test cases exact cap, cap+1 byte, 4095/4096/4097, U64_MAX and negative decode, failed allocation, stale/double release, simultaneous competing reservations, restart overlap and interrupted retirement. Verify no second generation if reservation unavailable, original custody intact, SHORT/RESOURCE -> GROUNDING with protected reserve. Capture measured peak across every participating process and admission high-water, leases, pre/post state and rejected requests; sample-only polling cannot exclude transient peak. Compare both optimized profiles independently to cap including supervisor/retained state; no successful native admission without measurement and enforced bound. No actual stack/ISA/aggregate native receipt in this packet.

## NQ05 / Receipt and qualification gates

Per case record run ID, parent/attempt, exact source tree and tool digests, profile, command and runtime argv, external expected digest/exit plus provenance and freeze time, actual digest comparison/exit, first differing byte or failing stage, full retained output, binary/disassembly/stack/ISA receipts, all resource reservations and observed peaks, UTC ZULU, reviewer independence and dissent. Keep original logs; new ID for new run, no silent overwrite or accepted rerun replacing failure. Full native original fixture populations, boundary and mutation cases, independent new proof vectors and source-binding review remain required. Authenticated root and durable journal qualification separate; empty-prefix consistency vacuous, not authentication. SHA algorithm implementation reviewed independently; no assertion of security assurance from KATs. Same-author known-answer generation distinct from candidate, not independent PENCE approval. Scope record statuses text, copyable IDs, no reliance on color; actual accessibility evaluation pending. Existing 36 lots and prior acceptance unchanged; entry workflows 5 success,3 failure (EXCITE52234276027, HEXADI52234270283,LADDERDI52234270295),3 unfinished; reviews/threads/comments empty. All native statuses NOT_TESTED, independent PENCE HOLD, release HOLD. Failure never becomes policy. Chosen, never assumed.
