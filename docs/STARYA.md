# STARYA/1 — trident binding and pentagonal fold

EXPLORATORY; 0BSD; native MSVC and performance qualification HOLD.

![STARYA routing topology](STARYA_TRIDENT.svg)

The two tridents (A/B/C and SUCCESS/HOLD/CANCEL) are distinct domains mapped to left/centrix/right positions for display only. Both flanks use exact five-Boolean XOR parity, not byte-stream encryption. Centrix stage order is XOR → OR → XAND → NORP → PING. XOR and OR are local Boolean proposals; XAND, NORP and PING are supplied explicit nonthrowing policies. Missing policy holds. Preserve all original operands and intermediate stages; parity is not content authentication. HOLD cannot become SUCCESS and CANCEL remains CANCEL. No measured speedup is asserted.

## Geometry standard form

![Pentagonal pyramid folding net](STARYA_FOLD.svg)

A proposed reference module is a right regular pentagonal pyramid with base side s>0 and perpendicular height h>0. Fold five congruent isosceles triangles along the five base edges to the common apex. The illustrations are schematic, not cutting templates. Let a be base apothem, R circumradius, and l slant height.

* a² = s²(5+2√5)/20
* R² = s²(5+√5)/10
* l² = h²+a²
* Base area = 5sa/2
* Total closed surface area = 5s(a+l)/2
* Volume = 5sah/6
* Lateral edge length = √(h²+R²)

Three congruent nonoverlapping modules have three times the volume and surface area if no faces are shared. No unique overall trident radius follows from the logical topology; placement and a chosen center are required. A face-joined solid requires subtracting twice the shared face area. These modules are a proposed geometric realization, not a physical claim about code. STANDARD stores exact squared integer lengths (positive 32-bit bound) for these symbolic radical expressions, not a truncated decimal result.

Source: [STARYA.hpp](../shared/STARYA.hpp). Native tests must be executed before qualification.