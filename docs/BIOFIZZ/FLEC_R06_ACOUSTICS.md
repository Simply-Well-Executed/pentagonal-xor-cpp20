<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# R06.P2 ACOUSTICS | independent module | RELEASE HOLD
Core c81a3a9aa390b95cce2d1f67940fb0c25d669e67, qualification e1ca1ce2bb2d93b12ec3d701c7495c0dc1d83914, isolated target ece17382b7715ac820041086bbc7632514fb2499. Only dependency is project-local R06 MATH.
P2.01-02: typed material ID/revision, AIR/WATER/OTHER_FLUID, density in g/m^3 (converted to kg/m^3), bulk modulus in Pa, compressibility 1/K in Pa^-1. Inputs are model parameters, not measured air/water properties; temperature, pressure, salinity, viscosity and dispersive behavior are not inferred from medium label.
P2.03: v=sqrt(K/rho) with analytically certified outward 0.001 m/s grid bounds, wavelength v/f. Density 1..10^7 g/m^3, K=1..10^10 Pa, f=1..10^6 Hz, v grid limited to 10^6 m/s; reject unrepresentable or out-of-grid states.
P2.04-05: for linear small-signal plane progressive waves in homogeneous lossless fluid, Z=rho*v and time-averaged intensity I=p_rms^2/Z. RMS pressure in Pa (nonnegative <=100000, representable rational) is distinct from static pressure or peak pressure. This bound is arithmetic admission, not a proof of linearity. No acoustic amplitude inferred from an RF field. Pressure-driven intensity uses outward inverse-impedance bounds; no viscosity, acoustic absorption, reflection or scattering calculated here. 
Synthetic exact fixture air rho=1 kg/m^3,K=117649 Pa gives v=343 m/s and Z=343 Pa*s/m. Water rho=1000,K=2250000000 Pa gives v=1500 m/s, Z=1500000 Pa*s/m; at 1 kHz lambda=1.5 m and p_rms=1500 Pa gives I=1.5 W/m^2. These are synthetic values, not environment-independent physical constants. Fractional fixture rho=1.2,K=141180 gives sqrt(117650) between 343.001 and 343.002 m/s. 32 authored combinations plus invalid-domain and fractional-enclosure checks. Static assertions and native tests NOT_TESTED. 
0BSD; native Windows MSVC C++20; CRE/CRT/STD/POSIX-free core; no external dependencies, heap, network or hardware. Actual import/aggregate 4 GiB/4096-byte page/PENCE/physical calibration audits remain pending. No dependency or release gate advanced.
    cmake -S labs/BIOFIZZ/FLEC_R06_ACOUSTICS -B out/FLEC_R06_ACOUSTICS -G "Visual Studio 17 2022" -A x64
    cmake --build out/FLEC_R06_ACOUSTICS --config Release
    ctest --test-dir out/FLEC_R06_ACOUSTICS -C Release --output-on-failure
Record actual versions, exit status, hashes, independent witnesses and UTC ZULU (+00:00); never invent receipts.
