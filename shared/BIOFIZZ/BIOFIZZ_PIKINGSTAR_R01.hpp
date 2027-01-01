// SPDX-License-Identifier: 0BSD
#pragma once
#include "BIOFIZZ_ACCOUNTABILITY_R01.hpp"
#include "BIOFIZZ_ARRI_XX_R40.hpp"
namespace GLONASS::BIOFIZZ::PIKINGSTAR_R01 {
namespace A=ACCOUNTABILITY_R01;namespace D=TYEAR_R39;namespace T=TYEAR_R40;
namespace C=CROWN_R03;namespace BIO=ARRI_XX_R40;
enum class Face:unsigned { BIOFIZZ=0,TYEAR,CROWN,DAGGER,ACCOUNTABILITY };
inline constexpr Face faces[5]={Face::BIOFIZZ,Face::TYEAR,Face::CROWN,Face::DAGGER,Face::ACCOUNTABILITY};
// Composition entrypoint: accountable scalar operation, not universal
// migration of BIOFIZZ or evidence of actual review/release authorization.
using Model=A::Ledger;
inline constexpr bool NATIVE_QUALIFIED=false,INDEPENDENT_PENCE=false,RELEASE_HOLD=true;
}
