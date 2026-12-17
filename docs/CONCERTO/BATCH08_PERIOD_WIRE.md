# Batch 08 supplement: canonical period sidecar
SPDX-License-Identifier: 0BSD

Baseline 7c67d9c50bde12acbcbc2147c8efa3b39aa88418; prior 160-byte
temporal wire already committed and preserved unchanged. This supplement
closes its explicitly documented denomination/rational-phase serialization gap.
352-byte frame: 32-byte outer header, embedded 160-byte temporal frame,
160-byte BITTPARING/ZIPPER period body. Distinct schema 0x4354504552490001.
Denomination body retains kind/source/revision/protocol/span and cycle/day/
second/femtosecond, remaining words zero. Rational body retains domain/source/
revision/protocol/period numerator and denominator/approximation flag, one
reserved zero, then cycle/numerator/denominator each eight LE32 limbs packed
as four U64 words. Exact rational arithmetic; no claim of astronomical accuracy.
Independent outer digest required. Inner digest derived only after outer seal
agreement; not independent inner authentication. Decode recomputes full frame
from canonical elapsed record and period definition, rejects inconsistency
even if re-sealed. Missing seal HOLD, absent timestamp not eligible.
BANKED/BACKCAP accounting uses one 352-byte sidecar per member, including
embedded temporal frame, not a second 160-byte frame. External seal excluded.
Fixture covers four rational domains, compressed residual, all 352 byte
positions single-bit mutation, re-sealed reserved word, revision and capacity.
Source only; no native execution. Activity/travel provenance, Gregorian epoch,
China schedule commitments and actual hierarchy attachment remain open.
RELEASE HOLD.
