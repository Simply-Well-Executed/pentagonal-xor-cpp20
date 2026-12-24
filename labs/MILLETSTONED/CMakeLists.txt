# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0")
 message(FATAL_ERROR "MILLETSTONED|HOLD|CMake_3.30.0_required")
endif()
project(MILLETSTONED LANGUAGES CXX)
if(NOT CMAKE_HOST_WIN32 OR NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
 message(FATAL_ERROR "MILLETSTONED|HOLD|native_MSVC_only")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
enable_testing()
add_executable(milletstoned_coreao COREAO.cpp)
target_compile_options(milletstoned_coreao PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_coreao COMMAND milletstoned_coreao)

# LOT 13.06: preserve original fixture and add independent qualification target.
add_executable(milletstoned_silverhand_r02 SILVERHAND_R02.cpp)
target_compile_options(milletstoned_silverhand_r02 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r02 COMMAND milletstoned_silverhand_r02)

# LOT 14.05: independent elementary and Q62 qualification fixtures.
add_executable(milletstoned_silverhand_r03 SILVERHAND_R03.cpp)
target_compile_options(milletstoned_silverhand_r03 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r03 COMMAND milletstoned_silverhand_r03)

# LOT 15.07: preserve all earlier CTest targets.
add_executable(milletstoned_silverhand_r04 SILVERHAND_R04.cpp)
target_compile_options(milletstoned_silverhand_r04 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r04 COMMAND milletstoned_silverhand_r04)

# LOT 16.06: retain historical tests and register R05.
add_executable(milletstoned_silverhand_r05 SILVERHAND_R05.cpp)
target_compile_options(milletstoned_silverhand_r05 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r05 COMMAND milletstoned_silverhand_r05)

# LOT 17.07: retain historical tests and register R06.
add_executable(milletstoned_silverhand_r06 SILVERHAND_R06.cpp)
target_compile_options(milletstoned_silverhand_r06 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r06 COMMAND milletstoned_silverhand_r06)

# LOT 18.06: native persistence qualification; earlier targets retained.
add_executable(milletstoned_silverhand_r07 SILVERHAND_R07.cpp)
target_compile_options(milletstoned_silverhand_r07 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r07 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r07 COMMAND milletstoned_silverhand_r07)

# LOT 19.07: retain prior targets, link existing native archive implementation.
add_executable(milletstoned_silverhand_r08 SILVERHAND_R08.cpp ../../native/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.cpp)
target_include_directories(milletstoned_silverhand_r08 PRIVATE ../../include ../../shared)
target_compile_options(milletstoned_silverhand_r08 PRIVATE /W4 /permissive- /O2 /fp:strict /FI COREAO_DRAPES_R08.hpp)
target_link_libraries(milletstoned_silverhand_r08 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r08 COMMAND milletstoned_silverhand_r08)

# LOT 20.07: retain all historical targets; integrated AIRGAP recovery fixture.
add_executable(milletstoned_silverhand_r09 SILVERHAND_R09.cpp)
target_compile_options(milletstoned_silverhand_r09 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r09 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r09 COMMAND milletstoned_silverhand_r09)

# LOT 21.07: R10 qualification; historical targets retained.
add_executable(milletstoned_silverhand_r10 SILVERHAND_R10.cpp)
target_compile_options(milletstoned_silverhand_r10 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r10 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r10 COMMAND milletstoned_silverhand_r10)

# LOT 22.07 and 23.07: additive native qualification targets.
add_executable(milletstoned_silverhand_r11 SILVERHAND_R11.cpp)
target_compile_options(milletstoned_silverhand_r11 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r11 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r11 COMMAND milletstoned_silverhand_r11)
add_executable(milletstoned_silverhand_r12 SILVERHAND_R12.cpp)
target_compile_options(milletstoned_silverhand_r12 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r12 COMMAND milletstoned_silverhand_r12)

# LOT 24.07 and 25.07: additive native qualification targets.
add_executable(milletstoned_silverhand_r13 SILVERHAND_R13.cpp)
target_compile_options(milletstoned_silverhand_r13 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r13 COMMAND milletstoned_silverhand_r13)
add_executable(milletstoned_silverhand_r14 SILVERHAND_R14.cpp)
target_compile_options(milletstoned_silverhand_r14 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r14 COMMAND milletstoned_silverhand_r14)

# LOT 26.07: additive native THERMITE qualification target.
add_executable(milletstoned_silverhand_r15 SILVERHAND_R15.cpp)
target_compile_options(milletstoned_silverhand_r15 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r15 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r15 COMMAND milletstoned_silverhand_r15)

# LOT 27.07: preserve earlier tests; native recovery and dimensions.
add_executable(milletstoned_silverhand_r16 SILVERHAND_R16.cpp)
target_compile_options(milletstoned_silverhand_r16 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r16 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r16 COMMAND milletstoned_silverhand_r16)

# LOT 28-31: additive native qualification targets.

add_executable(milletstoned_silverhand_r17 SILVERHAND_R17.cpp)
target_compile_options(milletstoned_silverhand_r17 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r17 COMMAND milletstoned_silverhand_r17)

add_executable(milletstoned_silverhand_r18 SILVERHAND_R18.cpp)
target_compile_options(milletstoned_silverhand_r18 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r18 COMMAND milletstoned_silverhand_r18)

add_executable(milletstoned_silverhand_r19 SILVERHAND_R19.cpp)
target_compile_options(milletstoned_silverhand_r19 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r19 COMMAND milletstoned_silverhand_r19)

add_executable(milletstoned_silverhand_r20 SILVERHAND_R20.cpp)
target_compile_options(milletstoned_silverhand_r20 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r20 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r20 COMMAND milletstoned_silverhand_r20)

# LOT 32.11 and LOT 33: additive native qualification.

add_executable(milletstoned_silverhand_r21 SILVERHAND_R21.cpp)
target_compile_options(milletstoned_silverhand_r21 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r21 COMMAND milletstoned_silverhand_r21)

add_executable(milletstoned_silverhand_custody_r21 SILVERHAND_CUSTODY_R21.cpp)
target_compile_options(milletstoned_silverhand_custody_r21 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r21 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r21 COMMAND milletstoned_silverhand_custody_r21)

add_executable(milletstoned_silverhand_r22 SILVERHAND_R22.cpp)
target_compile_options(milletstoned_silverhand_r22 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r22 COMMAND milletstoned_silverhand_r22)

# LOT 34 additive electrothermal qualification.
add_executable(milletstoned_silverhand_r23 SILVERHAND_R23.cpp)
target_compile_options(milletstoned_silverhand_r23 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r23 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r23 COMMAND milletstoned_silverhand_r23)

# LOT 35.11 and 35.12 additive native tests.
add_executable(milletstoned_silverhand_r24 SILVERHAND_R24.cpp)
target_compile_options(milletstoned_silverhand_r24 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r24 COMMAND milletstoned_silverhand_r24)
add_executable(milletstoned_silverhand_custody_r24 SILVERHAND_CUSTODY_R24.cpp)
target_compile_options(milletstoned_silverhand_custody_r24 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r24 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r24 COMMAND milletstoned_silverhand_custody_r24)

# LOT 36 additive native qualification.
add_executable(milletstoned_silverhand_r25 SILVERHAND_R25.cpp)
target_compile_options(milletstoned_silverhand_r25 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r25 COMMAND milletstoned_silverhand_r25)

add_executable(milletstoned_silverhand_custody_r25 SILVERHAND_CUSTODY_R25.cpp)
target_compile_options(milletstoned_silverhand_custody_r25 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r25 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r25 COMMAND milletstoned_silverhand_custody_r25)

# LOT 37 additive native qualification.
add_executable(milletstoned_silverhand_r26 SILVERHAND_R26.cpp)
target_compile_options(milletstoned_silverhand_r26 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r26 COMMAND milletstoned_silverhand_r26)

add_executable(milletstoned_silverhand_custody_r26 SILVERHAND_CUSTODY_R26.cpp)
target_compile_options(milletstoned_silverhand_custody_r26 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r26 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r26 COMMAND milletstoned_silverhand_custody_r26)

add_executable(milletstoned_silverhand_protection_r25 SILVERHAND_PROTECTION_R25.cpp)
target_compile_options(milletstoned_silverhand_protection_r25 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_protection_r25 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_protection_r25 COMMAND milletstoned_silverhand_protection_r25)

# LOT 38 additive native qualification.
add_executable(milletstoned_silverhand_r27 SILVERHAND_R27.cpp)
target_compile_options(milletstoned_silverhand_r27 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r27 COMMAND milletstoned_silverhand_r27)

# LOT 38.10 native custody qualification.
add_executable(milletstoned_silverhand_custody_r27 SILVERHAND_CUSTODY_R27.cpp)
target_compile_options(milletstoned_silverhand_custody_r27 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r27 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r27 COMMAND milletstoned_silverhand_custody_r27)

# LOT 39 native qualification.
add_executable(milletstoned_silverhand_r28 SILVERHAND_R28.cpp)
target_compile_options(milletstoned_silverhand_r28 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r28 COMMAND milletstoned_silverhand_r28)
add_executable(milletstoned_silverhand_custody_r28 SILVERHAND_CUSTODY_R28.cpp)
target_compile_options(milletstoned_silverhand_custody_r28 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r28 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r28 COMMAND milletstoned_silverhand_custody_r28)

# LOT 40 native qualification.
add_executable(milletstoned_silverhand_r29 SILVERHAND_R29.cpp)
target_compile_options(milletstoned_silverhand_r29 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_r29 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_r29 COMMAND milletstoned_silverhand_r29)

# LOT 40 canonical custody qualification.
add_executable(milletstoned_silverhand_custody_r29 SILVERHAND_CUSTODY_R29.cpp)
target_compile_options(milletstoned_silverhand_custody_r29 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r29 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r29 COMMAND milletstoned_silverhand_custody_r29)

# LOT 41 fixed-room gas propagation qualification.
add_executable(milletstoned_silverhand_r30 SILVERHAND_R30.cpp)
target_compile_options(milletstoned_silverhand_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
add_test(NAME milletstoned_silverhand_r30 COMMAND milletstoned_silverhand_r30)

# LOT 41 additive native custody qualification.
add_executable(milletstoned_silverhand_custody_r30 SILVERHAND_CUSTODY_R30.cpp)
target_compile_options(milletstoned_silverhand_custody_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_custody_r30 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_custody_r30 COMMAND milletstoned_silverhand_custody_r30)

# LOT 41 auxiliary custody and simulated filesystem interruption.
foreach(pair IN ITEMS aux_custody filesystem)
  if(pair STREQUAL "aux_custody")
    set(source SILVERHAND_AUX_CUSTODY_R30.cpp)
  else()
    set(source SILVERHAND_FILESYSTEM_R30.cpp)
  endif()
  add_executable(milletstoned_silverhand_${pair}_r30 ${source})
  target_compile_options(milletstoned_silverhand_${pair}_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
  target_link_libraries(milletstoned_silverhand_${pair}_r30 PRIVATE kernel32)
  add_test(NAME milletstoned_silverhand_${pair}_r30 COMMAND milletstoned_silverhand_${pair}_r30)
endforeach()

# Supplemental manifest-binding fixture; does not change original four R30 tests.
add_executable(milletstoned_silverhand_qualification_r30 SILVERHAND_QUALIFICATION_R30.cpp)
target_compile_options(milletstoned_silverhand_qualification_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_qualification_r30 PRIVATE kernel32)
add_test(NAME milletstoned_silverhand_qualification_r30 COMMAND milletstoned_silverhand_qualification_r30)

# Supplemental raw artifact readback; not an original R30 acceptance test.
add_executable(milletstoned_silverhand_artifacts_r30 SILVERHAND_ARTIFACTS_R30.cpp)
target_compile_options(milletstoned_silverhand_artifacts_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_artifacts_r30 PRIVATE kernel32 bcrypt)
add_test(NAME milletstoned_silverhand_artifacts_r30 COMMAND milletstoned_silverhand_artifacts_r30)

# Supplemental DOBJ ZZZigagizag state-copy route; original four tests unchanged.
add_executable(milletstoned_silverhand_dobj_r30 SILVERHAND_DOBJ_R30.cpp)
target_compile_options(milletstoned_silverhand_dobj_r30 PRIVATE /W4 /permissive- /O2 /fp:strict)
target_link_libraries(milletstoned_silverhand_dobj_r30 PRIVATE kernel32 bcrypt)
add_test(NAME milletstoned_silverhand_dobj_r30 COMMAND milletstoned_silverhand_dobj_r30)

# CIVICS R01 supplemental educational regression; no LOT41/42 gate changes.
add_executable(milletstoned_civics_r01 CIVICS_R01.cpp)
target_compile_options(milletstoned_civics_r01 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_civics_r01 COMMAND milletstoned_civics_r01)

# VARIANCE EYE supplemental independent native fixture; release gates unchanged.
add_executable(milletstoned_variance_eye_r01 VARIANCE_EYE_R01.cpp)
target_compile_options(milletstoned_variance_eye_r01 PRIVATE /W4 /permissive- /O2 /utf-8)
add_test(NAME milletstoned_variance_eye_r01 COMMAND milletstoned_variance_eye_r01)

# CRADLE R01 supplemental model regression, not release qualification.
add_executable(milletstoned_cats_cradle_r01 CATS_CRADLE_R01.cpp)
target_compile_features(milletstoned_cats_cradle_r01 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r01 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r01 COMMAND milletstoned_cats_cradle_r01)

# CRADLE R02 supplemental reversible phase and HAODA regression.
add_executable(milletstoned_cats_cradle_r02 CATS_CRADLE_R02.cpp)
target_compile_features(milletstoned_cats_cradle_r02 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r02 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r02 COMMAND milletstoned_cats_cradle_r02)

# CRADLE R03 supplemental logical temporal and canonical page witness.
add_executable(milletstoned_cats_cradle_r03 CATS_CRADLE_R03.cpp)
target_compile_features(milletstoned_cats_cradle_r03 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r03 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r03 COMMAND milletstoned_cats_cradle_r03)

# CRADLE R04 supplemental synthetic witness; explicit export is not an auto-run test.
add_executable(milletstoned_cats_cradle_r04 CATS_CRADLE_R04.cpp)
target_compile_features(milletstoned_cats_cradle_r04 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r04 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r04 COMMAND milletstoned_cats_cradle_r04)
add_executable(milletstoned_cats_cradle_r04_export CATS_CRADLE_R04_EXPORT.cpp)
target_compile_features(milletstoned_cats_cradle_r04_export PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r04_export PRIVATE /W4 /permissive- /O2)
target_link_libraries(milletstoned_cats_cradle_r04_export PRIVATE kernel32)

# CRADLE R05 supplemental identity-preserving five-face mirror.
add_executable(milletstoned_cats_cradle_r05 CATS_CRADLE_R05.cpp)
target_compile_features(milletstoned_cats_cradle_r05 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r05 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r05 COMMAND milletstoned_cats_cradle_r05)

# CRADLE R06 supplemental naming compatibility and geometry fixture.
add_executable(milletstoned_cats_cradle_r06 CATS_CRADLE_R06.cpp)
target_compile_features(milletstoned_cats_cradle_r06 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r06 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r06 COMMAND milletstoned_cats_cradle_r06)

# CRADLE R07 GOLDENLOCK supplemental regression and explicit manual export.
add_executable(milletstoned_cats_cradle_r07 CATS_CRADLE_R07.cpp)
target_compile_features(milletstoned_cats_cradle_r07 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r07 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cats_cradle_r07 COMMAND milletstoned_cats_cradle_r07)
add_executable(milletstoned_cats_cradle_r07_export CATS_CRADLE_R07_EXPORT.cpp)
target_compile_features(milletstoned_cats_cradle_r07_export PRIVATE cxx_std_20)
target_compile_options(milletstoned_cats_cradle_r07_export PRIVATE /W4 /permissive- /O2)
target_link_libraries(milletstoned_cats_cradle_r07_export PRIVATE kernel32)

# CRADLE R10 supplemental public research metadata regression.
add_executable(milletstoned_cradle_public_research_r10 CRADLE_PUBLIC_RESEARCH_R10.cpp)
target_compile_features(milletstoned_cradle_public_research_r10 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_public_research_r10 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_public_research_r10 COMMAND milletstoned_cradle_public_research_r10)

# CRADLE R11 public datum coverage and evidence annotation regression.
add_executable(milletstoned_cradle_datum_hazard_r11 CRADLE_DATUM_HAZARD_R11.cpp)
target_compile_features(milletstoned_cradle_datum_hazard_r11 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_datum_hazard_r11 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_datum_hazard_r11 COMMAND milletstoned_cradle_datum_hazard_r11)

# CRADLE R12 supplemental exact raw observation custody; prior fixtures unchanged.
add_executable(milletstoned_cradle_datum_custody_r12 CRADLE_DATUM_CUSTODY_R12.cpp)
target_compile_features(milletstoned_cradle_datum_custody_r12 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_datum_custody_r12 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_datum_custody_r12 COMMAND milletstoned_cradle_datum_custody_r12)

# CRADLE R13 DONBASS Buf33 supplemental exact quartic fixture.
add_executable(milletstoned_cradle_buf33_r13 CRADLE_BUF33_R13.cpp)
target_compile_features(milletstoned_cradle_buf33_r13 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_buf33_r13 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_buf33_r13 COMMAND milletstoned_cradle_buf33_r13)

# CRADLE R14 guarded SLIPSLIDINGFLAWLESSLONGA exact wide Buf33 fixture.
add_executable(milletstoned_cradle_buf33_r14 CRADLE_BUF33_R14.cpp)
target_compile_features(milletstoned_cradle_buf33_r14 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_buf33_r14 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_buf33_r14 COMMAND milletstoned_cradle_buf33_r14)

# CRADLE R15 supplemental pentagonal Centrix wide exact arithmetic fixture.
add_executable(milletstoned_cradle_buf33_r15 CRADLE_BUF33_R15.cpp)
target_compile_features(milletstoned_cradle_buf33_r15 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_buf33_r15 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_buf33_r15 COMMAND milletstoned_cradle_buf33_r15)

# CRADLE R17 candidate FATHOM and reverse sphere closure fixture.
add_executable(milletstoned_cradle_fathom_r17 CRADLE_FATHOM_R17.cpp)
target_compile_features(milletstoned_cradle_fathom_r17 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_fathom_r17 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_fathom_r17 COMMAND milletstoned_cradle_fathom_r17)

# CRADLE R18 guarded wide sphere and explicit partner involution regression.
add_executable(milletstoned_cradle_sphere_r18 CRADLE_SPHERE_R18.cpp)
target_compile_features(milletstoned_cradle_sphere_r18 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_sphere_r18 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_sphere_r18 COMMAND milletstoned_cradle_sphere_r18)

# CRADLE R19 logical Z-cline cable route and fixed anchor-role regression.
add_executable(milletstoned_cradle_zcline_r19 CRADLE_ZCLINE_R19.cpp)
target_compile_features(milletstoned_cradle_zcline_r19 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_zcline_r19 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_zcline_r19 COMMAND milletstoned_cradle_zcline_r19)

# CRADLE R20 ordered REASONABLE JEWLA route fixture.
add_executable(milletstoned_cradle_reasonable_r20 CRADLE_REASONABLE_R20.cpp)
target_compile_features(milletstoned_cradle_reasonable_r20 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_reasonable_r20 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_reasonable_r20 COMMAND milletstoned_cradle_reasonable_r20)

# CRADLE R22 nested VISTA presence-aware parity fixture.
add_executable(milletstoned_cradle_vista_r22 CRADLE_VISTA_R22.cpp)
target_compile_features(milletstoned_cradle_vista_r22 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_vista_r22 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_vista_r22 COMMAND milletstoned_cradle_vista_r22)

# CRADLE R23 optional Jungian CROWN composition fixture.
add_executable(milletstoned_cradle_crown_r23 CRADLE_CROWN_R23.cpp)
target_compile_features(milletstoned_cradle_crown_r23 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_crown_r23 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_crown_r23 COMMAND milletstoned_cradle_crown_r23)

# CRADLE R24 ordered planes and common-Y reversible grid join fixture.
add_executable(milletstoned_cradle_crown_fold_r24 CRADLE_CROWN_FOLD_R24.cpp)
target_compile_features(milletstoned_cradle_crown_fold_r24 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_crown_fold_r24 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_crown_fold_r24 COMMAND milletstoned_cradle_crown_fold_r24)

# CRADLE R25 unified COREAO and bounded logical operation fixture.
add_executable(milletstoned_cradle_coreao_r25 CRADLE_COREAO_R25.cpp)
target_compile_features(milletstoned_cradle_coreao_r25 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_coreao_r25 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_coreao_r25 COMMAND milletstoned_cradle_coreao_r25)

# CRADLE R26 processor LONELY_Y and symbolic CERVIX phase fixture.
add_executable(milletstoned_cradle_cervix_r26 CRADLE_CERVIX_R26.cpp)
target_compile_features(milletstoned_cradle_cervix_r26 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_cervix_r26 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_cervix_r26 COMMAND milletstoned_cradle_cervix_r26)

# CRADLE R27 PERFECT LONGA guarded exact field and phase fixture.
add_executable(milletstoned_cradle_perfect_longa_r27 CRADLE_PERFECT_LONGA_R27.cpp)
target_compile_features(milletstoned_cradle_perfect_longa_r27 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_perfect_longa_r27 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_perfect_longa_r27 COMMAND milletstoned_cradle_perfect_longa_r27)

# CRADLE R28 explicit Q and full-width LONGA stream candidate.
add_executable(milletstoned_cradle_perfect_longa_q_r28 CRADLE_PERFECT_LONGA_Q_R28.cpp)
target_compile_features(milletstoned_cradle_perfect_longa_q_r28 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_perfect_longa_q_r28 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_perfect_longa_q_r28 COMMAND milletstoned_cradle_perfect_longa_q_r28)

# CRADLE R29 denominator Q, ruler and staged JMP CPY fixture.
add_executable(milletstoned_cradle_tandem_r29 CRADLE_TANDEM_R29.cpp)
target_compile_features(milletstoned_cradle_tandem_r29 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_tandem_r29 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_tandem_r29 COMMAND milletstoned_cradle_tandem_r29)

# CRADLE R30 educational record locality classifier; no physical system.
add_executable(milletstoned_cradle_maximum_resiliency_r30 CRADLE_MAXIMUM_RESILIENCY_R30.cpp)
target_compile_features(milletstoned_cradle_maximum_resiliency_r30 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_maximum_resiliency_r30 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_maximum_resiliency_r30 COMMAND milletstoned_cradle_maximum_resiliency_r30)

# CRADLE R31 supplemental ternary classification qualification candidate.
add_executable(milletstoned_cradle_resiliency_ternary_r31 CRADLE_RESILIENCY_TERNARY_R31.cpp)
target_compile_features(milletstoned_cradle_resiliency_ternary_r31 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_resiliency_ternary_r31 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_resiliency_ternary_r31 COMMAND milletstoned_cradle_resiliency_ternary_r31)

# CRADLE R32 synthetic quadratic display exercise only.
add_executable(milletstoned_cradle_charlie_iv_r32 CRADLE_CHARLIE_IV_R32.cpp)
target_compile_features(milletstoned_cradle_charlie_iv_r32 PRIVATE cxx_std_20)
target_compile_options(milletstoned_cradle_charlie_iv_r32 PRIVATE /W4 /permissive- /O2)
add_test(NAME milletstoned_cradle_charlie_iv_r32 COMMAND milletstoned_cradle_charlie_iv_r32)
