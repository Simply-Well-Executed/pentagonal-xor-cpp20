<!--
Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
-->
# R06.P4 HYDRO | independent module | RELEASE HOLD
Core 419b6f4eac44c9de0fbff036aefc1a59e9abc617; authored qualification 84abdda0962d0175aba01ed6fdef0bdd2b5330b8; standalone target 77a2335248b69711714fb0e0ee0779e206a67f42. Only project-local R06 MATH dependency.
P4.01-03: well-mixed control volume V in L, dissolved solute y in kg, capacity in L; nonnegative volumetric inflow/outflow rates and inlet concentration kg/L. V>0, V<=capacity; instantaneous dV/dt=q_in-q_out and dy/dt=q_in*c_in-q_out*y/V in exact signed rational form. At capacity positive volume derivative is rejected (overflow not modeled). Instantaneous rate does not guarantee global future feasibility. No density, viscosity, compressibility or velocity-field inference from solute concentration.
P4.04-05: independently inspected original user-supplied exam image, Ujian Akhir Semester Tahun 2022/2023, Bagian C Q2, the mixing problem previously referenced as Universitas Indonesia calculus provenance. Image file name image(20261225-100229).webp. It states capacity 1000 L, initial 400 L and 48 kg salt, inflow 30 L/min at 1/25 kg/L, outflow 20 L/min, perfectly mixed, target 1/20 kg/L. No full exam scan or third-party code copied to repository.
V=400+10t, 0<=t<=60 min. dy/dt=6/5-20y/(400+10t), y(0)=48. Solving the linear ODE gives y=V/25+5120000/V^2; c=y/V=1/25+(2/25)*(400/V)^3. Alternative concentration-based and mass-based representations both implemented. For target c=1/20, (400/V)^3=1/8, so V=800, t=40, y=40 kg. Strict monotonic decrease of concentration on domain gives unique target time. Solute in=48 kg, out=56 kg at t=40, so 48+48=40+56. At t=60 V=1000, y=1128/25=45.12 kg and solute out=1872/25=74.88 kg; stop or change flow to avoid overflow. 
121 half-minute points authored from 0 to 60 inclusive: compare exact mass oracle, concentration monotonicity, target equality and conservation; include invalid time/volume/overflow and signed derivative checks. NOT_TESTED. This is an exact special-case control-volume solution, not general hydrodynamic numerical integration, Navier-Stokes or a measured system. No conversion from salt content into an EM or acoustic material parameter without separate evidence. 220 km distance and 220 kOhm RC hypothesis remain separate historical records.
0BSD, native Windows MSVC C++20, CRE/CRT/STD/POSIX-free core, aggregate 4 GiB and 4096-byte page requirements. Actual compiler, test, binary import, resource admission and PENCE evidence pending.
    cmake -S labs/BIOFIZZ/FLEC_R06_HYDRO -B out/FLEC_R06_HYDRO -G "Visual Studio 17 2022" -A x64
    cmake --build out/FLEC_R06_HYDRO --config Release
    ctest --test-dir out/FLEC_R06_HYDRO -C Release --output-on-failure
Record actual versions, hashes, exit status, UTC ZULU (+00:00) and independent evidence. No gate advanced.
