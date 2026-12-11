// SPDX-License-Identifier: 0BSD
#pragma once
// Isolated synthetic kernel; not the real WAL workload.
namespace LOOK_OVER_THERE_LAB {
using U=unsigned long long;
namespace CANONICAL {
struct REQUEST {U value;};
struct REPORT {U value;};
__declspec(noinline) REPORT ADMIT(REQUEST) noexcept;
__declspec(noinline) REPORT OPTIONAL(REQUEST) noexcept;
}
namespace SELECTIVE {
using CANONICAL::REQUEST;
using CANONICAL::REPORT;
using CANONICAL::ADMIT;
}
namespace ALL=CANONICAL;
namespace FORWARD {
__declspec(noinline) CANONICAL::REPORT ADMIT(CANONICAL::REQUEST) noexcept;
}
static_assert(&SELECTIVE::ADMIT==&CANONICAL::ADMIT);
static_assert(&ALL::ADMIT==&CANONICAL::ADMIT);
template<class T> concept has_optional=requires(T t){t.OPTIONAL();};
// Negative namespace lookup is tested in a separate compile-fail TU.
}
