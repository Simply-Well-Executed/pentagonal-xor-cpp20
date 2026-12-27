<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
SPDX-License-Identifier: 0BSD
-->

# BLEEDING R01 operand and evidence contract

**Design candidate.** This contract concerns identity comparisons on previously decoded, read-only records. A successful result authorizes no execution. This plan leaves PE parsing, image loading, linking, signing and installation outside the selector.

## Three distinct requests

| Request tag | Numeric operand | Required input slots | Result | Selected member |
| --- | --- | --- | --- | --- |
| ZERO | Present, exactly 0 | Left only | MATCH_0 | Left, PE32 |
| ONE | Present, exactly 1 | Right only | MATCH_1 | Right, PE32+ |
| NULL_OPERAND | Absent by explicit tag | Left and right | PAIR_ONLY | None |

A missing request has no tag. An empty string, an unrecognized tag, an out-of-range integer and a conflicting tag/value pair are invalid. Parse these states before any Boolean conversion. In particular, `false`, integer zero, a null pointer, a default-initialized object and a missing argument are not interchangeable evidence. The proposed C++ interface uses a scoped request tag with a non-acting default and explicit construction. Do not overload a pointer sentinel or C++ `NULL`.

For the fixtures, `0`, `1` and `NULL` are literal text tokens for the three requests. The null token is the project name for an intentional absence of a numeric operand. The validator preserves it even if both input records are missing. A caller must make a new explicit request to select an individual member later.

## Source records

A slot can be absent or contain one complete pair of decoded fields. Keep the input object identity and original bytes alongside the decoded values. A slot with one field missing is malformed. A number outside the unsigned 16-bit domain is rejected before narrowing. A present zero field remains a value and fails the exact profile comparison.

| Project profile | Machine | Optional-header Magic | Logical 32-bit key | Field bytes in little-endian order |
| --- | --- | --- | --- | --- |
| P0, Win32 x86 | `0x014C` | `0x010B` | `0x014C010B` | Machine `4C 01`, Magic `0B 01` |
| P1, AMD64 | `0x8664` | `0x020B` | `0x8664020B` | Machine `64 86`, Magic `0B 02` |

The [Microsoft PE specification](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format) describes the COFF Machine field and the separate image optional header. A bare COFF object has its own evidence path. It cannot supply image Magic merely because Machine is known. The two logical fields are grouped for comparison here. Do not read them as one contiguous word from a file. These two profiles deliberately exclude other valid Windows targets.

The input to a future adapter must come from a bounded, separately reviewed reader. Require proof of file kind, complete field spans, trusted length, immutable source identity and an unchanged observation interval. Check `offset <= size` and `length <= size - offset` before accessing a span. A successful combination of two fields says nothing about the remainder of an image. Keep structural validation, platform support, integrity, trust and execution permission separate.

## How the ACL analogy works

