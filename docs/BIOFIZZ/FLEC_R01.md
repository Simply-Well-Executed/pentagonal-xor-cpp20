<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# BIOFIZZ FLEC R01 | GLONASS SILVERTHREAD | PENTAPI MAXIMUM ASSIST
RELEASE HOLD. User-selected project vocabulary: SOURCE = RAW SOUNDWAVE; HYPERNION = MIDI SAMPLES; CRWARSTARS = WAVE or .WAV; AIRMAN x CRWARSTARS = FLEC. These are local labels, not amendments to historical HYPERNION, AIRMAN, BIOFIZZ or CISTIRN source identities. User-directed mapping is recorded; this lab's mathematical specialization is EXPLORATORY.

## Custody checkpoint
PR #454, milletstoned/application-r01, starting observed HEAD 099616ba4b47cec351d963ed95dadde5e1b71385. Compared against historical checkpoint 7766aea2e48525b3504d2b0b36595336b9fd9dc8: ahead 395, behind 0, connector-reported. Core commit dad7e6d38aefd55de70faadfaea2898179139e5c; qualification source ae3e2a00bf6e623c52b1230fb47ea9bf6af00e0e; isolated target 1faaa0ebbaaa892be8c7ee66a69baeeb68f4d219. UTC ZULU repository timestamps are GitHub commit metadata, not invented native receipts. No merge, main write, workflow activation, or historical experiment modification.

## PENTAPI five faces
T1 Z-CLINE: absolute spectral intervals and guard classification.
T2 SOUNDWAVE: raw sampled source and time reference.
T3 LAMBDA: spectral magnitude and coordinate representation.
T4 RF: phase, mixing, branch and medium-aware propagation.
T5 LISP: articulation of speech (not the programming language), acoustic transform with retained original and residual.
This is a proposed mapping of the four spectral faces plus the user-directed fifth. LISP is not a clinical speech assessment.

## Architecture and qualification state
| Module | R01 implemented source | Remaining obligation |
|---|---|---|
| SOUNDWAVE | signed 16-bit sample count input; disjoint/touching/overlap band classifier | acquisition calibration and real signal guard definition |
| LAMBDA | exact squared magnitude of each complex DFT bin | general window, normalization, amplitude and PSD conventions |
| Z-CLINE | bounded absolute half-open frequency intervals, in Hz | explicit bin-to-frequency ledger, signed baseband and carrier mapping |
| MOSFETTING | full-wave absolute count, sign witness, squared-count proxy | integrate existing MOSFETTING_R01 diode model only with calibrated electrical units |
| ORGANISMS | two nonoverlapping time frames, four bins each, per-bin energy aggregation | explicit station/time/route grouping and variable frames |
| CROCODILE | nonnegative positive offset magnitude | offset application across named stages |
| ALIGATOR | nonnegative magnitude of negative offset; mutually exclusive with CROCODILE | preserve exact spelling and branch semantics |
| TINASTAR | custody tuple, first frame index, I/Q and group energies | explicit mixing branches, residual, phase winding and observed reference time |
| ARCARC | exact axis/quadrant classification from I/Q; undefined at origin | bounded numeric angle with error witness |
| PiPi | compare independent algorithms, invert DFT, compare expected raw PCM and grouped energies | independent external observation and authenticated witness |
| GOLDEN | direct per-bin DFT, eligible for parallel execution | actual scheduler and aggregate admission |
| VAMPIRE | serial factored four-point DFT | general serial reference and independent native receipt |

No prior module has been replaced. The local rectification proxy is not an electrical power result; actual MOSFETTING_R01 already has diode-drop/resistive-load and signed branch semantics. Existing TINASTAR_R01 symbolic winding and ORGANISMS_R01 workbook grouping remain independent.

