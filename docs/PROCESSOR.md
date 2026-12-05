<!-- SPDX-License-Identifier: 0BSD -->
# PROCESSOR C++20

EXPLORATORY / METHOD, 2026-12-05. User names the CLOCK / TICK / COREAO /
AIRGAP / TOCK abstraction PROCESSOR. This is a software measurement and
audit envelope, not an instruction-set emulator, hardware design or
assertion that all processors are synchronous.

## QUADITIONARY research topology

| ID | Project lane / actual kind | Source | Contribution |
|---|---|---|---|
| 201 | PRIMARY / original research | [Mytkowicz, Diwan, Hauswirth, Sweeney, Producing Wrong Data Without Doing Anything Obviously Wrong! ASPLOS 2009](https://doi.org/10.1145/1508244.1508275); [authors' abstract](https://sape.inf.usi.ch/publications/asplos09.html) | Experimental setup can bias performance conclusions; control or vary relevant setup factors. |
| 202 | SECONDARY / encyclopedia, conventionally tertiary | [Wikipedia: Central processing unit](https://en.wikipedia.org/wiki/Central_processing_unit) | Clock synchronization and instruction execution are distinct architectural concepts. |
| 203 | TERTIARY_I / technical blog | [Raymond Chen, How accurate are the various Windows time-querying functions? (2017)](https://devblogs.microsoft.com/oldnewthing/20170921-00/?p=97057) | Performance counter and its frequency serve different roles; timing has costs. |
| 204 | TERTIARY_II / technical blog | [Daniel Lemire, Microbenchmarking calls for idealized conditions (2018)](https://lemire.me/blog/2018/01/16/microbenchmarking-calls-for-idealized-conditions/) | Controlled conditions improve interpretability; noise and workload context limit inference. |

All four references are distinct; they are not four independent comparable
trials. Primary abstract and blog text inspected; Google Scholar query
attempted but inaccessible. Qualitative synthesis, no pooled effect size.
No external code or article text copied. Source IDs belong to this model's
research namespace. Research review checks structure, not authentication.

## Model contract

CLOCK supplies a declared monotonic counter domain and frequency.
TICK and TOCK preserve two observations from the same run. COREAO delegates
to the existing read-only scalar audit; AIRGAP preserves separate records
and does not establish physical isolation. YING references upstream
telemetry and YIN retains the supplied trace. Existing BENCHMARK/MEASURE
remain authoritative for exact elapsed fraction and COREAO calculation.

PROCESSOR retains raw INPUT, execution mode, worker count, workload,
environment and protocol IDs, comparison witness and research topology.
The caller supplies independently reviewed equality and comparison IDs;
the wrapper does not authenticate the review or compare arbitrary output
bytes. Distinct baseline and candidate IDs are required. Both single and
parallel workers use the same contract. Mode is metadata, not proof of
thread count or affinity. Research contradiction conflicts; incomplete
research, invalid metadata, failed audit or output inequality hold.

Topology is a conceptual envelope, not evidence of execution order.
A real harness captures TICK, runs the workload, captures TOCK, and submits
the receipt. INSPECT recomputes COREAO after collection; it does not imply
audit time is included. Same counter domain/frequency/run and positive
interval required by existing MEASURE. Elapsed seconds are exact rational
counter difference / counter frequency, not CPU clock cycles.
For performance comparison freeze workload, compiler/build, machine,
frequency policy, timing scope and protocol; retain repetitions and
uncertainty. Distinguish requested workers from observed hardware activity.
Native timing reference: [Microsoft QPC documentation](https://learn.microsoft.com/en-us/windows/win32/api/profileapi/nf-profileapi-queryperformancecounter).
Native clock adapter, actual threads and benchmark campaign not implemented.
PASS is structural receipt admission, not release authorization.

Original 0BSD STD-free C++20. Native MSVC/CTest NOT_TESTED.