[An ACL wildcard](https://www.cisco.com/c/en/us/support/docs/security/ios-firewall/23602-confaccesslists.html) treats a set wildcard bit as a position that may vary. Here it is useful for generating tests. Six set bits permit six independent choices, while the two requested identities differ by one coordinated choice.

| Operation on Machine | Binary, most significant bit first | Hex |
| --- | --- | --- |
| P0 | `0000 0001 0100 1100` | `014C` |
| P1 | `1000 0110 0110 0100` | `8664` |
| P0 XOR P1 | `1000 0111 0010 1000` | `8728` |
| Fixed-bit mask | `0111 1000 1101 0111` | `78D7` |
| Common set bits | `0000 0000 0100 0100` | `0044` |

Numbering from the least significant bit at index zero, positions 3, 5, 8, 9, 10 and 15 differ. The diagnostic predicate `(machine & 0x78D7) == 0x0044` covers 64 of 65,536 possible words. Exactly 62 fall outside the two intended endpoints. For instance, `0x0044` and `0x876C` pass this wildcard and even have XOR `0x8728` together. Both fail the exact endpoint check. No registry snapshot can turn a wildcard into a permanent two-member allowlist.

## Exact derivation and inverse

Use the repository's ALONZ / WIDE64 rule. For this bounded unsigned calculation let U be a verified 64-bit unsigned integer. Validate raw input ranges before shifts. The following is specification pseudocode for logical values. It performs no I/O.

```text
K(machine, magic) = (U(machine) << 16) OR U(magic)
K0 = 0x014C010B
K1 = 0x8664020B
D  = K0 XOR K1 = 0x87280300

K0 XOR D = K1
K1 XOR D = K0

PAIR = (U(K0) << 32) OR U(K1) = 0x014C010B8664020B
LEFT  = PAIR >> 32
RIGHT = PAIR AND 0xFFFFFFFF
machine(K) = K >> 16
magic(K)   = K AND 0xFFFF
```

Both shifts are smaller than the working width. For checked 16-bit input fields, K is at most 2³² − 1. For checked 32-bit halves, the ordered key is at most 2⁶⁴ − 1. The fields do not overlap. The inverse extracts both exact values and their positions. Reject excess bits before packing. A narrower output needs its own range proof.

The two Machine values differ by `0x8728` and the two Magic values by `0x0300`. Neither difference is a header value. The combined difference is a reversible consistency check on a known pair. It cannot supply a missing source record. The null key is a projection of two already verified identities. Its 64 bits carry no revision, paths, timestamps, digests, authentication or authority. Carry the tag and both complete evidence references separately. No raw C++ object layout is a wire format.

## Decision procedure and precedence

Apply the following ordered rules to an immutable input. An omitted tag is an incomplete request. Each required slot must be present for a positive result. A malformed populated slot outranks a missing peer when a valid request tag is present.

1. **Decode request.** Missing tag returns `HOLD / NO_REQUEST`. Empty, unknown, out-of-domain or contradictory requests return `REJECT / BAD_REQUEST`. Do not inspect a default member.
2. **Check shape.** A populated slot outside the requested set returns `REJECT / EXTRA_SLOT`. A half-present or syntactically malformed slot returns `REJECT / BAD_FIELD`. Values wider than 16 bits or negative return `REJECT / RANGE`. Validate all populated slots at each step, left before right.
3. **Check roles.** Require each populated slot to equal its literal profile. A wrong Machine or Magic, duplicate, crossed profile, object-only record passed as an image, or reversed pair returns `REJECT / PROFILE`. For fixtures the object-only case is a partial slot and stops at BAD_FIELD. Object-only provenance masquerading as a complete image fails this role check.
4. **Check binding.** A known incompatible revision, protocol, generation or conflicting source identity returns `REJECT / CONFLICT`. This takes precedence over absence of the other member. Evidence of a missing required slot gives `HOLD / NEED_MEMBER`. A missing binding gives `HOLD / NEED_PROOF`. An expired binding gives `HOLD / STALE`. Unexpected binding codes fail closed with `REJECT / BAD_BINDING` before evaluating member completeness.
5. **Construct a candidate.** ZERO returns `MATCH_0`, ONE returns `MATCH_1`, and NULL_OPERAND returns `PAIR_ONLY`. For the pair, verify both inverses and the XOR witness, retain both references and leave selection empty. Any internal invariant failure returns `HOLD / INTERNAL` with the original witness retained.
6. **Commit the result once.** A positive result can populate only a new caller-owned comparison record. HOLD and REJECT leave the prior record unchanged, with a separate diagnostic. A stale previous selection must never be served as the result of this call. No outcome mutates source bytes or authorizes publication.

Use literal comparisons for the primary decision and independently derived relations for validation. A detected contradiction is retained even if a later run succeeds. Report request kind, reason and original role in plain text, without depending on color or a numeric code alone.

## Cohort and provenance

The proposed cohort consists of the repository, source commit, approved protocol revision, shared input corpus and generation. The two builds have distinct target settings, artifact identities, binary hashes and native receipts. Compare common fields for equality and check each architecture-specific field against its own manifest. Requiring the two binary hashes to be equal would erase the very distinction under test.

The TSV binding token is synthetic test data. In a production adapter, resolve proof from evidence records under independent review. A caller-supplied `OK` or a self-asserted approval flag can never substitute for that work. Duplicate records for one role must be rejected before constructing the two-slot representation. Never retain the last duplicate silently.

Read the [PE32](PE32.md), [PE32+](PE32_PLUS.md) and [PE64](PE64.md) station plans for the work needed to implement these rules. The [qualification chapter](QUALIFICATION.md) specifies independent challenge cases.

## Navigation

- [Repository home](../../README.md)
- [BLEEDING program index](README.md)
- [Previous chapter, BLEEDING program index](README.md)
- [Next chapter, PE32 project](PE32.md)
