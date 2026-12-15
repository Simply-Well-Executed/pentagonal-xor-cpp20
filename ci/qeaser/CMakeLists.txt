# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
# Exact local qualification pin; no download or tool substitution.
if(NOT CMAKE_VERSION STREQUAL "3.30.0")
  message(FATAL_ERROR "QEASER|HOLD|cmake_version_mismatch|expected=3.30.0|actual=${CMAKE_VERSION}")
endif()
if(NOT CMAKE_HOST_WIN32)
  message(FATAL_ERROR "QEASER|HOLD|native_Windows_MSVC_only")
endif()
project(QEASERQualification LANGUAGES CXX)
if(NOT MSVC OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message(FATAL_ERROR "QEASER|HOLD|native_MSVC_only")
endif()
enable_testing()
foreach(station IN ITEMS JUCHE HEMI QAEASER)
  add_executable(${station}_fixture ../../shared/${station}_fixture.cpp)
  add_test(NAME ${station}_fixture COMMAND ${station}_fixture)
endforeach()
add_executable(qeaser_test ../../tests/QEASER_test.cpp)
add_executable(memorygon_sparse_test ../../tests/GLONASS_MEMORYGON_SPARSE_test.cpp)
add_test(NAME QEASER_end_to_end COMMAND qeaser_test)
add_test(NAME MEMORYGON_sparse_regression COMMAND memorygon_sparse_test)
foreach(t IN ITEMS JUCHE_fixture HEMI_fixture QAEASER_fixture qeaser_test memorygon_sparse_test)
  set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(${t} PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
endforeach()
add_custom_target(QEASER_QUALIFICATION DEPENDS JUCHE_fixture HEMI_fixture QAEASER_fixture qeaser_test memorygon_sparse_test)

# Native user-mode executable, no physical printer dispatch.
add_executable(PRINTEXAS_QEASER_native ../../tools/PRINTEXAS_QEASER_native.cpp)
set_target_properties(PRINTEXAS_QEASER_native PROPERTIES
  CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(PRINTEXAS_QEASER_native PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_dependencies(QEASER_QUALIFICATION PRINTEXAS_QEASER_native)

# Full-domain runtime regression; preserve the existing five-test inventory.
add_executable(sungmistar_full_domain_test ../../tests/SUNGMISTAR_full_domain_test.cpp)
set_target_properties(sungmistar_full_domain_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_full_domain_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_full_domain COMMAND sungmistar_full_domain_test)
set_tests_properties(SUNGMISTAR_full_domain PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_full_domain_test)

# HUALAO model qualification, not a substitute for actual UI testing.
add_executable(glonass_max_accessability_test ../../tests/GLONASS_MAX_ACCESSABILITY_test.cpp)
set_target_properties(glonass_max_accessability_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(glonass_max_accessability_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME GLONASS_MAX_ACCESSABILITY_model COMMAND glonass_max_accessability_test)
set_tests_properties(GLONASS_MAX_ACCESSABILITY_model PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION glonass_max_accessability_test)

# Q99 virtual descriptor queue regression, not physical printer qualification.
add_executable(printtexas_q99_test ../../tests/PRINTEXAS_Q99_test.cpp)
set_target_properties(printtexas_q99_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_q99_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_Q99 COMMAND printtexas_q99_test)
set_tests_properties(PRINTEXAS_Q99 PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_q99_test)

# R01 checkpoint verification only; recovery admission remains HOLD.
add_executable(printtexas_q_replay_test ../../tests/PRINTEXAS_Q_REPLAY_test.cpp)
set_target_properties(printtexas_q_replay_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_q_replay_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_Q_REPLAY COMMAND printtexas_q_replay_test)
set_tests_properties(PRINTEXAS_Q_REPLAY PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_q_replay_test)

# R02 checkpoint verification only; no recovery or physical output admission.
add_executable(printtexas_q_replay_r02_test ../../tests/PRINTEXAS_Q_REPLAY_R02_test.cpp)
set_target_properties(printtexas_q_replay_r02_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_q_replay_r02_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_Q_REPLAY_R02 COMMAND printtexas_q_replay_r02_test)
set_tests_properties(PRINTEXAS_Q_REPLAY_R02 PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_q_replay_r02_test)

# R03 payload-bound checkpoint verification, not authenticated recovery.
add_executable(printtexas_q_replay_r03_test ../../tests/PRINTEXAS_Q_REPLAY_R03_test.cpp)
set_target_properties(printtexas_q_replay_r03_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_q_replay_r03_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_Q_REPLAY_R03 COMMAND printtexas_q_replay_r03_test)
set_tests_properties(PRINTEXAS_Q_REPLAY_R03 PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_q_replay_r03_test)

# In-memory exact payload custody; no durable or physical output qualification.
add_executable(printtexas_q_payload_store_test ../../tests/PRINTEXAS_Q_PAYLOAD_STORE_test.cpp)
set_target_properties(printtexas_q_payload_store_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_q_payload_store_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_Q_PAYLOAD_STORE COMMAND printtexas_q_payload_store_test)
set_tests_properties(PRINTEXAS_Q_PAYLOAD_STORE PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_q_payload_store_test)

# YORKiNG reversible candidate regression; no security or performance claim.
add_executable(printtexas_pfx_yorking_test ../../tests/PRINTEXAS_PFX_YORKiNG_test.cpp)
set_target_properties(printtexas_pfx_yorking_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_pfx_yorking_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_PFX_YORKiNG COMMAND printtexas_pfx_yorking_test)
set_tests_properties(PRINTEXAS_PFX_YORKiNG PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_pfx_yorking_test)

# Paired synthetic P-channel comparison, not a general codec benchmark.
add_executable(printtexas_pfx_yorking_comparator ../../tests/PRINTEXAS_PFX_YORKiNG_comparator.cpp)
set_target_properties(printtexas_pfx_yorking_comparator PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_pfx_yorking_comparator PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_PFX_YORKiNG_comparator COMMAND printtexas_pfx_yorking_comparator)
set_tests_properties(PRINTEXAS_PFX_YORKiNG_comparator PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_pfx_yorking_comparator)

# Canonical wire corruption fixtures; native evidence required.
add_executable(printtexas_pfx_yorking_wire_test ../../tests/PRINTEXAS_PFX_YORKiNG_WIRE_test.cpp)
set_target_properties(printtexas_pfx_yorking_wire_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(printtexas_pfx_yorking_wire_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME PRINTEXAS_PFX_YORKiNG_WIRE COMMAND printtexas_pfx_yorking_wire_test)
set_tests_properties(PRINTEXAS_PFX_YORKiNG_WIRE PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION printtexas_pfx_yorking_wire_test)

# SODIUM 5D exact constraint qualification; no release promotion.
add_executable(sodium_5d_silverhand_test ../../tests/SODIUM_5D_SILVERHAND_test.cpp)
set_target_properties(sodium_5d_silverhand_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sodium_5d_silverhand_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SODIUM_5D_SILVERHAND COMMAND sodium_5d_silverhand_test)
set_tests_properties(SODIUM_5D_SILVERHAND PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sodium_5d_silverhand_test)

# LOT00-ILI-001 additive frozen UTF-8 corpus; existing witnesses preserved.
add_executable(sungmistar_lot00_ili_test ../../tests/SUNGMISTAR_LOT00_ILI_test.cpp)
set_target_properties(sungmistar_lot00_ili_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_lot00_ili_test PRIVATE /O2 /W4 /permissive- /utf-8 /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_LOT00_ILI COMMAND sungmistar_lot00_ili_test)
set_tests_properties(SUNGMISTAR_LOT00_ILI PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_lot00_ili_test)

# LOT00-IłI-002: case identity discrimination, additive successor.
add_executable(sungmistar_lot00_ili_identity_test ../../tests/SUNGMISTAR_LOT00_ILI_identity_test.cpp)
set_target_properties(sungmistar_lot00_ili_identity_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_lot00_ili_identity_test PRIVATE /O2 /W4 /permissive- /utf-8 /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_LOT00_ILI_identity COMMAND sungmistar_lot00_ili_identity_test)
set_tests_properties(SUNGMISTAR_LOT00_ILI_identity PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_lot00_ili_identity_test)

# LOT00-IłI-003: nine repeated laps, golden coordinate and checksum-collision witnesses.
add_executable(sungmistar_lot00_ili_nine_lap_test ../../tests/SUNGMISTAR_LOT00_ILI_nine_lap_test.cpp)
set_target_properties(sungmistar_lot00_ili_nine_lap_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_lot00_ili_nine_lap_test PRIVATE /O2 /W4 /permissive- /utf-8 /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_LOT00_ILI_nine_lap COMMAND sungmistar_lot00_ili_nine_lap_test)
set_tests_properties(SUNGMISTAR_LOT00_ILI_nine_lap PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_lot00_ili_nine_lap_test)

# LOT00-IłI-004: exhaustive single-byte fault and buffer boundary regression.
add_executable(sungmistar_lot00_ili_fault_matrix_test ../../tests/SUNGMISTAR_LOT00_ILI_fault_matrix_test.cpp)
set_target_properties(sungmistar_lot00_ili_fault_matrix_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_lot00_ili_fault_matrix_test PRIVATE /O2 /W4 /permissive- /utf-8 /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_LOT00_ILI_fault_matrix COMMAND sungmistar_lot00_ili_fault_matrix_test)
set_tests_properties(SUNGMISTAR_LOT00_ILI_fault_matrix PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_lot00_ili_fault_matrix_test)

# LOT00-IłI-005: final pitstop rejection atomicity and canary custody.
add_executable(sungmistar_lot00_ili_custody_test ../../tests/SUNGMISTAR_LOT00_ILI_custody_test.cpp)
set_target_properties(sungmistar_lot00_ili_custody_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(sungmistar_lot00_ili_custody_test PRIVATE /O2 /W4 /permissive- /utf-8 /constexpr:steps10000000)
add_test(NAME SUNGMISTAR_LOT00_ILI_custody COMMAND sungmistar_lot00_ili_custody_test)
set_tests_properties(SUNGMISTAR_LOT00_ILI_custody PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION sungmistar_lot00_ili_custody_test)

# SILVERTHREAD DYNASTIC ORB9D: custom display routing, not ancestry inference.
add_executable(glonass_dynastic_orb9d_test ../../tests/GLONASS_DYNASTIC_ORB9D_test.cpp)
set_target_properties(glonass_dynastic_orb9d_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(glonass_dynastic_orb9d_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME GLONASS_DYNASTIC_ORB9D COMMAND glonass_dynastic_orb9d_test)
set_tests_properties(GLONASS_DYNASTIC_ORB9D PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION glonass_dynastic_orb9d_test)

# RULIEJEWELIE: exact quarter cells and rainbow display model.
add_executable(ruliejewelie_test ../../tests/RULIEJEWELIE_test.cpp)
set_target_properties(ruliejewelie_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(ruliejewelie_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME RULIEJEWELIE COMMAND ruliejewelie_test)
set_tests_properties(RULIEJEWELIE PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION ruliejewelie_test)

# CHRISTINEDLONGA: exact quarter measurement and symbolic fold recovery.
add_executable(christinedlonga_test ../../tests/CHRISTINEDLONGA_test.cpp)
set_target_properties(christinedlonga_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(christinedlonga_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME CHRISTINEDLONGA COMMAND christinedlonga_test)
set_tests_properties(CHRISTINEDLONGA PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION christinedlonga_test)

# GLONASS GRIDMAPPING: decimal rollerpin and typed spatial addressing.
add_executable(glonass_gridmapping_test ../../tests/GLONASS_GRIDMAPPING_test.cpp)
set_target_properties(glonass_gridmapping_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(glonass_gridmapping_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME GLONASS_GRIDMAPPING COMMAND glonass_gridmapping_test)
set_tests_properties(GLONASS_GRIDMAPPING PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION glonass_gridmapping_test)

# TOOTIFRUITIRUBIJEWELA and economic ORB9D.
add_executable(tootifruiti_orb9d_test ../../tests/TOOTIFRUITI_ORB9D_test.cpp)
set_target_properties(tootifruiti_orb9d_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(tootifruiti_orb9d_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME TOOTIFRUITI_ORB9D COMMAND tootifruiti_orb9d_test)
set_tests_properties(TOOTIFRUITI_ORB9D PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION tootifruiti_orb9d_test)

# RAINBOWSTAR through RAINBOWCHASESTAR, 1D-5D.
add_executable(rainbowstar_test ../../tests/RAINBOWSTAR_test.cpp)
set_target_properties(rainbowstar_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(rainbowstar_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME RAINBOWSTAR COMMAND rainbowstar_test)
set_tests_properties(RAINBOWSTAR PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION rainbowstar_test)

# RAINBOW64 / STICKYSLIDINGLONGA bounded INFINITI chase.
add_executable(stickyslidinglonga_test ../../tests/STICKYSLIDINGLONGA_test.cpp)
set_target_properties(stickyslidinglonga_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(stickyslidinglonga_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME STICKYSLIDINGLONGA COMMAND stickyslidinglonga_test)
set_tests_properties(STICKYSLIDINGLONGA PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION stickyslidinglonga_test)

# REMBEICYCLIN / QUACKSTAR / MPEGd independent drawing superspool.
add_executable(mpegd_test ../../tests/MPEGd_test.cpp)
set_target_properties(mpegd_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(mpegd_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME MPEGd COMMAND mpegd_test)
set_tests_properties(MPEGd PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION mpegd_test)

# INDEXTER logical time and typed prefix custody; native evidence HOLD.
add_executable(indexter_test ../../tests/INDEXTER_test.cpp)
set_target_properties(indexter_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(indexter_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME INDEXTER COMMAND indexter_test)
add_dependencies(QEASER_QUALIFICATION indexter_test)

# RM704 regular event candidate, no native receipt yet.
add_executable(suminstar_regular_test ../../tests/SUMINSTAR_REGULAR_test.cpp)
set_target_properties(suminstar_regular_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(suminstar_regular_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SUMINSTAR_REGULAR COMMAND suminstar_regular_test)
add_dependencies(QEASER_QUALIFICATION suminstar_regular_test)

# VOLATILE single-owner RAM model; no concurrency or persistence qualification.
add_executable(suminstar_volatile_test ../../tests/SUMINSTAR_VOLATILE_test.cpp)
set_target_properties(suminstar_volatile_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(suminstar_volatile_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SUMINSTAR_VOLATILE COMMAND suminstar_volatile_test)
add_dependencies(QEASER_QUALIFICATION suminstar_volatile_test)

# INSPO reachability and nine-lane rollback regression; native HOLD.
add_executable(suminstar_inspo_test ../../tests/SUMINSTAR_INSPO_test.cpp)
set_target_properties(suminstar_inspo_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(suminstar_inspo_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SUMINSTAR_INSPO COMMAND suminstar_inspo_test)
set_tests_properties(SUMINSTAR_INSPO PROPERTIES RUN_SERIAL TRUE TIMEOUT 300)
add_dependencies(QEASER_QUALIFICATION suminstar_inspo_test)

# ZODIARA LOT03: native evidence HOLD.
add_executable(zodiara_lot03_test ../../tests/ZODIARA_LOT03_test.cpp)
set_target_properties(zodiara_lot03_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(zodiara_lot03_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ZODIARA_LOT03 COMMAND zodiara_lot03_test)
add_dependencies(QEASER_QUALIFICATION zodiara_lot03_test)

# ZODIARA LOT04: query execution and answer verification; native HOLD.
add_executable(zodiara_lot04_test ../../tests/ZODIARA_LOT04_test.cpp)
set_target_properties(zodiara_lot04_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(zodiara_lot04_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ZODIARA_LOT04 COMMAND zodiara_lot04_test)
add_dependencies(QEASER_QUALIFICATION zodiara_lot04_test)

# Uppercase I-Lstroke-I JOINER constellation; native evidence HOLD.
add_executable(ili_joiner_test ../../tests/ILI_JOINER_test.cpp)
set_target_properties(ili_joiner_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(ili_joiner_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ILI_JOINER COMMAND ili_joiner_test)
add_dependencies(QEASER_QUALIFICATION ili_joiner_test)

# ALLISEE FEARYAMID presentation and bounded binary objects; native HOLD.
add_executable(allisee_test ../../tests/ALLISEE_test.cpp)
set_target_properties(allisee_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE COMMAND allisee_test)
add_dependencies(QEASER_QUALIFICATION allisee_test)

# LOT22 diagnostic mirror; no operational voting or native evidence.
add_executable(allisee_mirror_test ../../tests/ALLISEE_BOOLEANSTAR_MIRROR_test.cpp)
set_target_properties(allisee_mirror_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_mirror_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE_BOOLEANSTAR_MIRROR COMMAND allisee_mirror_test)
add_dependencies(QEASER_QUALIFICATION allisee_mirror_test)

# LOT23 staged PAR repair, native evidence HOLD.
add_executable(shadedledger_test ../../tests/SHADEDLEDGER_test.cpp)
set_target_properties(shadedledger_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(shadedledger_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SHADEDLEDGER COMMAND shadedledger_test)
add_dependencies(QEASER_QUALIFICATION shadedledger_test)

# ONE LOT partition custody, native evidence HOLD.
add_executable(silverline_one_lot_test ../../tests/SILVERLINE_ONE_LOT_test.cpp)
set_target_properties(silverline_one_lot_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(silverline_one_lot_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SILVERLINE_ONE_LOT COMMAND silverline_one_lot_test)
add_dependencies(QEASER_QUALIFICATION silverline_one_lot_test)

# LOT21: mock sender only in CTest; native library has no automatic entry point.
add_executable(allisee_lot21_test ../../tests/ALLISEE_LOT21_test.cpp)
add_library(allisee_lot21_native STATIC ../../native/ALLISEE_LOT21_WAL.cpp ../../native/ALLISEE_WIN11_RAW.cpp)
target_link_libraries(allisee_lot21_native PRIVATE Winspool)
foreach(t IN ITEMS allisee_lot21_test allisee_lot21_native)
  set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(${t} PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
endforeach()
add_test(NAME ALLISEE_LOT21 COMMAND allisee_lot21_test)
add_dependencies(QEASER_QUALIFICATION allisee_lot21_test allisee_lot21_native)

add_executable(allisee_lot21_replica_test ../../tests/ALLISEE_LOT21_REPLICA_test.cpp)
set_target_properties(allisee_lot21_replica_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_lot21_replica_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE_LOT21_REPLICA COMMAND allisee_lot21_replica_test)
add_dependencies(QEASER_QUALIFICATION allisee_lot21_replica_test)

add_executable(allisee_lot21_replicated_store_test ../../tests/ALLISEE_LOT21_REPLICATED_STORE_test.cpp)
set_target_properties(allisee_lot21_replicated_store_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_lot21_replicated_store_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE_LOT21_REPLICATED_STORE COMMAND allisee_lot21_replicated_store_test)
add_dependencies(QEASER_QUALIFICATION allisee_lot21_replicated_store_test)

add_executable(allisee_lot21_recovery_view_test ../../tests/ALLISEE_LOT21_RECOVERY_VIEW_test.cpp)
set_target_properties(allisee_lot21_recovery_view_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_lot21_recovery_view_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE_LOT21_RECOVERY_VIEW COMMAND allisee_lot21_recovery_view_test)
add_dependencies(QEASER_QUALIFICATION allisee_lot21_recovery_view_test)

add_executable(allisee_qject_objects_test ../../tests/ALLISEE_QJECT_OBJECTS_test.cpp)
set_target_properties(allisee_qject_objects_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(allisee_qject_objects_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME ALLISEE_QJECT_OBJECTS COMMAND allisee_qject_objects_test)
add_dependencies(QEASER_QUALIFICATION allisee_qject_objects_test)

add_executable(science_object_test ../../tests/SCIENCE_OBJECT_test.cpp)
set_target_properties(science_object_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(science_object_test PRIVATE /O2 /W4 /permissive- /constexpr:steps10000000)
add_test(NAME SCIENCE_OBJECT COMMAND science_object_test)
add_dependencies(QEASER_QUALIFICATION science_object_test)
