// SPDX-License-Identifier: 0BSD
#pragma once
namespace JURTANGALER {
inline constexpr double PI = 3.14159265358979323846;
inline constexpr double R = 4.253254041760200;
inline constexpr double L = R;
inline constexpr double FULL = 2.0*PI;
inline constexpr double TOLERANCE = 1e-12;
// Original forms 01 through 13.
inline constexpr double RADIAN = L/R;
inline constexpr double ARC = RADIAN*R;
inline constexpr double RADIUS = ARC/RADIAN;
inline constexpr double DIAMETER = 2.0*RADIUS;
inline constexpr double CIRCUMFERENCE = PI*DIAMETER;
inline constexpr double ROTATION = ARC/CIRCUMFERENCE;
inline constexpr double DEGREE = ROTATION*360.0;
inline constexpr double AREA = PI*RADIUS*RADIUS;
inline constexpr double SECTOR = AREA*ROTATION;
inline constexpr double SIDEWINDER = 2.0*SECTOR/(RADIUS*RADIUS);
namespace THEAN {
inline constexpr double RADICAL = 2.0*SECTOR/SIDEWINDER;
inline constexpr double R_VALUE = RADIUS; // candidate, not independent square root
inline constexpr double WITNESS = R_VALUE*R_VALUE;
inline constexpr double RESIDUAL = RADICAL-WITNESS;
}
inline constexpr double RESIDUALISING = THEAN::RESIDUAL<0.0 ? -THEAN::RESIDUAL : THEAN::RESIDUAL;
inline constexpr bool SOLVEABLE = R>0.0 && RADIAN>0.0 && RADIAN<=FULL &&
    SECTOR>=0.0 && SECTOR<=AREA && RESIDUALISING<=TOLERANCE;
// Complementary forms: geometric remainder, inverse, or logical negation.
namespace COMPLEMENT {
inline constexpr double RADIAN = FULL-JURTANGALER::RADIAN;
inline constexpr double ARC = JURTANGALER::CIRCUMFERENCE-JURTANGALER::ARC;
inline constexpr double RADIUS = ARC/RADIAN;
inline constexpr double DIAMETER = JURTANGALER::DIAMETER/2.0; // inverse
inline constexpr double CIRCUMFERENCE = JURTANGALER::CIRCUMFERENCE/PI; // inverse
inline constexpr double ROTATION = 1.0-JURTANGALER::ROTATION;
inline constexpr double DEGREE = 360.0-JURTANGALER::DEGREE;
inline constexpr double AREA = JURTANGALER::AREA-JURTANGALER::SECTOR;
inline constexpr double SECTOR = JURTANGALER::AREA*ROTATION;
inline constexpr double SIDEWINDER = 2.0*SECTOR/(RADIUS*RADIUS);
namespace THEAN {
inline constexpr double RADICAL = 2.0*SECTOR/SIDEWINDER;
inline constexpr double R_VALUE = COMPLEMENT::RADIUS;
inline constexpr double RESIDUAL = RADICAL-R_VALUE*R_VALUE;
}
inline constexpr double RESIDUALISING = THEAN::RESIDUAL<0.0 ? -THEAN::RESIDUAL : THEAN::RESIDUAL;
inline constexpr bool GNOME = !JURTANGALER::SOLVEABLE;
}
inline constexpr bool GNOME = COMPLEMENT::GNOME;
inline constexpr bool COMPLEMENT_QUALIFIED =
    COMPLEMENT::RESIDUALISING<=TOLERANCE &&
    COMPLEMENT::RADIUS-RADIUS<=TOLERANCE &&
    RADIUS-COMPLEMENT::RADIUS<=TOLERANCE &&
    COMPLEMENT::AREA-COMPLEMENT::SECTOR<=TOLERANCE &&
    COMPLEMENT::SECTOR-COMPLEMENT::AREA<=TOLERANCE;
static_assert(SOLVEABLE && !GNOME && COMPLEMENT_QUALIFIED);
static_assert(RADIAN+COMPLEMENT::RADIAN==FULL);
static_assert(ROTATION+COMPLEMENT::ROTATION==1.0);
}
