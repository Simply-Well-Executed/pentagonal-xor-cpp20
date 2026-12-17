# Batch 16C: TORNRADAM / RUSHHOUR / TRAFFICSTAR
SPDX-License-Identifier: 0BSD

Baseline a2aec6171abb8be0c04bbc9a5783cab8d0b47ebd.
One station/direction/protocol/origin per call. Retain every original
revision and witness reference. Bucket identity is start/300+1.
Publication availability must be at or after interval completion and
no later than forecast as_of. Caller supplies complete eligible snapshot;
no automatic retrieval or claims of real-time traffic. Manifest scope
and all measurement values committed before TORNRADAM selection.
RADAM observations feed existing RUSHHOUR forecast; conflict REVIEW
publishes ranking only, forecast_present=false. Empirical min/max
is not a probability interval. Queue uses existing conservation model.
Synthetic 90/120/120 in one slot and 180 in another yields two samples,
mean 150, range 120..180; capacity 100 yields queue 50 from zero prior.
No live source, native qualification, persistence or scheduling mandate.
RELEASE HOLD.
