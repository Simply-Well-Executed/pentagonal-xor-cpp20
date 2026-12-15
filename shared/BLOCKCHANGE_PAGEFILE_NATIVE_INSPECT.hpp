// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_PAGEFILE_NATIVE.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::NATIVE {
// Read-only observation of the first-write protocol. No write admission.
struct INSPECTION {
 SCAN state=SCAN::HOLD;
 U extent{},reserved{},verified{};
};
INSPECTION inspect_first(const wchar_t* directory,INVENTORY& inventory) noexcept;
}
