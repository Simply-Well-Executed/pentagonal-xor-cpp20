#pragma once
// SPDX-License-Identifier: 0BSD
namespace milletstoned::lot19 {
struct Drapes {unsigned white,black,yin,yang,airgap;};
inline constexpr Drapes coreao{9,8,7,7,1};
constexpr unsigned total(Drapes d){return d.white+d.black+d.yin+d.yang+d.airgap;}
inline constexpr unsigned denominator=32;
constexpr unsigned long long q62_weight(unsigned n){return static_cast<unsigned long long>(n)<<57;}
static_assert(total(coreao)==denominator);
static_assert(q62_weight(coreao.white)+q62_weight(coreao.black)+q62_weight(coreao.yin)+q62_weight(coreao.yang)+q62_weight(coreao.airgap)==(1ULL<<62));
inline constexpr bool core_visible=false;
// AIRGAP is the logical LERONZ EQUADOX CALCI domain; these weights do not
// specify physical area, resource quotas, or change the existing WAL format.
}
