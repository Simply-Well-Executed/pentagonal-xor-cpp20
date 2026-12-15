// SPDX-License-Identifier: 0BSD
#include "../shared/BLOCKCHANGE_PRECISION_PREFLIGHT.hpp"
namespace P=GLONASS::BLOCKCHANGE::PRECISION;
namespace F=P::PREFLIGHT;
int main(){
 F::ENVIRONMENT e{};
 e.msvc=1940;e.msvc_full=194000000;e.language=202002;
 e.cmake_major=3;e.cmake_minor=30;e.architecture=2;
 e.windows=e.native_msvc=e.offline=e.clean_source=e.testing=true;
 if(F::assess(e)!=F::STATE::HOLD)return 1;
 e.flags.bytes[0]=1;e.build_configuration.bytes[0]=2;
 e.windows_version.bytes[0]=3;e.ctest_version.bytes[0]=4;
 P::H::Digest a{},b{};
 if(!F::commitment(e,a)||!F::commitment(e,b)||!P::H::equal(a,b))return 2;
 e.flags.bytes[0]=5;
 if(!F::commitment(e,b)||P::H::equal(a,b))return 3;
 e.offline=false;
 if(F::assess(e)!=F::STATE::CONTRADICTED||F::commitment(e,a))return 4;
 e.offline=true;e.archive_only=true;
 if(F::assess(e)!=F::STATE::CONTRADICTED)return 5;
 e.archive_only=false;e.cmake_patch=1;
 if(F::assess(e)!=F::STATE::CONTRADICTED)return 6;
 return F::RELEASE_HOLD?0:7;
}
