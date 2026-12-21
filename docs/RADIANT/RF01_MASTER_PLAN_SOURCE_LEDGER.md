<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS RADIANT / RF_SOLIDSTAR / RF.01 ORIGIN
RELEASE HOLD. Supplemental program; no V01 substitution. Custody checkpoint 2026-12-21T04:47:33+00:00 (parent commit timestamp, not execution timestamp).
Parent 12d7e0b7a848f6d875143a2445c12040381f7853; SC01 ancestor fa85abf32cf307b5ed2c14762fd67108b95f05a1; GitHub compare ahead 3 behind 0, 87 additions, zero deletions; actual PR453 head matched parent before authoring. Base main 9c992c09325ddab8a4c0e1d5bc79857b27cc10c5. V01 initial review 14/20, accepted 0/20; .15 partial, .15–.20 outstanding. Preserve FANON.08 authoritative queue and all frozen references.
## Verbatim discovery
2 phases + 1 crown + 3 transitions + 3 arcing deltas + 2 sigmoids, corresponding to east-west and north-south directional organization.
EXPLORATORY: 11 named elements, not necessarily independent states or dimensions. No verified hardware or electromagnetic equivalence. pZ reverse XY unfold and forward XX fold remain exploratory; no removal of authentication. Candidate RF_SOLIDSTAR is an offline deterministic state machine, with explicit versioned inputs, outputs, event order, transition guards, finite storage and independent oracle; phase/crown/arc/sigmoid semantics pending review. RF directional phases are distinct from SIDECHANNEL logical triphase.
## Source ledger (read at parent; blob identifiers)
docs/SILVERLINE/FANON_SC01_SIDECHANNEL.md 5a6249ba842ed40aaac2ee4bad3fedad335edad5
shared/GLONASS_SIDECHANNEL.hpp ed5117478b9ff80fc986419ededa926d68e8c3a9
docs/SILVERLINE/FANON_08_PRECISION_VALIDATION_QUEUE.md dce64a49135fc8bd6cc7e5379099dadd82886bb1
shared/GLONASS_UNICORN_HERTZMARK.hpp 6ab05f6bdb0dbfdbeb31cdcaeca1be47b619afce
shared/GLONASS_UNICORN_ZRF_INTERPOLATION.hpp 446a71fee40c0b91f614a7f091bab229ffa3dedc
docs/SILVERLINE/FANON_04_BOOLEANSTAR_CONTRADICTIONS.md 62a508375af9354336a6ea8735b10ab2a3008805
Topology Pages previously reopened: root page_6b051824be18819194b35dc3da616147 rev1; design page_e9a1709d6fcc819199fb9b3c464be162 rev12; tracker page_1afd78f0e40c81918d0de8f276973e47 rev41. No topology change. BUILD_NINE area 3600, V11 E19 F9, boundary 9/interior 10, Euler 1, boundary-of-boundary zero; AC hinge x=120/13 y=80/13 z²=46800/169; AD 67600 and CD 152100 separate, AC 219700. XDR/RDX 48 inverse identities, 54-byte permutation separate.
## Physical references and boundaries
Analog Devices, Basics of Band-Limited Sampling and Aliasing: https://www.analog.com/en/resources/technical-articles/basics-of-bandlimited-sampling-and-aliasing.html (sampling assumptions, bandpass exceptions; RF11/12).
Analog Devices, Basics of Designing a Digital Radio Receiver: https://www.analog.com/en/resources/technical-articles/basics-designing-digital-radio-receiver.html (mixing, sampling and receiver architecture; RF10/13).
ITU-T G.694.1 (10/2020), https://www.itu.int/rec/T-REC-G.694.1-202010-I (optical DWDM spectral grid; RF16; full normative conformance review pending).
Physical baseline to independently qualify: f=1/T; omega=2*pi*f; wavelength=phase_velocity/f (medium dependent); s(t)=A*cos(omega*t+phi); I*cos(omega*t)-Q_RF*sin(omega*t); sampling strictly above twice highest frequency for real lowpass bandlimited reconstruction with practical guard bands; polarization describes electric-field evolution, not coordinate labels. Propagation needs medium/boundary conditions and Maxwell equations; no quadratic alone establishes electromagnetic or quantum dynamics. A quadratic phase in radians has instantaneous frequency (2*A*t+B)/(2*pi) Hz when t is seconds; generic ARRAY_ABC is not necessarily phase. Further authoritative wave/polarization/filter/modulation references and independent numerical oracles required before qualification.
## Integration contracts
Reuse MINZA–NINZA–PING, ALLISEE, FEARYAMID, BooleanSTAR, NOVETRAINBONED, DECASTAR, ZED, HERTZMARK, REEL_TIME, CRITTER_WINDOW, SIDECHANNEL, MAINCHANNEL, Q_CONCURRENCE, ARRAY_ABC, CALCI, MEMORYGON, FOUNDATION, OCTAPLEX, ZRF, SMURF, pCMR, THAIZARKEEPERS, SILVERHAND, PRECISION. Names are requested integration targets; full symbol/blob inventory pending. P/YANG proposal; Q_TIMING/YIN concurrence; ZED/CORE reconciliation; Q_RF quadrature and Q_YIN five-bit register distinct. Preserve SC01 SYN_ACK/MAIN/SYN equal thirds, MAIN agreement before SIDECHANNEL, FRESH -> CLEAN only on verified candidate and MAIN authoritative publication separately. Reuse checked F_i(t)=A_i*t²+B_i*t+C_i, Horner and unchanged output on overflow. Existing authentication remains required. No live transmission or device control.
## Master lots (all requested, RF01 documentation authored, no tests executed)
| Lot | Scope | Dependency / acceptance |
| --- | --- | --- |
| RF.01 ORIGIN | custody and discovery | exact-head readback, verbatim witness, classification |
| RF.02 CALCI | checked units/arithmetic | .01; independent rational oracle, overflow |
| RF.03 COMPASS | EW/NS axes | .02; explicit orientation, inverse and role tests |
| RF.04 CROWN | coordination | .03; exhaustive legal/illegal event map |
| RF.05 SOLIDSTAR | state machine | .04; deterministic trace, no mutation on reject |
| RF.06 ARCSTAR | phase deltas | .02,.05; wrap, signed deltas, phase continuity |
| RF.07 SIGMOIDSTAR | transition curves | .05; bounds, monotonicity only for approved function |
| RF.08 BOOLEANSTAR | evidence adapter | .05; observed bits, no default-true authority |
| RF.09 HERTZMARK | rate adapter | .02; exact accumulator, drift/overflow; scheduler rate not RF carrier |
| RF.10 QUADRATURE | I/Q | .06,.09; sign convention, orthogonality and roundtrip |
| RF.11 SPECTRUM | sampled spectrum | .10; independent DFT oracle and alias fixtures |
| RF.12 FILTERSTAR | filtering | .11; impulse, response, stability, quantization |
| RF.13 MODULATION | AM/FM/PM | .10,.12; known waveforms and demodulation error |
| RF.14 MULTIPLEX | channel separation | .13; occupancy, separation, overlap rejection |
| RF.15 SIDECHANNEL | logical concurrence | .08,.09,.14; SC01 regression, replay and missed windows |
| RF.16 DWDM | optical grid model | .14; G.694.1 versioned grid and slot checks |
| RF.17 PENTIBIT | frame/auth | .15; existing authentication, corruption and replay |
| RF.18 MEMORYGON | storage | .17; FOUNDATION cap, exclusive ownership and lifetime |
| RF.19 OCTAPLEX | parallel execution | .18; bounded workers and independent resource accounting |
| RF.20 SMURF | comparison | .19; ZRF independent oracle, no inferred hardware speed |
| RF.21 pCMR | recovery | .18,.20; THAIZARKEEPERS interruption/redo/undo |
| RF.22 SILVERHAND | custody | .21; source/blob/fixture receipts and independent audit |
| RF.23 NATIVE | Windows qualification | .22; exact-head MSVC/CTest, measured hardware only |
| RF.24 PRECISION | integrated acceptance | .23 and explicit V01 dispositions; no automatic release |
## RF.01 acceptance and handoff
Authored documentation only; no C++ source or fixtures executed. Next RF.02: inspect CALCI and existing exact arithmetic, define units and checked representation with independent fixtures. Preserve native Windows MSVC-only C++20, STD-free core, 0BSD, offline, no prohibited toolchains, 4096-byte logical pages, aggregate 4294967296-byte runtime cap, 34359738368-byte logical capacity (not allocated RAM), frozen custody. No main, existing source, workflow, CMake, historical fixture or authentication modification. Each future lot records exact head, source blobs, versioned oracle, inputs, expected/actual, UTC +00:00 timestamp, exit codes, compiler and independent witness; authored != executed != accepted. Full license/attribution reconciliation, native and all mandatory acceptance gates remain OPEN. PENTAPI 1 READ STATUS / 2 READ ERRORS / 3 READ EVIDENCE / 4 CONTINUE NEXT LOT.
