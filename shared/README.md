<!--
Copr.© 2026 by PAUL ALLEN CHEEK mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

Scope: original first-party contributions only; existing reservations remain authoritative.
-->

# Pentagonal XOR and SWE Trust Boundary Guard

This repository contains two related but distinct components:

- **Pentagonal XOR std-free C API**: an include-free, allocation-free header for five scalar inputs and derived scores.
- **SWE Trust Boundary Guard**: a separate C++20 proof of concept for validating release metadata.

Neither component is a security certification.

## Pentagonal XOR: std-free C API

Header: `shared/pentagonal_xor_std_free.h`

Properties:

- No `#include` directives, standard headers, C++ standard library, heap allocation, or platform API calls.
- C-compatible declarations and `static inline` functions.
- Compiles as strict C11 and can also be included by C++.
- Five-input AND, OR, odd-parity XOR probability, partial score, and historical fifth-root score.
- Array and struct forms of the parity expression.
- Fifth root uses bounded Newton iteration plus power-of-two range reduction; no `pow()` or `math.h`.

### Input contract

The five feature values supplied to `swe_pxor_scores5` are expected to be finite doubles in `[0,1]`. Under that interpretation:

- `and_score` is the product of all five values.
- `or_score` is one minus the product of their complements.
- `xor_score` is the probability of an odd number of successes, assuming independent Bernoulli inputs.
- `partial` is `or_score - and_score`.
- `legacy` is the real fifth root of `and_score`.

The fifth-root helper supports finite signed inputs, including negative values. NaN and infinities are outside its documented contract. Floating-point results are approximate, not exact rational arithmetic.

### Windows legacy-target selection

The header defines `SWE_PXOR_WINDOWS_LEGACY_TARGET` at preprocessing time:

- `1`: `_WIN32` is defined and `_WIN32_WINNT` is absent or below `0x0A00`.
- `0`: non-Windows target, or Windows 10+ API target.

**Important:** this is compile-target classification, not detection of the Windows version installed at runtime. `_WIN32_WINNT` is a build target/API compatibility setting. A binary cannot reliably infer the actual host OS version from this macro. The std-free header is portable and may be used on every target; legacy Windows builds can select it using this macro without importing the C++20 implementation.

Example:

```c
#include "pentagonal_xor_std_free.h"

#if SWE_PXOR_WINDOWS_LEGACY_TARGET
/* Keep the legacy-compatible, std-free path. */
#endif
```

### Linux, Android, and Unix preprocessor targets

The same include-free header also exposes normalized integer flags:

| Macro | Meaning |
|---|---|
| `SWE_PXOR_TARGET_LINUX_KERNEL` | Compiler advertises a Linux kernel target, including Android toolchains that define `__linux__` |
| `SWE_PXOR_TARGET_LINUX` | Linux kernel target excluding Android |
| `SWE_PXOR_TARGET_ANDROID` | Android target using `__ANDROID__` |
| `SWE_PXOR_TARGET_UNIX` | Compiler advertises `__unix__` or `__unix` |
| `SWE_PXOR_TARGET_APPLE` | Apple Mach target |
| `SWE_PXOR_TARGET_WINDOWS` | Windows target using `_WIN32` |

All flags evaluate to `0` or `1`. They describe the **compile target** and can overlap where appropriate (e.g., Linux and Unix). No runtime OS probing, external includes, or Valve SDK code is needed.

For example:

```c
#include "pentagonal_xor_std_free.h"

#if SWE_PXOR_TARGET_LINUX
/* Linux-specific integration belongs here; the math stays portable. */
#elif SWE_PXOR_TARGET_ANDROID
/* Android-specific integration. */
#elif SWE_PXOR_TARGET_WINDOWS
/* Windows-specific integration. */
#endif
```

**Reference and licensing:** Valve's [Half-Life / GoldSrc SDK](https://github.com/ValveSoftware/halflife) demonstrates distinct Linux Makefiles and platform-specific preprocessor branches. It is a design reference only. Its SDK license has restrictions that differ from this project's 0BSD license; no Valve code was copied.

## SWE Trust Boundary Guard (C++20)

The guard is a separate five-channel metadata-validation proof of concept. It checks HTTPS scheme, exact trusted authority, relative path syntax, SHA-256 hex syntax, and artifact-name syntax. Its release decision is AND. OR and XOR are diagnostics only.

## Build and test

PowerShell 7:

```powershell
cmake -S shared -B shared/build
cmake --build shared/build --config Release
ctest --test-dir shared/build -C Release --output-on-failure
```

CI builds the C++20 guard and compiles the std-free header as strict C11 across Linux x64/ARM64, Windows x64/x86, and macOS Intel/Apple Silicon.

License: [0BSD](../LICENSE). Copyright (c) Paul Allen Cheek.


## Public audit headers in the release package

DecaSigma, Triπ and COREAO are shipped as standard C++20 header-only
APIs, with the public C11 parity header. Build a release package from the
repository root and use the installed `swe::swe_audit_headers` CMake
interface target with `#include <swe/coreao.hpp>`. The root CI matrix
checks this through an independent installed-package consumer.

The [release pre-flight checklist](../docs/RELEASE_PREFLIGHT.md) documents
the no-debugger-stop policy. Compile-time checks and generated PDBs
are not execution pauses, and the one-path XOR CLI stays unchanged.

## Stability-10D and Coreo stereo headers (C++20)

- [`stability10d.hpp`](stability10d.hpp) wraps the *existing* five-input parity operator in three overlapping five-ligand rings (nine distinct inputs), emits exactly six LE bytes and the single ring-agreement scalar.
- [`coreo_stereo.hpp`](coreo_stereo.hpp) models the PR #17 stereo forward/reverse/Z-fold transformation without heap, IO or model weights.
- [Protocol and provenance](../docs/STABILITY10D.md); [Android experimental application](../docs/ANDROID.md).

Neither header does speech-to-text. The 0BSD original-source files and inherited historical source provenance remain separate.

## COREAO RF +9 dBi extension

The separate header [`coreao_gain.hpp`](coreao_gain.hpp) adds
an include-free, fixed-gain RF calculation:
conducted input watts → idealized +9 dBi reference gain →
derived EIRP watts, with reverse reconstruction and guards.
It is a *domain-specific* `swe::coreao::rf_gain` operation,
not a change to the original DecaSigma COREAO audit,
Pentagonal XOR parity, or audio Stability.

[Full RF gain constraints and numeric tests](../docs/COREAO_GAIN.md).


## OBSERVATION C++20 replay contract

[OBSERVATION.hpp](OBSERVATION.hpp) provides the shared C++20 METHOD for deterministic observation replay: freeze input, establish a baseline, replay, compare model-owned invariants, and emit a stability receipt. BIG_BANG_THEORY, SLOPPY_BIG_BANG, and THE_ORIGINAL_BIG_BANG_MODEL currently use the contract with 999 compile-time replays.

Repeatability is not treated as independent evidence, causation, or proof of a theorem. See [OBSERVATION C++20](../docs/OBSERVATION.md).
