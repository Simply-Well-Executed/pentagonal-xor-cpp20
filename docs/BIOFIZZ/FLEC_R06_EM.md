<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# R06.P1 EM | independent module | RELEASE HOLD
Starting R06 checkpoint fd56892737db2d24073d2e96d3cc5418562c4c27 (PR #454, open draft, 2026-12-25T10:35:16+00:00). Shared MATH a1a87c6dd5fbe74e1da31e5b61523860e28a2862; EM core a1fd5a4e6059678d1ec91ddfd1cc8c3a675e92af; authored fixture 34e2584cc6f377ab85657ae9f6c227bda35b3b1e; standalone target b3ab2f0c4f2c7c9ecd7373bf88ea36a4dee5039c. No prior protocol modified.
P1.01 typed absolute permittivity (pF/m), permeability (nH/m), conductivity (nS/m), material ID/revision. Positive integer homogeneous isotropic passive model; eps/mu <=10^6, sigma<=10^9, product eps*mu>=11127 (restricts speed grid), f=1..10^9 Hz. Inputs are exact model parameters, not calibrated constants.
P1.02-03 lossless only: v^2 in (km/s)^2 = 10^15/(eps*mu), Z^2 in ohm^2 =1000*mu/eps; wavelength=v/f. Analytically certified outward rational grid enclosures (1 m/s and 0.001 ohm). Separate vacuum fixture exact c=299792458 m/s, no invented exact vacuum impedance. Conductive inputs explicitly rejected by lossless solver.
P1.04 loss tangent sigma/(2*pi*f*epsilon) with rational pi bracket 3.141592 < pi < 3.141593. For passive homogeneous medium alpha <= (sigma/2)*sqrt(mu/epsilon), from sqrt(1+t^2)-1 <= t^2/2 with t=loss tangent. Alpha lower bound 0; transmitted bulk power fraction exp(-2*alpha*L) bounded by max(0,1-2*alpha_hi*L)..1. For separately supplied exact alpha, sharper upper 1/(1+2*alpha*L). No full lossy complex impedance, phase speed, scattering or material measurement. Conservative bounds can be wide; zero lower bound is not proof of total attenuation.
P1.05 shared MATH provides checked reduced U64 rational operations, exact Euclidean comparison and square-root grid enclosure by comparing rational squares. Intermediate representability may reject valid physical inputs; no truncation, no fabricated exactness. No external library. Bounds are analytical, not native qualified. 
Fixture eps=1000,mu=100,sigma=0: v=100000000 m/s, Z=10 ohm, at 1 MHz wavelength=100 m. At sigma=10^9 nS/m, alpha<=5 Np/m; at 0.01m bulk power fraction >=9/10. 32 authored parameter combinations plus vacuum, overflow and domain checks; NOT_TESTED. Native MSVC/CMake/CTest 3.30.0 and PowerShell 7.7.0, CRE/CRT/STD/POSIX-free core, 0BSD, 4 GiB aggregate/4096-byte pages, independent PENCE and physical calibration pending. No dependency gate advanced.
    cmake -S labs/BIOFIZZ/FLEC_R06_EM -B out/FLEC_R06_EM -G "Visual Studio 17 2022" -A x64
    cmake --build out/FLEC_R06_EM --config Release
    ctest --test-dir out/FLEC_R06_EM -C Release --output-on-failure
Preserve independently recorded source/binary hashes, tool versions, actual exit status and UTC ZULU (+00:00). No native execution or physical measurement performed.
