// SPDX-License-Identifier: 0BSD
#pragma once
#include "OPTIMAL_TIMELINE.hpp"
// Canonical public designation; preserve the original implementation and API.
namespace DAVINCI::OPTIMAL {
namespace THAIZARKEEPERS = TIMELINE;
}
static_assert(DAVINCI::OPTIMAL::THAIZARKEEPERS::FS_PER_SECOND==1000000000000000ULL);
static_assert(DAVINCI::OPTIMAL::THAIZARKEEPERS::SNAPSHOT{}.IsPaused);
static_assert(DAVINCI::OPTIMAL::THAIZARKEEPERS::SNAPSHOT{}.AlwaysSave);
