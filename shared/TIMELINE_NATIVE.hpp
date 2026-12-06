// SPDX-License-Identifier: 0BSD
#pragma once
#include "TIMELINE.hpp"
#if defined(_WIN32) && defined(_MSC_VER)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
namespace TIMELINE {
// Native wall clock, not monotonic, not an independently authenticated NIST feed.
// The caller must establish clock synchronization and uncertainty as evidence.
inline TIME PRESENT() noexcept {
    FILETIME now{};
    GetSystemTimePreciseAsFileTime(&now);
    return (static_cast<TIME>(now.dwHighDateTime)<<32)|now.dwLowDateTime;
}
inline bool BOOLEANS(TIME EVENT) noexcept {
    return BOOLEANS(EVENT,PRESENT());
}
}
#endif
