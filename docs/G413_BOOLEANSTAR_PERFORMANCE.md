# G413 BOOLEANSTAR native performance experiment

SPDX-License-Identifier: 0BSD

Status: BENCHMARK_SOURCE_COMMITTED; NATIVE_MEASUREMENT_PENDING; RELEASE=HOLD.

Baseline 5e1fffe341a870be3ce2702089c6f396fb397f0a. Benchmark source 54c9db9c471a41efd5cf5b525a1fad017521407b; CMake integration 306f16abfa5632b1b55556ad09b900898d46b6ed.

Compare SHA256 64-word reference vs 16-word circular candidate and SHA512 80-word reference vs 16-word circular candidate. Source-level schedule storage savings 192 B (75%) and 512 B (80%), respectively. These are not measured frame sizes. The SHA512 reference shares stream infrastructure and standard parameters. SHA256 reference remains untouched. No cross-algorithm security equivalence or reversible hash claim.

## Frozen experiment protocol B413-PERF-01

Native Windows MSVC C++20, CMake exactly 3.30.0, /O2 /W4 /permissive-, no explicit interprocedural optimization, Release configuration required for comparative admission. Opt-in SWE_FRESH_GITBLOB_QUALIFICATION and SWE_BOOLEANSTAR_BENCHMARK; target BOOLEANSTAR_PERFORMANCE. CTest booleanstar_sha_performance serial, timeout 300 s. No network or shell script added. No performance threshold used as a correctness gate.

Four byte lengths 64,128,4096,65536, both algorithms. Input byte i=(37*i+11) mod 256, byte zero overwritten with j=0..63 for each timed hash. Precheck all 64 messages against the paired reference, warm up one batch per implementation, then nine paired observations per algorithm/length. Pair order alternates, reference first at even indices. Each batch hashes 64 messages and folds digest bytes into a volatile witness; timing includes creation, update, finalization and folding. QPC elapsed ticks and QPC frequency retained without rounding. Final batch digest checked after each pair; not an assertion of each timed hash. No warm-cache/cold-cache or CPU-affinity claim. 72 pairs, 144 timed batches, 9216 timed hashes, 512 precheck pairs, 16 warm-up batches. No source mutation during experiment. Any protocol change requires new ID; retain previous observations.

Receipts: BOOLEANSTAR|QPC|frequency|repetitions|samples|MSC_VER|pointer_bits; BOOLEANSTAR|PAIR|algorithm|bytes|pair_index|order|reference_ticks|candidate_ticks; BOOLEANSTAR|BENCHMARK|COMPLETE|72|WITNESS|value. Require process exit zero, exact unique 72 pairs, complete marker, positive ticks and frequency, valid lengths/order, no missing records. For each group report all nine paired ratios reference_ticks/candidate_ticks, median, minimum, maximum, and median per-implementation ticks. Speedup above 1 favors candidate. Throughput bytes/s = length*64*frequency/ticks; use exact rational accounting, no integer truncation. Report order strata separately as a bias diagnostic (5 vs 4 pairs), not independent experiments. Do not pool different algorithms or sizes. Measure on same machine/session, record CPU/architecture, OS, compiler full version, SDK, CMake, generator, configuration, build flags, binary digest, source HEAD, power/thermal/load context, and timing receipts. QPC elapsed time is not CPU cycles. No overhead subtraction or outlier deletion. Repeat separately for different hardware or configuration. No claims of significance or guaranteed optimization.

Native build and runtime not observed; actual timing, machine code/stack/PE imports/CRT independence remain pending. Existing interrupted BiDi CMake integration remains outside this experiment. No production JSTAR selection changed. No manual workflow trigger or historical source write.
