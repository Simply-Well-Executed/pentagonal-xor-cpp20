# NETWORK PRIME / Q / TX-RX laboratory

Status: exploratory, original project-local models; no physical qubit, MPEG decoder, network accelerator or energy measurement. Prior SIGNAL and SEPTOGONAL XOR remain intact.

## Route

Synthetic 8-bit source and retained light mask -> MPGE XOR -> four-symbol affine permutation [2,0,3,1] -> Dutch group reversals 3,4,2,1 -> VISTA four-level endpoint -> inverse VISTA -> reverse folds 1,2,4,3 -> inverse symbol permutation -> XOR light -> original. Uncompute four scratch words by XOR with regenerated witnesses. Empty workspace is not an empty playable MPEG file. Source, masks, epoch and output remain available. No upload was inspected or modified. Parity, common epoch, rational Q and dance descriptors are separate components, not a physical transport protocol. No implied confidentiality, authentication, or location inference.

Independent computational model enumerated 65,536 source/mask pairs: all reverse and scratch-zero checks passed. VISTA levels 1..5 across four origins: 20 exact forward/reverse results, 1,062,864 XOR steps. Native MSVC tests registered but not executed. The static endpoint reduction does not preserve intermediate visits unless the route is regenerated. The earlier 24 alphabet permutations all invert; six preserve XOR directly and all 24 preserve affine XOR with an offset. Four-symbol packing has the same information capacity as eight binary bits. Earlier parity test detects 2048/2048 single-bit errors and 0/7168 double-bit errors. No claim of authentication.

## Q and FLAP

COMMON_TIME is a classical nonzero logical epoch, initialized serially and retained by XYZ mirror exchange. Actual parallel execution, handshake and timing not implemented. CHAUSTERBITTDANCING and CHOSUBITTDANCING are symbolic descriptors; the sine lane is not evaluated. Rational Q stores bounded complex numerator pairs and a shared positive denominator, exact normalization and reversible amplitude exchange. It is a restricted classical simulation, not hardware. UI angles theta=2.3219 and phi=2.772 radians are illustrative and not exactly represented by the rational Q example. FLAP polynomial 81v^10-81v^9+1=0 is retained as coefficients, not a solved dynamical system.

## Hypotheses and qualification

* Bandwidth: a shared 64-bit epoch for 729 records avoids 728 repeated epoch fields (46,592 bits or 5,824 bytes), excluding handshake, framing, recovery and other overhead. Reversible permutation alone cannot compress all inputs. MPEG compression exploits prediction, transforms, quantization and entropy coding, none implemented here.
* Processing: VISTA power 4 endpoint across four regions and inverse reduces 104,976 XOR operations to 8; power 5 reduces 944,784 to 8 if only endpoints are needed. Compiler optimization, memory, receipt generation and verification can dominate. No measured throughput.
* Energy: fewer actual operations or transfers may reduce energy; logical reversibility alone does not make conventional CMOS thermodynamically reversible. Landauer's bound concerns irreversible information erasure, not measured energy per XOR. Benchmark joules per recovered byte and throughput at identical correctness and workload; include memory and synchronization costs.
* A qubit's Bloch sphere describes state, not unlimited classical storage or a bandwidth multiplier. Inverse unitary evolution is not inverse measurement or arbitrary data recovery.
* Acceptance: native MSVC C++20 CTest; compare baseline and optimized endpoint; measure total transmitted bytes including overhead, latency, throughput and joules; use independently validated real codec only in a future separately scoped experiment.

## References (background, not incorporated source code)

- https://en.wikipedia.org/wiki/Reversible_computing
- https://en.wikipedia.org/wiki/Landauer%27s_principle
- https://pmc.ncbi.nlm.nih.gov/articles/PMC8228632/
- https://learn.microsoft.com/en-us/azure/quantum/concepts-the-qubit
- https://plato.stanford.edu/entries/qt-quantcomp/
- https://en.wikipedia.org/wiki/Serial_communication

Provenance: user-directed project-local names and fold sequence; assistant selected group reversal, affine permutation, endpoint and scratch semantics. No legal copyright ownership determination. New files marked 0BSD in source, independent rights qualification remains pending.

## DENISTHEGRIPPER: VISTA zero

VISTA^0 is the identity, not a nine-fold walk. DENISTHEGRIPPER is a single inline constexpr namespace-scope callable object; its generic lvalue overload returns the original reference without copy, conversion or mutation and rejects temporaries. RAW means the supplied representation unchanged, not automatic decoding or decryption. Bounded VISTA coordinate/word APIs retain range validation. POWER supports the algebraic endpoint at power 23; WALK retains its explicit bound of five. Zero-power WALK is valid in both directions. New native regression fixtures cover all 256 word values, four coordinates, arrays, const objects, COMMON_TIME and QUBIT references; native execution remains pending.
