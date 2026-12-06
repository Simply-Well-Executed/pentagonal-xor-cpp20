<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# DONBASS: LOCAL derivative

Original user-provided ZXY cascade prototype, adapted to the repository's existing SWE::nullRPC LOCAL interface (shared/nullrpc.hpp). LOCAL remains unchanged. Three spatial coordinates; timing, squared values, symbolic address and self-pointer are metadata, not extra spatial axes. EQUILIBIRIUM ordinary 3D admission.

The signed symbolic address -12401244 is returned by a pure constexpr function. Actual pointers point to caller-owned SLOT storage, never to a fabricated integer address. SLOT is noncopyable; independent jobs must own separate SLOT and CascadeContext objects, and synchronize any shared access. Returned pointers remain valid only while the owning slot lives. No JIT, physical cache placement, transactional database, remote calls or parallel performance claim.

Source inspection of the supplied prototype: COSMICIK always returns nullptr; returning the address of its automatic cousin would dangle. Self pointers copied by value do not reliably rebind. A void function cannot return a numeric value. Unary minus on an unsigned integer wraps; signed -12401244 is a token, not a dereferenceable pointer. The original inverse-square expression passes radius squared into an operation that squares again. DONBASS deliberately uses the regularized kernel v/(1+r^2), with direct division and no Newton approximation; this is a semantic correction, not bitwise equivalence. Null context, backward clock, overflow, out-of-domain coordinates and occupied slot reject before mutation.

Synthetic fixture: starting at 100, input ZXY=(5,3,4), hypothetical=(4,2,3), output ZXY=(4.5,2.5,3.5), Q=1, zQ=4, b=3, current=104. Second denominator 159/4; output ZXY=(18/159,10/159,14/159) as floating-point approximations. Two separate slots retain different real pointers and same symbolic token. Source assertions only; native MSVC execution, disassembly, CPU cache behavior and benchmarking NOT TESTED. GCC command in supplied example is not adopted under repository compiler policy. No invented undocumented hardware feature.

## Independent source review

Review baseline d86c4682d4c62e43f6f22e25da93fd8951cd1c9a. Original supplied program preserved in [historical prototype](../Archive/Retired/DONBASS/single_file_cpp20_sim_addr_zxy.cpp.txt), not a build target; original GCC invocation retained as evidence only. The archive text is unmodified except terminal newline representation. Its original main tests nullptr, not successful pointer recovery.

Correction: 1 + (4.5)^2 + (2.5)^2 + (3.5)^2 = 159/4, not 149/4. Prior documentation error corrected; executable formula unchanged. Explicit nonmovable SLOT and constexpr default construction clarify stable ownership. Raw returned pointer remains a borrow; callers must keep slot alive and must not copy the self-referential Vec9a expecting self-pointer rebinding. Shared contexts or slots require external synchronization. No security boundary is implied by nullRPC or a symbolic signed token.

| Fixture | Independent requirement |
|---|---|
| D01 | Signed symbolic address and empty slot |
| D02 | ZXY order, squared fields and self-pointer |
| D03 | Nonzero elapsed clock and null hypothetical |
| D04 | Independently calculated regularized inverse-square outputs |
| D05 | Separate job contexts and storage |
| D06 | Occupied-slot rejection without mutation |
| D07 | Null context and backward clock rejection |
| D08 | Tick overflow rejection and exact upper boundary |
| D09 | Input/hypothetical bounds and glint expiration |

Nine distinct constexpr functions and static_assert declarations added. Derived double comparison tolerance 1e-12 is explicit, not an exact rational arithmetic claim. No native build, thread stress test, disassembly, cache measurement or independent human review performed. Existing source assertions retained. Release HOLD.
