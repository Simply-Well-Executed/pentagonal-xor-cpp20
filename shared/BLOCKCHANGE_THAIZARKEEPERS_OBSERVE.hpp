// SPDX-License-Identifier: 0BSD
#pragma once
#include "BLOCKCHANGE_THAIZARKEEPERS.hpp"
#include "BLOCKCHANGE_QJECTS.hpp"
namespace GLONASS::BLOCKCHANGE::PAGEFILE::PERSISTENCE {
struct OBSERVATION {
 RECEIPT receipt{};
 ACCOUNTING::LEDGER ledger{};
 STATUS qualification=STATUS::HOLD;
};
// Source/revision/time are caller-declared coordinates, not authenticated
// by journal contents. Only counts and content outcomes come from inspection.
STATUS observe_native(const wchar_t* directory,const REQUEST& request,
 BATCH_SCAN& fresh,OBSERVATION& out) noexcept;
}
