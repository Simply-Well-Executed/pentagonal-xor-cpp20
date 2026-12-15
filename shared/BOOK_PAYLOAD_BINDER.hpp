// SPDX-License-Identifier: 0BSD
#pragma once
#include "BOOK_PAYLOAD_WIRE.hpp"
namespace GLONASS::BOOK::PAYLOAD {
// BINDER is the current designation; WIRE remains a compatibility namespace.
// Identical bytes, schema identifier, functions and types. No migration needed.
namespace BINDER = WIRE;
}
