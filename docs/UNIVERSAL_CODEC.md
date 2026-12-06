# UNIVERSAL_CODEC C++20

Status: EXPLORATORY. RELEASE=HOLD.

UNIVERSAL_CODEC gives the CODEC geometry an explicit orientation:

- LEFT = DECODE
- RIGHT = ENCODE

The two evidence poles are cross-product multiplied in both directions using the repository's existing `CULTURES::CROSS_PRODUCT_MULTIPLY`. The reverse product must be the transpose of the forward product.

## NORP reduction

NORP is project-local terminology. It is not claimed as a standard codec, MPEG, Boolean, or information-theory operation.

For each corresponding forward/reverse evidence cell:

- FAIL + anything -> FAIL
- otherwise UNKNOWN + anything -> UNKNOWN
- PASS + PASS -> PASS

This preserves contradiction and uncertainty instead of flattening them into success.

`MARRY(DECODE, ENCODE)` records both products, their transpose witness, the complete reduced matrix, and the resulting laboratory status.

## FOLDLONGA / MPEG seam

`MPEG_FOLD` adapts a UNIVERSAL_CODEC witness path to the already-existing nine-lap `REPORT::INVERSE::FOLDLONGA` bidirectional fold. This is the project integration the earlier MPEG metaphor pointed toward.

The repository does not currently contain an MPEG encoder/decoder implementation. Therefore:

- `MPEG_FOLD` is not MPEG conformance.
- UNIVERSAL_CODEC is not a universal real-world codec.
- Cross-product transpose symmetry does not prove ENCODE and DECODE are mathematical inverses.
- Evidence failure and UNKNOWN states are retained.

Native MSVC/CTest: NOT_TESTED in this connector session.
