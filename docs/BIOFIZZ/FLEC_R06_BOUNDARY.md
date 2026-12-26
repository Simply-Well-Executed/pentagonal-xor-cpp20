<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# R06.P3 BOUNDARY | independent module | RELEASE HOLD
Core da687129e9d6412ea5fd10be6aac20b93a871808; fixtures b7c376b61f4e01867463aff5d2f1bfa96c86dd40; standalone target 5a0a72a5c00fd15de9bd7d8e76f329b58e250875. Uses only project-local R06 MATH. P1/P2 provide eligible real positive impedance and phase-speed inputs; no silent conversion across families.
P3.01/P3.04: for planar homogeneous isotropic lossless media, signed tangential sine relative to interface normal is retained for incidence, reflection and required transmission. Specular reflection preserves tangential sine (normal component reverses); Snell's law sin(theta2)=v2/v1*sin(theta1). Domain |sin(theta1)|<1, positive speed, no negative zero. Required magnitude >1 means no propagating transmitted ray; exactly 1 is critical/grazing transmitted ray; otherwise real propagating direction. No fabricated refracted angle when unavailable; evanescent field, oblique Fresnel coefficients, numeric angle and general coordinate transformations not computed. This is phase-velocity geometry, not a complete field solver.
P3.02/P3.03/P3.05: for normal incidence, lossless real positive impedances Z1,Z2 in same family, reflected electric-field or acoustic-pressure amplitude r=(Z2-Z1)/(Z2+Z1), transmission amplitude t=2*Z2/(Z1+Z2), reflected power R=r^2, transmitted power T=t^2*Z1/Z2. Check R+T=1 in exact arithmetic. Electric field polarization convention fixes tangential sign; pressure amplitude distinct from particle velocity. A transmitted amplitude >1 can coexist with power <=1. No conversion of EM into acoustic energy, no inference of full energy partition at an oblique interface. 
Fixture Z1=1,Z2=3 gives r=1/2,t=3/2,R=1/4,T=3/4; reverse r=-1/2,t=1/2, same powers. Matched impedances R=0,T=1. Speed ratio 2 and incidence sine 1/2 gives critical direction; above critical no propagating transmitted ray. 32 authored normal-incidence combinations with direct integer power oracles plus sign, family, critical and invalid-domain cases. NOT_TESTED.
0BSD/native Windows MSVC C++20/CRE-free/STD-free/POSIX-free core, no CRT math or outside libraries. Actual binary CRT/CRE, independent PENCE, aggregate 4 GiB, 4096-byte pages and native evidence pending. No existing dependency gates changed.
    cmake -S labs/BIOFIZZ/FLEC_R06_BOUNDARY -B out/FLEC_R06_BOUNDARY -G "Visual Studio 17 2022" -A x64
    cmake --build out/FLEC_R06_BOUNDARY --config Release
    ctest --test-dir out/FLEC_R06_BOUNDARY -C Release --output-on-failure
Record actual native tool versions, exit status, hashes and UTC ZULU (+00:00).
