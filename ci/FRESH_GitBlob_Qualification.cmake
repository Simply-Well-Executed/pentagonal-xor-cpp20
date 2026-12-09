# SPDX-License-Identifier: 0BSD
# Opt-in qualification, not release approval.
if(NOT CMAKE_VERSION VERSION_EQUAL "3.30.0")
  message(FATAL_ERROR "FRESH|HOLD|requires_exact_CMake_3.30.0")
endif()
if(NOT CMAKE_HOST_WIN32 OR NOT WIN32 OR CMAKE_CROSSCOMPILING OR
   NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message(FATAL_ERROR "FRESH|HOLD|native_MSVC_only")
endif()
if(NOT BUILD_TESTING)
  message(FATAL_ERROR "FRESH|HOLD|BUILD_TESTING_required")
endif()
if(SWE_STD_FREE_CORE_ONLY)
  message(FATAL_ERROR "FRESH|HOLD|archive_only_mode_incompatible")
endif()
add_executable(fresh_gitblob_native_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/FRESH_GitBlob_native_main.cpp"
  "${CMAKE_CURRENT_LIST_DIR}/../tests/FRESH_GitBlob_Windows_tests.cpp")
set_target_properties(fresh_gitblob_native_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(fresh_gitblob_native_test PRIVATE /O2 /W4 /permissive-)
target_link_libraries(fresh_gitblob_native_test PRIVATE kernel32)
add_dependencies(fresh_gitblob_native_test WATCHGUARD)
# Configuration writes only build-tree fixtures. Refuse in-source configuration.
if(CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)
  message(FATAL_ERROR "FRESH|HOLD|out_of_source_build_required")
endif()
set(_fresh_root "${CMAKE_CURRENT_BINARY_DIR}/FRESH_gitblob_fixtures")
file(MAKE_DIRECTORY "${_fresh_root}")
file(WRITE "${_fresh_root}/empty.bin" "")
file(WRITE "${_fresh_root}/hello.bin" "hello\n")
# Never delete a file to manufacture a missing-file result.
if(EXISTS "${_fresh_root}/must_not_exist.bin")
  message(FATAL_ERROR "FRESH|HOLD|missing_fixture_is_present")
endif()
# CMake paths use forward slash; the test harness converts them.
add_test(NAME fresh_gitblob_native
  COMMAND fresh_gitblob_native_test
    "${_fresh_root}/empty.bin" "${_fresh_root}/hello.bin"
    "${_fresh_root}/must_not_exist.bin")
set_tests_properties(fresh_gitblob_native PROPERTIES
  LABELS "FRESH;GATE02;native" TIMEOUT 60)
add_executable(fresh_gitblob_historical_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/FRESH_GitBlob_historical_main.cpp")
set_target_properties(fresh_gitblob_historical_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(fresh_gitblob_historical_test PRIVATE /O2 /W4 /permissive-)
target_link_libraries(fresh_gitblob_historical_test PRIVATE kernel32)
add_dependencies(fresh_gitblob_historical_test WATCHGUARD)
add_test(NAME fresh_gitblob_historical
  COMMAND fresh_gitblob_historical_test "${CMAKE_SOURCE_DIR}")
set_tests_properties(fresh_gitblob_historical PROPERTIES
  LABELS "FRESH;GATE02;historical" TIMEOUT 120)
add_executable(fresh_gammagamma_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/FRESH_GammaGamma_test.cpp")
set_target_properties(fresh_gammagamma_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(fresh_gammagamma_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(fresh_gammagamma_test WATCHGUARD)
add_test(NAME fresh_gammagamma_replay COMMAND fresh_gammagamma_test)
set_tests_properties(fresh_gammagamma_replay PROPERTIES
  LABELS "FRESH;GATE03;native" TIMEOUT 60)
add_executable(jstar_native_windows_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/JSTAR_Native_Windows_test.cpp")
set_target_properties(jstar_native_windows_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(jstar_native_windows_test PRIVATE /O2 /W4 /permissive-)
target_link_libraries(jstar_native_windows_test PRIVATE kernel32 bcrypt)
add_dependencies(jstar_native_windows_test WATCHGUARD)
add_test(NAME jstar_native_provenance COMMAND jstar_native_windows_test)
set_tests_properties(jstar_native_provenance PROPERTIES
  LABELS "JSTAR;FRESH;native" TIMEOUT 120)
add_executable(jstar_sha256_kat
  "${CMAKE_CURRENT_LIST_DIR}/../tests/JSTAR_SHA256_KAT.cpp")
set_target_properties(jstar_sha256_kat PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(jstar_sha256_kat PRIVATE /O2 /W4 /permissive-)
target_link_libraries(jstar_sha256_kat PRIVATE kernel32)
add_dependencies(jstar_sha256_kat WATCHGUARD)
set(_kat_root "${_fresh_root}/jstar_sha256")
file(MAKE_DIRECTORY "${_kat_root}")
file(WRITE "${_kat_root}/empty.bin" "")
file(WRITE "${_kat_root}/abc.bin" "abc")
file(WRITE "${_kat_root}/two_block.bin" "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")
string(REPEAT "a" 1000000 _kat_million)
file(WRITE "${_kat_root}/million_a.bin" "${_kat_million}")
unset(_kat_million)
add_test(NAME jstar_sha256_known_answers COMMAND jstar_sha256_kat
  "${_kat_root}/empty.bin" "${_kat_root}/abc.bin"
  "${_kat_root}/two_block.bin" "${_kat_root}/million_a.bin")
set_tests_properties(jstar_sha256_known_answers PROPERTIES
  LABELS "JSTAR;FRESH;SHA256;native" TIMEOUT 120)
option(SWE_JSTAR_COMPARE_CNG "Enable separately admitted CNG comparison" OFF)
if(SWE_JSTAR_COMPARE_CNG)
  add_executable(jstar_sha256_crosscheck
    "${CMAKE_CURRENT_LIST_DIR}/../tests/JSTAR_SHA256_KAT.cpp")
  set_target_properties(jstar_sha256_crosscheck PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
    INTERPROCEDURAL_OPTIMIZATION OFF)
  target_compile_definitions(jstar_sha256_crosscheck PRIVATE JSTAR_COMPARE_CNG=1)
  target_compile_options(jstar_sha256_crosscheck PRIVATE /O2 /W4 /permissive-)
  target_link_libraries(jstar_sha256_crosscheck PRIVATE kernel32 bcrypt)
  add_dependencies(jstar_sha256_crosscheck WATCHGUARD)
  add_test(NAME jstar_sha256_crosscheck COMMAND jstar_sha256_crosscheck
    "${_kat_root}/empty.bin" "${_kat_root}/abc.bin"
    "${_kat_root}/two_block.bin" "${_kat_root}/million_a.bin")
  set_tests_properties(jstar_sha256_crosscheck PROPERTIES
    LABELS "JSTAR;SHA256;CNG;native" TIMEOUT 120)
  add_custom_target(JSTAR_SHA256_CNG_COMPARISON
    COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
      --output-on-failure --no-tests=error -V -R "^jstar_sha256_crosscheck$"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS jstar_sha256_crosscheck USES_TERMINAL VERBATIM)
endif()
add_executable(booleanstar_sha256_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA256_test.cpp")
set_target_properties(booleanstar_sha256_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_sha256_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_sha256_test WATCHGUARD)
add_test(NAME booleanstar_sha256_equivalence COMMAND booleanstar_sha256_test)
set_tests_properties(booleanstar_sha256_equivalence PROPERTIES
  LABELS "BOOLEANSTAR;SHA256;FRESH;native" TIMEOUT 120)
add_executable(booleanstar_sha512_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA512_test.cpp")
set_target_properties(booleanstar_sha512_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_sha512_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_sha512_test WATCHGUARD)
add_test(NAME booleanstar_sha512_equivalence COMMAND booleanstar_sha512_test)
set_tests_properties(booleanstar_sha512_equivalence PROPERTIES
  LABELS "BOOLEANSTAR;SHA512;FRESH;native" TIMEOUT 120)
add_executable(booleanstar_sha_topology_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA_Topology_test.cpp")
set_target_properties(booleanstar_sha_topology_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_sha_topology_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_sha_topology_test WATCHGUARD)
add_test(NAME booleanstar_sha_topology_equivalence COMMAND booleanstar_sha_topology_test)
set_tests_properties(booleanstar_sha_topology_equivalence PROPERTIES
  LABELS "BOOLEANSTAR;SHA256;SHA512;native" TIMEOUT 120)
add_custom_target(FRESH_QUALIFICATION
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^(fresh_(gitblob_(native|historical)|gammagamma_replay)|jstar_native_provenance|jstar_sha256_known_answers|booleanstar_sha256_equivalence|booleanstar_sha512_equivalence|booleanstar_sha_topology_equivalence)$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS fresh_gitblob_native_test fresh_gitblob_historical_test fresh_gammagamma_test jstar_native_windows_test jstar_sha256_kat booleanstar_sha256_test booleanstar_sha512_test booleanstar_sha_topology_test USES_TERMINAL VERBATIM)
# The executable uses normal MSVC startup, not a certified CRT-free PE.
# Historical test verifies 24 archived copies, not both historical Git trees.
# Adversarial filesystem fixtures and CRT-free import qualification remain separate.

# Explicit performance experiment; never a release or correctness gate.
option(SWE_BOOLEANSTAR_BENCHMARK "Enable native BOOLEANSTAR paired performance experiment" OFF)
if(SWE_BOOLEANSTAR_BENCHMARK)
  add_executable(booleanstar_sha_benchmark
    "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA_Benchmark.cpp")
  set_target_properties(booleanstar_sha_benchmark PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
    INTERPROCEDURAL_OPTIMIZATION OFF)
  target_compile_options(booleanstar_sha_benchmark PRIVATE /O2 /W4 /permissive-)
  target_link_libraries(booleanstar_sha_benchmark PRIVATE kernel32)
  add_dependencies(booleanstar_sha_benchmark WATCHGUARD)
  add_test(NAME booleanstar_sha_performance COMMAND booleanstar_sha_benchmark)
  set_tests_properties(booleanstar_sha_performance PROPERTIES
    LABELS "BOOLEANSTAR;performance;native" TIMEOUT 300 RUN_SERIAL TRUE)
  add_custom_target(BOOLEANSTAR_PERFORMANCE
    COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
      --output-on-failure --no-tests=error -V -R "^booleanstar_sha_performance$"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS booleanstar_sha_benchmark USES_TERMINAL VERBATIM)
endif()

# Assembly evidence experiment: separate object and listing for each probe.
option(SWE_BOOLEANSTAR_ASSEMBLY "Enable native x64 assembly and unwind probes" OFF)
if(SWE_BOOLEANSTAR_ASSEMBLY)
  if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "BOOLEANSTAR|HOLD|x64_required")
  endif()
  set(_bsa_root "${CMAKE_CURRENT_BINARY_DIR}/BOOLEANSTAR_assembly")
  file(MAKE_DIRECTORY "${_bsa_root}")
  foreach(_id RANGE 1 4)
    add_library(booleanstar_assembly_${_id} OBJECT
      "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA_Assembly_Probe.cpp")
    set_target_properties(booleanstar_assembly_${_id} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
      INTERPROCEDURAL_OPTIMIZATION OFF)
    target_compile_definitions(booleanstar_assembly_${_id} PRIVATE BOOLEANSTAR_PROBE_ID=${_id})
    target_compile_options(booleanstar_assembly_${_id} PRIVATE /O2 /W4 /permissive-
      /FAcs "/Fa${_bsa_root}/probe_${_id}_$<CONFIG>.asm" /GL-)
    add_dependencies(booleanstar_assembly_${_id} WATCHGUARD)
  endforeach()
  add_executable(booleanstar_assembly_receipts
    "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_SHA_Assembly_main.cpp"
    $<TARGET_OBJECTS:booleanstar_assembly_1>
    $<TARGET_OBJECTS:booleanstar_assembly_2>
    $<TARGET_OBJECTS:booleanstar_assembly_3>
    $<TARGET_OBJECTS:booleanstar_assembly_4>)
  set_target_properties(booleanstar_assembly_receipts PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
    INTERPROCEDURAL_OPTIMIZATION OFF)
  target_compile_options(booleanstar_assembly_receipts PRIVATE /O2 /W4 /permissive- /GL-)
  target_link_options(booleanstar_assembly_receipts PRIVATE /OPT:NOICF /INCREMENTAL:NO)
  target_link_libraries(booleanstar_assembly_receipts PRIVATE kernel32)
  add_dependencies(booleanstar_assembly_receipts WATCHGUARD)
  add_test(NAME booleanstar_assembly_frames COMMAND booleanstar_assembly_receipts)
  set_tests_properties(booleanstar_assembly_frames PROPERTIES
    LABELS "BOOLEANSTAR;assembly;native" TIMEOUT 120 RUN_SERIAL TRUE)
  add_custom_target(BOOLEANSTAR_ASSEMBLY
    COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
      --output-on-failure --no-tests=error -V -R "^booleanstar_assembly_frames$"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS booleanstar_assembly_receipts USES_TERMINAL VERBATIM)
endif()

# Independent abstract ownership fixtures; no native decode claims.
add_executable(booleanstar_stackslots_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_X64_StackSlots_test.cpp")
set_target_properties(booleanstar_stackslots_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_stackslots_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_stackslots_test WATCHGUARD)
add_test(NAME booleanstar_stackslots_ownership COMMAND booleanstar_stackslots_test)
set_tests_properties(booleanstar_stackslots_ownership PROPERTIES
  LABELS "BOOLEANSTAR;stackslots;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_STACKSLOTS
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_stackslots_ownership$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_stackslots_test USES_TERMINAL VERBATIM)

# Abstract affine address qualification; native decode remains separate.
add_executable(booleanstar_affine_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_X64_Affine_test.cpp")
set_target_properties(booleanstar_affine_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_affine_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_affine_test WATCHGUARD)
add_test(NAME booleanstar_affine_alias COMMAND booleanstar_affine_test)
set_tests_properties(booleanstar_affine_alias PROPERTIES
  LABELS "BOOLEANSTAR;affine;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_AFFINE
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_affine_alias$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_affine_test USES_TERMINAL VERBATIM)

# Symbolic interval fixtures; no linked instruction evidence implied.
add_executable(booleanstar_symbolic_index_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_X64_SymbolicIndex_test.cpp")
set_target_properties(booleanstar_symbolic_index_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_symbolic_index_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_symbolic_index_test WATCHGUARD)
add_test(NAME booleanstar_symbolic_index COMMAND booleanstar_symbolic_index_test)
set_tests_properties(booleanstar_symbolic_index PROPERTIES
  LABELS "BOOLEANSTAR;affine;symbolic;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_SYMBOLIC_INDEX
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_symbolic_index$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_symbolic_index_test USES_TERMINAL VERBATIM)

# Congruence oracle: independent finite-set overlap checks.
add_executable(booleanstar_congruence_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_X64_Congruence_test.cpp")
set_target_properties(booleanstar_congruence_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_congruence_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_congruence_test WATCHGUARD)
add_test(NAME booleanstar_congruence COMMAND booleanstar_congruence_test)
set_tests_properties(booleanstar_congruence PROPERTIES
  LABELS "BOOLEANSTAR;affine;congruence;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CONGRUENCE
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_congruence$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_congruence_test USES_TERMINAL VERBATIM)

# THEORYMID/GOLD/P3/1; frozen GOLD/ROUTE/1 source unchanged.
add_executable(booleanstar_theorymid_gold_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_THEORYMID_GOLD_test.cpp")
set_target_properties(booleanstar_theorymid_gold_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_theorymid_gold_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_theorymid_gold_test WATCHGUARD)
add_test(NAME booleanstar_theorymid_gold COMMAND booleanstar_theorymid_gold_test)
set_tests_properties(booleanstar_theorymid_gold PROPERTIES
  LABELS "BOOLEANSTAR;THEORYMID;P3;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_THEORYMID_GOLD
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_theorymid_gold$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_theorymid_gold_test USES_TERMINAL VERBATIM)

# CALCI/P3/GEOMETRIC_FRACTION/1 (exploratory).
add_executable(booleanstar_calci_p3_experiment_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_P3_EXPERIMENT_test.cpp")
set_target_properties(booleanstar_calci_p3_experiment_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_p3_experiment_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_p3_experiment_test WATCHGUARD)
add_test(NAME booleanstar_calci_p3_experiment COMMAND booleanstar_calci_p3_experiment_test)
set_tests_properties(booleanstar_calci_p3_experiment PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;P3;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_P3_EXPERIMENT
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_p3_experiment$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_p3_experiment_test USES_TERMINAL VERBATIM)

# CALCI/P3/SYMBOLIC/1 (exploratory formal generators).
add_executable(booleanstar_calci_p3_symbolic_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_P3_SYMBOLIC_test.cpp")
set_target_properties(booleanstar_calci_p3_symbolic_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_p3_symbolic_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_p3_symbolic_test WATCHGUARD)
add_test(NAME booleanstar_calci_p3_symbolic COMMAND booleanstar_calci_p3_symbolic_test)
set_tests_properties(booleanstar_calci_p3_symbolic PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;P3;symbolic;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_P3_SYMBOLIC
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_p3_symbolic$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_p3_symbolic_test USES_TERMINAL VERBATIM)

# SUPERMATHALONGA/1 (exploratory, fifteen scalar residual layers).
add_executable(supermathalonga_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/SUPERMATHALONGA_test.cpp")
set_target_properties(supermathalonga_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(supermathalonga_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(supermathalonga_test WATCHGUARD)
add_test(NAME supermathalonga COMMAND supermathalonga_test)
set_tests_properties(supermathalonga PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;P3;SUPERMATHALONGA;native" TIMEOUT 120)
add_custom_target(SUPERMATHALONGA
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^supermathalonga$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS supermathalonga_test USES_TERMINAL VERBATIM)

# RAMEN/BUNTING/1 (exploratory numerator projection).
add_executable(booleanstar_calci_ramen_bunting_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_RAMEN_BUNTING_test.cpp")
set_target_properties(booleanstar_calci_ramen_bunting_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_ramen_bunting_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_ramen_bunting_test WATCHGUARD)
add_test(NAME booleanstar_calci_ramen_bunting COMMAND booleanstar_calci_ramen_bunting_test)
set_tests_properties(booleanstar_calci_ramen_bunting PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;RAMEN;BUNTING;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_RAMEN_BUNTING
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_ramen_bunting$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_ramen_bunting_test USES_TERMINAL VERBATIM)

# BREBAKING/LADDERDI/1 (full-width unsigned limbs).
add_executable(booleanstar_calci_brebaking_ladderdi_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_BREBAKING_LADDERDI_test.cpp")
set_target_properties(booleanstar_calci_brebaking_ladderdi_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_brebaking_ladderdi_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_brebaking_ladderdi_test WATCHGUARD)
add_test(NAME booleanstar_calci_brebaking_ladderdi COMMAND booleanstar_calci_brebaking_ladderdi_test)
set_tests_properties(booleanstar_calci_brebaking_ladderdi PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;BREBAKING;LADDERDI;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_BREBAKING_LADDERDI
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_brebaking_ladderdi$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_brebaking_ladderdi_test USES_TERMINAL VERBATIM)

# RAMEN/LADDERDI/DIVISION/1 (full-width unsigned operands).
add_executable(booleanstar_calci_ladderdi_ramen_division_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_LADDERDI_RAMEN_DIVISION_test.cpp")
set_target_properties(booleanstar_calci_ladderdi_ramen_division_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_ladderdi_ramen_division_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_ladderdi_ramen_division_test WATCHGUARD)
add_test(NAME booleanstar_calci_ladderdi_ramen_division COMMAND booleanstar_calci_ladderdi_ramen_division_test)
set_tests_properties(booleanstar_calci_ladderdi_ramen_division PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;RAMEN;LADDERDI;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_LADDERDI_RAMEN_DIVISION
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_ladderdi_ramen_division$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_ladderdi_ramen_division_test USES_TERMINAL VERBATIM)

# LADDERDI/MULTIPLY/1 (full widening unsigned products).
add_executable(booleanstar_calci_ladderdi_multiplication_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/BOOLEANSTAR_CALCI_LADDERDI_MULTIPLICATION_test.cpp")
set_target_properties(booleanstar_calci_ladderdi_multiplication_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(booleanstar_calci_ladderdi_multiplication_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(booleanstar_calci_ladderdi_multiplication_test WATCHGUARD)
add_test(NAME booleanstar_calci_ladderdi_multiplication COMMAND booleanstar_calci_ladderdi_multiplication_test)
set_tests_properties(booleanstar_calci_ladderdi_multiplication PROPERTIES
  LABELS "BOOLEANSTAR;CALCI;BREBAKING;LADDERDI;native" TIMEOUT 120)
add_custom_target(BOOLEANSTAR_CALCI_LADDERDI_MULTIPLICATION
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^booleanstar_calci_ladderdi_multiplication$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS booleanstar_calci_ladderdi_multiplication_test USES_TERMINAL VERBATIM)

# TASKMASTER/1 (single-owner ALIVE128, 4094 layers).
add_executable(schedule_integrity_taskmaster_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/SCHEDULE_INTEGRITY_TASKMASTER_test.cpp")
set_target_properties(schedule_integrity_taskmaster_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(schedule_integrity_taskmaster_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(schedule_integrity_taskmaster_test WATCHGUARD)
add_test(NAME schedule_integrity_taskmaster COMMAND schedule_integrity_taskmaster_test)
set_tests_properties(schedule_integrity_taskmaster PROPERTIES
  LABELS "ENGINE;TASKMASTER;ALIVE128;native" TIMEOUT 120)
add_custom_target(SCHEDULE_INTEGRITY_TASKMASTER
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^schedule_integrity_taskmaster$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS schedule_integrity_taskmaster_test USES_TERMINAL VERBATIM)

# PHYSIOLOGY/RECYCLER/1 (abstract capacity, TASKMASTER integration).
add_executable(gutbiome_colon_recycler_homeostasis_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/GUTBIOME_COLON_RECYCLER_HOMEOSTASIS_test.cpp")
set_target_properties(gutbiome_colon_recycler_homeostasis_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(gutbiome_colon_recycler_homeostasis_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(gutbiome_colon_recycler_homeostasis_test WATCHGUARD)
add_test(NAME gutbiome_colon_recycler_homeostasis COMMAND gutbiome_colon_recycler_homeostasis_test)
set_tests_properties(gutbiome_colon_recycler_homeostasis PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;RECYCLER;TASKMASTER;native" TIMEOUT 120)
add_custom_target(GUTBIOME_COLON_RECYCLER_HOMEOSTASIS
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^gutbiome_colon_recycler_homeostasis$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS gutbiome_colon_recycler_homeostasis_test USES_TERMINAL VERBATIM)

# WHOLE_BODY/1 (twelve service classes, one global scheduler).
add_executable(physiology_whole_body_taskmaster_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/PHYSIOLOGY_WHOLE_BODY_TASKMASTER_test.cpp")
set_target_properties(physiology_whole_body_taskmaster_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(physiology_whole_body_taskmaster_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(physiology_whole_body_taskmaster_test WATCHGUARD)
add_test(NAME physiology_whole_body_taskmaster COMMAND physiology_whole_body_taskmaster_test)
set_tests_properties(physiology_whole_body_taskmaster PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;WHOLE_BODY;TASKMASTER;native" TIMEOUT 120)
add_custom_target(PHYSIOLOGY_WHOLE_BODY_TASKMASTER
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^physiology_whole_body_taskmaster$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS physiology_whole_body_taskmaster_test USES_TERMINAL VERBATIM)

# CELL_METABOLISM/1 (execution credits and generation-bound recycling).
add_executable(physiology_mitochondria_lysosome_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/PHYSIOLOGY_MITOCHONDRIA_LYSOSOME_test.cpp")
set_target_properties(physiology_mitochondria_lysosome_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(physiology_mitochondria_lysosome_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(physiology_mitochondria_lysosome_test WATCHGUARD)
add_test(NAME physiology_mitochondria_lysosome COMMAND physiology_mitochondria_lysosome_test)
set_tests_properties(physiology_mitochondria_lysosome PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;CELL_METABOLISM;native" TIMEOUT 120)
add_custom_target(PHYSIOLOGY_MITOCHONDRIA_LYSOSOME
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^physiology_mitochondria_lysosome$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS physiology_mitochondria_lysosome_test USES_TERMINAL VERBATIM)

# CELLULAR_INTEGRITY/1 (existing evidence observers and metabolic custody).
add_executable(physiology_cellular_integrity_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/PHYSIOLOGY_CELLULAR_INTEGRITY_test.cpp")
set_target_properties(physiology_cellular_integrity_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(physiology_cellular_integrity_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(physiology_cellular_integrity_test WATCHGUARD)
add_test(NAME physiology_cellular_integrity COMMAND physiology_cellular_integrity_test)
set_tests_properties(physiology_cellular_integrity PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;CELLULAR_INTEGRITY;COREAO;native" TIMEOUT 120)
add_custom_target(PHYSIOLOGY_CELLULAR_INTEGRITY
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^physiology_cellular_integrity$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS physiology_cellular_integrity_test USES_TERMINAL VERBATIM)

# CELLULAR_INTEGRITY/2 (independent byte oracle and positive secretory route).
add_executable(physiology_cellular_payload_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/PHYSIOLOGY_CELLULAR_PAYLOAD_test.cpp")
set_target_properties(physiology_cellular_payload_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(physiology_cellular_payload_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(physiology_cellular_payload_test WATCHGUARD)
add_test(NAME physiology_cellular_payload COMMAND physiology_cellular_payload_test)
set_tests_properties(physiology_cellular_payload PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;CELLULAR_INTEGRITY;GOLGEYE;native" TIMEOUT 120)
add_custom_target(PHYSIOLOGY_CELLULAR_PAYLOAD
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^physiology_cellular_payload$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS physiology_cellular_payload_test USES_TERMINAL VERBATIM)

# THYROID/1 (advisory controller, synthetic closed-loop qualification).
add_executable(physiology_thyroid_regulation_test
  "${CMAKE_CURRENT_LIST_DIR}/../tests/PHYSIOLOGY_THYROID_REGULATION_test.cpp")
set_target_properties(physiology_thyroid_regulation_test PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(physiology_thyroid_regulation_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(physiology_thyroid_regulation_test WATCHGUARD)
add_test(NAME physiology_thyroid_regulation COMMAND physiology_thyroid_regulation_test)
set_tests_properties(physiology_thyroid_regulation PROPERTIES
  LABELS "ENGINE;PHYSIOLOGY;THYROID;native" TIMEOUT 120)
add_custom_target(PHYSIOLOGY_THYROID_REGULATION
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^physiology_thyroid_regulation$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
  DEPENDS physiology_thyroid_regulation_test USES_TERMINAL VERBATIM)

# OCTADI-G-NATIVE-002: local canonical input, independent known answers.
add_executable(octadi_g_native_test "${CMAKE_CURRENT_LIST_DIR}/../tests/OCTADI_G_NATIVE_test.cpp")
set_target_properties(octadi_g_native_test PROPERTIES CXX_STANDARD 20
  CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(octadi_g_native_test PRIVATE /O2 /W4 /permissive-)
target_link_libraries(octadi_g_native_test PRIVATE kernel32)
add_dependencies(octadi_g_native_test WATCHGUARD)
add_test(NAME octadi_g_native COMMAND octadi_g_native_test
  "${CMAKE_CURRENT_LIST_DIR}/../pentadi/PentaDiC11BranchRecords.reference.tsv")
set_tests_properties(octadi_g_native PROPERTIES LABELS "OCTADI;IRON;native" TIMEOUT 120)
add_custom_target(OCTADI_G_NATIVE
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^octadi_g_native$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" DEPENDS octadi_g_native_test USES_TERMINAL VERBATIM)

# G-SHARP/1: exhaustive byte-domain qualification and independent CHEEK.
add_executable(octadi_g_sharp_test "${CMAKE_CURRENT_LIST_DIR}/../tests/OCTADI_G_SHARP_test.cpp")
set_target_properties(octadi_g_sharp_test PROPERTIES CXX_STANDARD 20
  CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(octadi_g_sharp_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(octadi_g_sharp_test WATCHGUARD)
add_test(NAME octadi_g_sharp COMMAND octadi_g_sharp_test)
set_tests_properties(octadi_g_sharp PROPERTIES LABELS "OCTADI;G_SHARP;CHEEK;native" TIMEOUT 120)
add_custom_target(OCTADI_G_SHARP
  COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>"
    --output-on-failure --no-tests=error -V -R "^octadi_g_sharp$"
  WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" DEPENDS octadi_g_sharp_test USES_TERMINAL VERBATIM)

add_executable(aerodyne_throwing_239_test "${CMAKE_CURRENT_LIST_DIR}/../tests/AERODYNE_THROWING_239_test.cpp")
set_target_properties(aerodyne_throwing_239_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(aerodyne_throwing_239_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(aerodyne_throwing_239_test WATCHGUARD)
add_test(NAME aerodyne_throwing_239 COMMAND aerodyne_throwing_239_test)
set_tests_properties(aerodyne_throwing_239 PROPERTIES LABELS "PHYSICS;AERODYNE;native" TIMEOUT 120)
add_custom_target(AERODYNE_THROWING_239 COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>" --output-on-failure --no-tests=error -V -R "^aerodyne_throwing_239$" WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" DEPENDS aerodyne_throwing_239_test USES_TERMINAL VERBATIM)

add_executable(aerodyne_convergence_239_test "${CMAKE_CURRENT_LIST_DIR}/../tests/AERODYNE_CONVERGENCE_239_test.cpp")
set_target_properties(aerodyne_convergence_239_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(aerodyne_convergence_239_test PRIVATE /O2 /W4 /permissive-)
add_dependencies(aerodyne_convergence_239_test WATCHGUARD)
add_test(NAME aerodyne_convergence_239 COMMAND aerodyne_convergence_239_test)
set_tests_properties(aerodyne_convergence_239 PROPERTIES LABELS "PHYSICS;AERODYNE;native" TIMEOUT 120)
add_custom_target(AERODYNE_CONVERGENCE_239 COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>" --output-on-failure --no-tests=error -V -R "^aerodyne_convergence_239$" WORKING_DIRECTORY "${CMAKE_BINARY_DIR}" DEPENDS aerodyne_convergence_239_test USES_TERMINAL VERBATIM)
