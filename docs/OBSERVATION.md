# OBSERVATION C++20

Status: METHOD. RELEASE=HOLD until native validation.

OBSERVATION is an evolving-source validation protocol. It no longer freezes one specimen and replays it.

## Canonical route

SOURCE -> OBSERVE(TEST_OBSERVATION) -> BiDi -> SOURCE -> Pi -> Pi -> next SOURCE -> OBSERVE

Each lap must prove two restoration invariants before it can count:

1. BiDi returns the labeled state to SOURCE.
2. PiPi returns the BiDi-restored state to SOURCE.

The returned PiPi state becomes the next lap's SOURCE. The implementation never resets from a frozen copy.

At the project validation target of 99,999 completed laps, a stable route becomes VALID_OBSERVATION. Any failed BiDi restoration, PiPi restoration, or declared observational invariant becomes INVALID_OBSERVATION immediately. The count 99,999 is a project validation target, not the availability percentage 99.999%.

The model owns its SOURCE type, OBSERVE function, BiDi transform, Pi transform, and equality semantics. OBSERVATION does not infer them.

## Current adapters

BIG_BANG_THEORY, SLOPPY_BIG_BANG, and THE_ORIGINAL_BIG_BANG_MODEL are wired to the new interface. Their present source types do not expose the repository's geometric BiDi/Pi operations, so their adapters are explicit identity transforms. This validates interface plumbing only. It does not claim that an identity transform is the canonical geometric BiDi or PiPi algorithm.

The existing minza_direct_ping_bidi model remains evidence for the repository's geometric BiDi semantics: labeled HEAD/TAIL lanes are swapped and then restored without changing source identifiers. The file named PiPiPiPiPi is a separate hair-atlas model and is not silently repurposed as mathematical PiPi.

## Scientific boundary

TEST_OBSERVATION is the initial observation. VALID_OBSERVATION requires the full evolving-source route. Deterministic stability is not independent experimental replication, causation, a universal natural law, or proof of P=NP.

SCIENTIFIC_METHOD may consume VALID_OBSERVATION together with its separately defined Darwin and Newton witnesses. Failure remains evidence and never becomes policy.

Native MSVC/CTest: NOT_TESTED. The 99,999 constexpr workload may encounter compiler evaluation limits; acceptance is not claimed until observed.
