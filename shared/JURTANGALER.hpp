// SPDX-License-Identifier: 0BSD
#pragma once
#include "COMMON_LAW.hpp"
namespace JURTANGALER {
inline constexpr double PI = 3.14159265358979323846;
inline constexpr double R = 4.253254041760200;
inline constexpr double HISTORICAL_ONE_RADIAN_ARC = R;
inline constexpr int REFERENCE_DEGREE = 73;
inline constexpr double L = R*(REFERENCE_DEGREE*PI/180.0);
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
inline constexpr bool SOLVEABLE=COMMON_LAW::VALIDATOR<(R>0.0),
    (RADIAN>0.0),
    (RADIAN<=FULL),
    (SECTOR>=0.0),
    (SECTOR<=AREA),
    (RESIDUALISING<=TOLERANCE)>::VALID;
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
inline constexpr bool COMPLEMENT_QUALIFIED=COMMON_LAW::VALIDATOR<(COMPLEMENT::RESIDUALISING<=TOLERANCE),
    (COMPLEMENT::RADIUS-RADIUS<=TOLERANCE),
    (RADIUS-COMPLEMENT::RADIUS<=TOLERANCE),
    (COMPLEMENT::AREA-COMPLEMENT::SECTOR<=TOLERANCE),
    (COMPLEMENT::SECTOR-COMPLEMENT::AREA<=TOLERANCE)>::VALID;
static_assert(SOLVEABLE && !GNOME && COMPLEMENT_QUALIFIED);
static_assert(RADIAN+COMPLEMENT::RADIAN-FULL<=TOLERANCE &&
    FULL-RADIAN-COMPLEMENT::RADIAN<=TOLERANCE);
static_assert(ROTATION+COMPLEMENT::ROTATION-1.0<=TOLERANCE &&
    1.0-ROTATION-COMPLEMENT::ROTATION<=TOLERANCE);

// XYQZ/1: four reference-angle reflections, not four disjoint sectors.
namespace XYQZ {
inline constexpr int X = REFERENCE_DEGREE;
inline constexpr int Y = 180-X;
inline constexpr int Q = 180+X;
inline constexpr int Z = 360-X;
inline constexpr int OBSERVED_Z = 289;
inline constexpr int OBSERVED_RESIDUAL = X+OBSERVED_Z-360;
inline constexpr double UNIT = PI/180.0;
inline constexpr double XR = X*UNIT, YR = Y*UNIT;
inline constexpr double QR = Q*UNIT, ZR = Z*UNIT;
// Exact rational degree-to-turn coordinates; no integer division.
inline constexpr int TURN_DENOMINATOR = 360;
inline constexpr int QUADRANT_WIDTH = 90;
inline constexpr int WIDTH[4] = {90,90,90,90};
inline constexpr int BOUNDARY[5] = {0,90,180,270,360};
// Directed rounding of positive rational samples, represented without loss
// of the source. Example 145/2 degrees; floor 72 and ceil 73.
inline constexpr int SAMPLE_NUMERATOR = 145;
inline constexpr int SAMPLE_DENOMINATOR = 2;
inline constexpr int LOWER = SAMPLE_NUMERATOR/SAMPLE_DENOMINATOR;
inline constexpr int UPPER = LOWER+(SAMPLE_NUMERATOR%SAMPLE_DENOMINATOR!=0);
inline constexpr int PAIR_NUMERATOR = 360*SAMPLE_DENOMINATOR-SAMPLE_NUMERATOR;
inline constexpr int PAIR_LOWER = PAIR_NUMERATOR/SAMPLE_DENOMINATOR;
inline constexpr int PAIR_UPPER = PAIR_LOWER+(PAIR_NUMERATOR%SAMPLE_DENOMINATOR!=0);
inline constexpr int ALTERNATING[4] = {UPPER,PAIR_LOWER,LOWER,PAIR_UPPER};
inline constexpr bool QUALIFIED=COMMON_LAW::VALIDATOR<(X+Z==360),
    (Y+Q==360),
    (X+Y==180),
    (Q-X==180),
    (X>0),
    (X<90),
    (Y>90),
    (Y<180),
    (Q>180),
    (Q<270),
    (Z>270),
    (Z<360)>::VALID;
static_assert(QUALIFIED);
static_assert(OBSERVED_RESIDUAL==2);
static_assert(ALTERNATING[0]+ALTERNATING[1]==360);
static_assert(ALTERNATING[2]+ALTERNATING[3]==360);
static_assert(WIDTH[0]+WIDTH[1]+WIDTH[2]+WIDTH[3]==360);
}

// DIGITIZER: angular partition and orthogonal norm are distinct quantities.
namespace RADICAL_JIG {
inline constexpr double RADICAL1=1.0;
inline constexpr double RADICAL2=1.41421356237309504880;
inline constexpr double RADICAL3=1.73205080756887729353;
inline constexpr unsigned AXIS=1, PLANAR=2, SPATIAL=3;
inline constexpr int LOW=0, RIGHT=90, HALF=180, HIGH=360;
inline constexpr double LOW_RAD=0.0, RIGHT_RAD=PI/2.0, HALF_RAD=PI, HIGH_RAD=FULL;
inline constexpr bool QUALIFIED=COMMON_LAW::VALIDATOR<(RADICAL1*RADICAL1==AXIS),
    (RADICAL2*RADICAL2-PLANAR<=TOLERANCE),
    (PLANAR-RADICAL2*RADICAL2<=TOLERANCE),
    (RADICAL3*RADICAL3-SPATIAL<=TOLERANCE),
    (SPATIAL-RADICAL3*RADICAL3<=TOLERANCE)>::VALID;
}
namespace TWOPI {
inline constexpr double TURN=2.0*PI;
// sqrt(4N)=2sqrt(N); not sqrt(2N)=2sqrt(N).
inline constexpr double FACTOR=2.0;
inline constexpr unsigned RADICAND_FACTOR=4;
inline constexpr double ROOT4=FACTOR*RADICAL_JIG::RADICAL1;
inline constexpr double ROOT8=FACTOR*RADICAL_JIG::RADICAL2;
inline constexpr double ROOT16=FACTOR*ROOT4;
inline constexpr bool QUALIFIED=COMMON_LAW::VALIDATOR<(TURN==FULL),
    (FACTOR*FACTOR==RADICAND_FACTOR)>::VALID;
}
namespace DIGITIZER {
template<unsigned Count> requires (Count>0)
struct PARTITION {
    inline static constexpr unsigned N=Count;
    inline static constexpr double DEGREE=360.0/N;
    inline static constexpr double RADIAN=TWOPI::TURN/N;
    inline static constexpr unsigned RADICAND=N;
};
}
namespace POLES {
struct POLE : DIGITIZER::PARTITION<1> { inline static constexpr double RADICAL=RADICAL_JIG::RADICAL1; };
struct DIPOLE : DIGITIZER::PARTITION<2> { inline static constexpr double RADICAL=RADICAL_JIG::RADICAL2; };
struct TRIPOLE : DIGITIZER::PARTITION<3> { inline static constexpr double RADICAL=RADICAL_JIG::RADICAL3; };
struct QUADPOLE : DIGITIZER::PARTITION<4> { inline static constexpr double RADICAL=TWOPI::ROOT4; };
struct OCTOPOLE : DIGITIZER::PARTITION<8> { inline static constexpr double RADICAL=TWOPI::ROOT8; };
struct SEXTENTHPOLE : DIGITIZER::PARTITION<16> { inline static constexpr double RADICAL=TWOPI::ROOT16; };
template<class P>
inline constexpr bool VALID=COMMON_LAW::VALIDATOR<(P::N*P::RADIAN-TWOPI::TURN<=TOLERANCE),
    (TWOPI::TURN-P::N*P::RADIAN<=TOLERANCE),
    (P::RADICAL*P::RADICAL-P::RADICAND<=TOLERANCE),
    (P::RADICAND-P::RADICAL*P::RADICAL<=TOLERANCE)>::VALID;
inline constexpr bool QUALIFIED=COMMON_LAW::VALIDATOR<(VALID<POLE>),
    (VALID<DIPOLE>),
    (VALID<TRIPOLE>),
    (VALID<QUADPOLE>),
    (VALID<OCTOPOLE>),
    (VALID<SEXTENTHPOLE>)>::VALID;
}
namespace WAVELENGTH {
// Uniform phase advance, unwrapped onto a line. Distance units follow Pitch.
// Pitch is a positive rational distance per pole; no physical speed assumed.
template<class P, unsigned PitchNumerator, unsigned PitchDenominator>
requires (PitchNumerator>0 && PitchDenominator>0)
struct LINE {
    inline static constexpr double DX=double(PitchNumerator)/PitchDenominator;
    inline static constexpr double DPHASE=P::RADIAN;
    inline static constexpr double K=DPHASE/DX;
    inline static constexpr bool QUALIFIED=COMMON_LAW::VALIDATOR<(SOLVEABLE),
    (COMPLEMENT_QUALIFIED),
    (XYQZ::QUALIFIED),
    (RADICAL_JIG::QUALIFIED),
    (TWOPI::QUALIFIED),
    (POLES::QUALIFIED),
    (POLES::VALID<P>)>::VALID;
    inline static constexpr double STANDARDIZED_FORM_EXPRESSION=QUALIFIED ? TWOPI::TURN*DX/DPHASE : 0.0;
    inline static constexpr double LAMBDA=STANDARDIZED_FORM_EXPRESSION;
};
// Illustration only: 16 samples, 1/4 length unit between samples.
using EXAMPLE=LINE<POLES::SEXTENTHPOLE,1,4>;
static_assert(EXAMPLE::QUALIFIED);
static_assert(EXAMPLE::LAMBDA-4.0<=TOLERANCE && 4.0-EXAMPLE::LAMBDA<=TOLERANCE);
}
static_assert(RADICAL_JIG::QUALIFIED && TWOPI::QUALIFIED && POLES::QUALIFIED);
}
