// SPDX-License-Identifier: 0BSD
#pragma once
#include "RAINBONE_INTEGRATION.hpp"
namespace RAINBONE_COREAO {
namespace I=RAINBONE_INTEGRATION;
namespace S=VERTEX_SENSITIVITY_EXT;
struct THAILONZ { RAINBONE::Sensitivity maps; };
struct FORMS { S::R saddle,transcritical,pitchfork; S::XY hopf; };
struct G_CLEFT { S::R response; RAINBONE::U increment_receipt; bool supplied; };
struct THAILON { S::XY henon; G_CLEFT noise; };
struct COREAO { THAILONZ yin; FORMS yan; THAILON airgrap; S::XYZ core; I::Status status; };
constexpr COREAO compose(I::DiagnosticsInput input,RAINBONE::U noise_receipt) noexcept {
 auto d=I::diagnostics(input);
 bool supplied=input.increment_present&&noise_receipt!=0;
 return {{d.maps},{d.saddle,d.transcritical,d.pitchfork,d.hopf},
 {d.trajectory,{d.noise,noise_receipt,supplied}},d.flow,
 d.complete&&supplied?I::Status::ready:I::Status::hold};
}
constexpr bool test() noexcept {
 I::DiagnosticsInput i{{1,4,true},{S::make(1),S::make(2),S::make(3)},{S::make(1),S::make(0)},S::make(10),S::make(28),S::make(8,3),S::make(7,5),S::make(3,10),S::make(1),S::make(0),S::make(1,10),S::make(0),S::make(1),S::make(1),true};
 auto c=compose(i,1);
 return c.status==I::Status::ready&&c.core.x.n==10&&c.core.y.n==23&&c.core.z.n==-6&&c.yin.maps.valid&&c.airgrap.noise.supplied&&compose(i,0).status==I::Status::hold;
}
static_assert(test());
// THAILONZ and THAILON preserve separate witnesses, not arithmetic fusion.
// G-cleft is an exploratory receipt boundary; no spectral mapping assumed.
// AIRGRAP internal topology does not replace external GOLD data custody.
// Lorenz derivative remains unchanged; coupling equations not established.
inline constexpr bool coupled_solver_verified=false;
}
