# FLYRUNFLY / ROLLAPONG

STATUS: exploratory idealized mechanics calculator; native qualification HOLD.

[ROLLAPONG](../shared/ROLLAPONG.hpp) depends directly on [POLLYLONG](../shared/POLLYLONG.hpp), which depends on [EXACTTOOLONG / DRYWETLAB](../shared/EXACTTOOLONG.hpp). Research provenance: [KEEPITREEL](KEEPITREEL.md), [ADDITIONALIS PAUL ALLENZ](ADDITIONALIS_PAUL_ALLENZ.md), [P versus NP](P_VS_NP_VERBOSING.md).

## Distinguish / Calculate

The continuous relaxation in KEEPITREEL stops at (1/2,1/2), outside the Boolean domain. This is not exhaustion of mechanical energy. Inertia is resistance to changes in velocity, not a source of energy. An ideal unforced point mass continues at constant velocity.

For positive mass m, velocity vector v, perpendicular distance r from a fixed axis, and angular velocity w:

$$
\mathbf p=m\mathbf v,\quad K=m(\mathbf v\cdot\mathbf v)/2,\quad I=mr^2,\quad K_r=I w^2/2.
$$

The rotational expression describes a point mass about the declared axis, not an arbitrary rigid body. Do not add translational and rotational energies without defining separate degrees of freedom and avoiding double counting.

POLLYLONG evaluates position and differentiates its caller-supplied quadratic trajectory at Q. ROLLAPONG evaluates a snapshot; it does not integrate forces, establish conservation for arbitrary trajectories, or predict flight. Supply consistent units (kg, m, s, rad/s); the current interface does not enforce dimensional types.

## Practise / Verify

Illustrative exact arithmetic: m=2, v=(1,2,2), r=3, w=1/2 gives momentum (2,4,4), translational energy 9, inertia 18, rotational energy 9/4. With zero velocity, translational energy is zero while inertia remains 18. Negative radius and nonpositive mass are rejected. These values are hand-derived, not native execution results.

## Reconcile / Stop

For a solver, a caller-declared finite operation budget B is a computational resource, not joules. Each charged transition reduces B by at least one; exhausting it returns HOLD, not UNSAT. An exact Boolean assignment certifies SAT; a sound contradiction or complete search certifies UNSAT. No inertia analogy authorizes crossing domain boundaries, inventing an energy source, or asserting polynomial-time general SAT.

DRY: evaluate symbolic or rational fixtures. WET: compare independently supplied numerical fixtures; no physical experimentation implied. No aircraft dynamics, hardware design, perpetual motion, or empirical validation is provided. Follow the existing [SURRENDER boundary](../docs/SURRENDER_SAFETY.md).

Native MSVC, CTest registration and independent regression remain pending. No existing source is replaced.
