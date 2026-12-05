// SPDX-License-Identifier: 0BSD
#pragma once

// SOCIOLOGY C++20 exploratory analytical model.
//
// Provenance supplied by the project author:
//   https://i.redd.it/x0jfnakdll5i1.png ("Pretraining loss over time")
//
// IMPORTANT MODEL BOUNDARY:
// WATER, FIRE, EARTH, WIND, HINDI, BIASIZE, COREAO and reverse Thailon are
// project-local analytical names. Cross-provider loss axes, macroeconomic
// quantities, social-platform sampling, H2O geometry and the transformations
// below are not asserted to be commensurable measurements or physical laws.
// Bounded outputs are model scores, not empirical facts, legal findings,
// sociological certifications, or evidence of causation.
//
// This header keeps the numerical kernel dependency-free. Rendering and source
// acquisition stay outside the model so recorded observations/provenance can
// be audited independently of presentation.

namespace SOCIOLOGY {

enum class EpistemicStatus {
    observed,
    derived,
    exploratory,
    needs_review
};

struct Source {
    const char* uri;
    const char* description;
    EpistemicStatus status;
};

inline constexpr Source pretraining_loss_graph{
    "https://i.redd.it/x0jfnakdll5i1.png",
    "Pretraining loss over time; provider datasets/units differ",
    EpistemicStatus::needs_review
};

struct FiveWs {
    const char* who;
    const char* what;
    const char* when;
    const char* weaved;
    const char* wax;
};

inline constexpr FiveWs model_summary{
    "analyst, collaborating system, and cited empirical/platform sources",
    "bounded -50..+50 growth/decline transformation with provenance",
    "author-supplied 2022-2026 analytical timeline",
    "cross-domain couplings are exploratory constructs, not literal laws",
    "finite model outputs are clamped to -50..+50"
};

constexpr double open_abs(double x) noexcept {
    return x < 0.0 ? -x : x;
}

constexpr double open_clamp_50(double x) noexcept {
    return x < -50.0 ? -50.0 : (x > 50.0 ? 50.0 : x);
}

constexpr double open_pow10_int(int exp) noexcept {
    double r = 1.0;
    if (exp >= 0) {
        for (int i = 0; i < exp; ++i) r *= 10.0;
    } else {
        for (int i = 0; i < -exp; ++i) r /= 10.0;
    }
    return r;
}

// Polynomial approximation retained from the surrendered model.
// Accuracy is intentionally not represented as exact 10^x.
constexpr double open_exp10(double x) noexcept {
    const int k = static_cast<int>(x >= 0.0 ? (x + 0.5) : (x - 0.5));
    const double t = (x - static_cast<double>(k)) * 2.302585092994046;
    const double t2 = t * t;
    const double t3 = t2 * t;
    const double t4 = t3 * t;
    return open_pow10_int(k) *
        (1.0 + t + 0.5 * t2 + t3 / 6.0 + t4 / 24.0);
}

constexpr double open_tanh(double x) noexcept {
    const double c = x < -3.0 ? -3.0 : (x > 3.0 ? 3.0 : x);
    const double c2 = c * c;
    return (c * (27.0 + c2)) / (27.0 + 9.0 * c2);
}

// Project-local rule of thumb: 10x ratio per +0.10 loss delta.
// This is a transformation rule, not a universal ML scaling law.
constexpr double formula_loss_ratio_100(
    double loss_t, double loss_t0) noexcept {
    return 100.0 * open_exp10(10.0 * (loss_t - loss_t0));
}

// BIASIZE maps four project-local markers through a bounded quadratic offset.
constexpr double formula_biasize_offset(
    double b1, double b2, double b3, double b4) noexcept {
    const double a = b1 * 10.0;
    const double b = b2 * 10.0;
    const double c = b3 * 10.0;
    const double x = b4 * 10.0;
    return 15.0 * open_tanh((a * x * x + b * x + c) / 50.0);
}

constexpr double formula_earth_gd(
    double water_gd, double fire_gd,
    double cg_delta, double biasize_gd) noexcept {
    const double spread = water_gd - fire_gd;
    const double cg = open_clamp_50(4.0 * cg_delta);
    return open_clamp_50(0.35 * spread + 0.15 * cg + biasize_gd);
}

// 0.6248 is retained as a project-local H2O-inspired coupling coefficient.
// It must not be interpreted as a measured sociological transmission factor.
constexpr double formula_wind_gd(
    double prev_spread_gd, double curr_spread_gd, double dt) noexcept {
    const double safe_dt = dt < 1e-4 ? 1e-4 : dt;
    constexpr double h2o_airgap = 0.6248;
    const double rate =
        ((curr_spread_gd - prev_spread_gd) / safe_dt) * h2o_airgap;
    return open_clamp_50(rate);
}

// HINDI means Human Development Index Including Growth only inside this model.
// It is not the UN Human Development Index and does not describe Hindi people,
// the Hindi language, or any protected class.
constexpr double formula_hindi_gd(
    double wind_gd, double earth_gd,
    double fire_gd, double water_gd, double w) noexcept {
    return open_clamp_50(
        wind_gd - w * (earth_gd + fire_gd - 0.25 * water_gd));
}

// Continuous project-local inversion replacing a binary gate.
constexpr double formula_reverse_thailon_gd(
    double hindi_gd, double water_gd,
    double earth_gd, double friction_0_100) noexcept {
    const double val = -(0.75 * hindi_gd +
        0.25 * (water_gd - earth_gd) +
        0.05 * (friction_0_100 - 50.0));
    return open_clamp_50(val);
}

struct Evaluation {
    double water;
    double fire;
    double earth;
    double wind;
    double hindi;
    double reverse_thailon;
    EpistemicStatus status;
};

constexpr Evaluation evaluate_2026_example() noexcept {
    constexpr double b_off =
        formula_biasize_offset(0.12, 0.08, 0.03, 0.1267);
    constexpr double wind_2026 =
        formula_wind_gd(-14.047, -15.252, 0.05);
    constexpr double earth_2026 =
        formula_earth_gd(-22.705, -7.453, 0.46, b_off);
    constexpr double hindi_2026 =
        formula_hindi_gd(wind_2026, earth_2026, -7.453, -22.705, 0.326);
    constexpr double reverse_2026 =
        formula_reverse_thailon_gd(
            hindi_2026, -22.705, earth_2026, 8.0);
    return {
        -22.705, -7.453, earth_2026, wind_2026,
        hindi_2026, reverse_2026, EpistemicStatus::exploratory
    };
}

namespace validation {
inline constexpr double b_off =
    formula_biasize_offset(0.12, 0.08, 0.03, 0.1267);
inline constexpr double w_2022 =
    open_clamp_50(formula_loss_ratio_100(0.314, 0.314) - 50.0);
inline constexpr double f_2022 =
    open_clamp_50(formula_loss_ratio_100(0.980, 0.980) - 50.0);
inline constexpr double e_2022 =
    formula_earth_gd(w_2022, f_2022, 0.0, b_off);
inline constexpr Evaluation example = evaluate_2026_example();

static_assert(open_abs(-3.0) == 3.0);
static_assert(open_pow10_int(0) == 1.0);
static_assert(open_exp10(0.0) == 1.0);
static_assert(open_tanh(0.0) == 0.0);
static_assert(formula_loss_ratio_100(0.314, 0.314) == 100.0);
static_assert(w_2022 == 50.0);
static_assert(f_2022 == 50.0);
static_assert(e_2022 >= -50.0 && e_2022 <= 50.0);
static_assert(example.water >= -50.0 && example.water <= 50.0);
static_assert(example.fire >= -50.0 && example.fire <= 50.0);
static_assert(example.earth >= -50.0 && example.earth <= 50.0);
static_assert(example.wind >= -50.0 && example.wind <= 50.0);
static_assert(example.hindi >= -50.0 && example.hindi <= 50.0);
static_assert(example.reverse_thailon >= -50.0 &&
              example.reverse_thailon <= 50.0);
}

// The surrendered monolith's loose HTML <eval> renderer is intentionally not
// embedded here: presentation must not become the authority for source data.
// A renderer may serialize Evaluation later without changing canonical values.
}
}
