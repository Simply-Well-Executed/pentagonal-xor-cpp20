<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# FLEC R09 LISP MATRIX V01 | user-specified coefficients | RELEASE HOLD

## Provenance and semantic separation
User instruction in the R09 continuation explicitly supplies the following matrices (row-major, unchanged):
    MRe          MIm
    1 0 1 0       0  1  1  0
    1 1 0 0      -1 -1 -1 -1
    1 1 1 1       0 -1  1  0
    0 1 0 1       1  0 -1 -1
The source of these exact coefficients is the user, not an identified publication. The user's claim about realistic software-synthesized sound is a hypothesis requiring controlled perceptual and acoustic evidence. Preserve the original R01 DFT and R08 REVIEW Fourier matrices, no silent replacement. R09 is a new LISP mixing coordinate operator, not DFT bins, a physical vocal tract, a MIDI sample renderer or an audio file. Row meaning, sample ordering, source-to-render mapping and perceptual use remain proposed; the initial mathematical admission uses a real four-sample PCM16 column vector. Retain SOURCE, HYPERNION, CRWARSTARS and AIRMAN x CRWARSTARS identities separately, unchanged FLC4 v1 and historical schemas.

## Mathematical preflight
For real x=(a,b,c,d)^T, Re=(a+c,a+b,a+b+c+d,b+d), Im=(b+c,-a-b-c-d,c-b,a-c-d). GOLDEN uses independent matrix rows, VAMPIRE explicit sums; neither is a runtime concurrency claim. Re row 2 (zero-based) equals rows 0+3, so Re alone is singular. Full stacked real transform [MRe;MIm] has column rank 4: recover a=(Re0+Re1-Im0)/2, b=Re1-a, c=Re0-a, d=Re3-b. A second inverse uses Im alone: b=(Im0-Im2)/2, c=(Im0+Im2)/2, a+d=-Im1-Im0, a-d=Im3+c. Reject nonintegral reconstruction, out-of-domain values and disagreement in any of the eight coordinates. Compare to independently retained expected PCM, not merely to a derived copy. No arbitrary analog reconstruction claim.
The exact digital squared-coordinate energy equals x^T G x, G=MRe^T MRe+MIm^T MIm:
    5 3 2 1
    3 6 2 3
    2 2 6 3
    1 3 3 4
G is not 4I. Example (1,2,3,4) -> Re=(4,3,10,6), Im=(5,-10,1,-6), energy 323 vs input 30. Constant (1,1,1,1) produces energy 49 vs input 4, whereas the four-point DFT yields energy 16. No reuse of Parseval factor 4, no false frequency labeling or physical watt units. Integer output bounds [-131072,131072] and all bounded intermediate arithmetic fit signed 64 bits. For a future PCM projection, worst-case coordinate magnitude can exceed PCM16; explicit gain, saturation/quantization and residual custody will be required. No gain or playback mapping silently chosen.

## Historical research context (reference only)
1. Shinichiro Hashimoto and Mitsuharu Matsumoto, "Synthesis of Vowels by a Digital Computer", Journal of the Acoustical Society of Japan 20(6), 1964, starting p.385; first page and abstract inspected. https://www.jstage.jst.go.jp/article/jasj/20/6/20_KJ00001452167/_pdf/-char/ja . Describes computer synthesis of five Japanese vowels using time-varying speech parameters including three formant frequencies and bandwidths. The authors report natural/intelligible results for their own synthesis. This is not validation of the user's matrices.
2. 角川 靖夫 and 中田 和男, vocal-tract configuration to frequency spectrum, 1964-11-30, JASJ 20(6), pp.375-384. https://doi.org/10.20697/jasj.20.6_375 . Abstract describes acoustic propagation and equivalent network methods for estimating formants and anti-formants.
3. 梅田 規子 and 寺西 立年, acoustic vocal-tract speech synthesis, 1966-07-30, JASJ 22(4), pp.195-203. https://doi.org/10.20697/jasj.22.4_195 . Abstract reports configurable vocal-tract models, glottal excitation and the influence of source spectrum and tract geometry on speech character.
4. 平崎 孝 and 伊達 玄, Computer Controlled Terminal Analog Speech Synthesizer, NHK technical research laboratory, 1966-11-30, JASJ 22(6), pp.362-363. https://doi.org/10.20697/jasj.22.6_362 . Bibliographic listing inspected; no detailed method claimed.
Research supports a separate source/filter synthesis investigation: excitation, pitch, formants, bandwidths, envelope, transitions and controlled listening tests. No paper located proving these exact 4x4 matrices or comparative superiority. No journal code, scans or third-party library imported. PENCE source review NO_CONCLUSION.

## Authored implementation and qualification
Core shared/BIOFIZZ_FLEC_R09_LISP_MATRIX.hpp commit ae0a8c1603286054fa81295bca18690ce8f9a335. Standalone LISP_MATRIX.cpp commit 2d1892ecda275100d4a6b0af845b6b0dcac81b31. 625 small-domain frames, 16 signed PCM16 extreme combinations and 8 coordinate-tamper cases = 649 counted authored loop cases, plus independent column witnesses and explicit invalid range. No test run, no accepted module. All static_assert statements are source, not executed receipts.
Proposed next perceptual experiment: freeze source bank, sample rate, normalization, render mapping, formant envelopes and independent reference samples before recording; compare conventional DFT/inverse unchanged, custom matrix branch and calibrated source/filter synthesis with matched loudness, blind listening and measured spectral/time-domain error. Do not infer naturalness from mathematical reversibility. New revision after any protocol change; no mutation of historical results.
0BSD, native MSVC C++20, no outside libraries, STD/CRT/POSIX-free core, offline; all native and physical qualification NOT_TESTED. RELEASE HOLD.