## Exact scope
48,000 samples/s, mono PCM16, two frames of four samples, rectangular/no taper, no overlap. DFT X[k]=sum x[n] exp(-i*2*pi*k*n/4). All roots are exactly 1,-1,+i,-i. Inverse uses conjugate roots and exact division by four. Parseval: sum |X[k]|^2=4*sum x[n]^2. Bound |Re|,|Im|<=131072, signed 64-bit arithmetic; no approximate pi, float, normalization rounding, or dynamic allocation. Bin spacing is 12,000 Hz: k=0 DC, k=1 +12,000 Hz, k=2 Nyquist, k=3 -12,000 Hz in the signed convention. Full spectrum is retained, including conjugate bins. No arbitrary-length FFT or spectral resolution claim. Guard ZERO means touching half-open band boundaries; it does not turn an electromagnetic field into sound. Helpers put/get use internal fixed offsets and widths <=4; arbitrary untrusted offsets are outside this lab contract and must be hardened before external exposure.

## SOURCE / HYPERNION / CRWARSTARS / FLEC
MIDI performance messages describe musical events, not recorded PCM. HYPERNION MIDI SAMPLES is the user-selected project name for MIDI event plus future rendering/sample-bank custody, not a claim that MIDI itself stores sampled sound. Freeze event timing, channel, note, velocity, controller, program, render profile, sample-bank identity, and deterministic synth policy before MIDI-to-WAVE comparison. SOURCE and rendered WAVE must be separate records: a MIDI rendition generally cannot reconstruct the original soundwave. No actual MIDI parser, transcriber, instrument synthesizer, or live acquisition is implemented here.

CRWARSTARS R01 generates a 60-byte canonical RIFF/WAVE record: 16-byte PCM fmt chunk, 16-byte data chunk, little endian, 48kHz mono signed PCM16. Decoder accepts only that fixed profile and exactly matching header; general RIFF chunk walking, length checks for variable external buffers, unknown chunk/padding rules and multichannel support remain pending. A changed audio byte may still be valid PCM. PiPi compares to an expected independently retained record; neither WAV nor custody identifiers authenticate provenance. The WAV buffer is not written to disk or played.

FLEC combines AIRMAN topology with CRWARSTARS WAVE observations. Next model: station identity, directed time-varying edge, observation epoch, propagation delay, medium and coordinates; one waveform observation per edge/station/frame, separate source and route identity. Electromagnetic and acoustic channels remain separate. HYDROMANCY is project terminology for water-related attenuation, refraction, scattering and hydrodynamic observations using established physics only. Vacuum does not carry acoustic pressure waves. No constellation link budget, electromagnetic solver, water model, or orbital integration implemented.

## Native evidence and restrictions
0BSD original bounded C++20 source, no standard library or POSIX includes, heap, CRT math, network imports or live hardware in the new core. Test main uses normal compiler startup; binary CRT imports, CRE-free (exact term, definition pending), zero-call requirements if applicable, full 4 GiB aggregate admission, and native policy gates are NOT qualified. Native MSVC/CMake 3.30.0 only; no GCC, Clang, prohibited runtime or CI workarounds. Static assertions authored, not compiled. Qualification fixture covers 625 small integer combinations and reverse-order second frames; known WAV data bytes, all 44 single-byte header mutations, sample tampering, invalid routes, offsets, modes, guard domains and spectral mutations. Analytical expected count, NOT a run result. Independent review and PENCE remain open.

## Qualification command (for a local authorized Windows MSVC developer shell)
    cmake -S labs/BIOFIZZ/FLEC_R01 -B out/FLEC_R01 -G "Visual Studio 17 2022" -A x64
    cmake --build out/FLEC_R01 --config Release
    ctest --test-dir out/FLEC_R01 -C Release --output-on-failure

Record actual compiler/tool versions, source and binary hashes, exit codes, UTC ZULU (+00:00), resource admission, import audit, and separate independent observations. Do not convert source assertions into executed evidence. No release or dependency gate changed.

## Public format references
- MIDI Association, About MIDI: https://midi.org/about-midi-part-1overview
- Microsoft, Resource Interchange File Format: https://learn.microsoft.com/en-us/windows/win32/xaudio2/resource-interchange-file-format--riff-
- McGill WAVE specifications: https://www-mmsp.ece.mcgill.ca/Documents/AudioFormats/WAVE/WAVE.html
No third-party source code imported.
