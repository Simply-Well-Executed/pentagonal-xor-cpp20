# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
#
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
#
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

# Copr.© 2026 by PAUL ALLEN CHEEK mailto:mail@pcheek.com C5824
# 
# Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted.
# 
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.23)
# PR #32 current compiler policy: fail before project() for named Clang
# drivers and native Apple/OpenBSD hosts without an approved alternative.
# Compiler identity is checked again after detection to catch renamed binaries.
if(APPLE OR CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin" OR
   CMAKE_HOST_SYSTEM_NAME STREQUAL "OpenBSD")
  message(FATAL_ERROR "TOOLCHAIN|HOLD|native_apple_openbsd_no_approved_nonclang_compiler")
endif()
if((DEFINED CMAKE_CXX_COMPILER AND CMAKE_CXX_COMPILER MATCHES "[Cc][Ll][Aa][Nn][Gg]") OR
   (DEFINED ENV{CXX} AND "$ENV{CXX}" MATCHES "[Cc][Ll][Aa][Nn][Gg]"))
  message(FATAL_ERROR "TOOLCHAIN|HOLD|clang_compiler_prohibited")
endif()
project(PentagonalXOR VERSION 0.2.0 LANGUAGES CXX)
# PR #32 native MSVC-only (clang-cl is NOT MSVC).
if(NOT CMAKE_HOST_WIN32 OR NOT MSVC OR
   NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message(FATAL_ERROR "TOOLCHAIN|HOLD|native_MSVC_only")
endif()
# A renamed Clang/AppleClang driver must not bypass the path gate.
if(CMAKE_CXX_COMPILER_ID MATCHES "^(Clang|AppleClang)$")
  message(FATAL_ERROR "TOOLCHAIN|HOLD|clang_family_compiler_prohibited")
endif()

# ISO C++20, strict O2 optimization (no O0/O3).
# Historical O3 evidence remains in Git history, never relabeled.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION OFF)
if(CMAKE_SYSTEM_NAME STREQUAL "OpenBSD" OR APPLE)
  message(FATAL_ERROR "TOOLCHAIN|HOLD|no_approved_native_compiler_for_target")
endif()
foreach(_config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
  if(MSVC)
    set(CMAKE_CXX_FLAGS_${_config} "/MD /O2 /DNDEBUG" CACHE STRING "MSVC optimized O2" FORCE)
  else()
    set(CMAKE_CXX_FLAGS_${_config} "-O2 -DNDEBUG" CACHE STRING "Native compiler optimized O2" FORCE)
  endif()
endforeach()

# Apply actionable diagnostics across ALL configurations and C++ targets.
if(MSVC)
  add_compile_options($<$<COMPILE_LANGUAGE:CXX>:/W4>
                      $<$<COMPILE_LANGUAGE:CXX>:/permissive->)
else()
  add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Wall>
                      $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
                      $<$<COMPILE_LANGUAGE:CXX>:-Wpedantic>)
endif()


# Produce usable debug symbols even in optimized Release builds.
# MSVC PDBs are distributable outputs of this project, not the compiler itself.
if(MSVC)
    add_compile_options(/Zi)
    add_link_options(/DEBUG:FULL)
else()
    add_compile_options(-g)
endif()

# Cross-platform STD-free core packaging. The legacy application and
# experiments remain available with the explicit OFF setting. Core-only builds
# compile one ISO C++20 object and create a native static archive, without any
# STL source includes, C++ runtime link step, network fetch or executable tests.
# REDUX/1: project-local STD-free C++20 header library.
add_library(REDUX INTERFACE)
target_include_directories(REDUX INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/shared>
  $<INSTALL_INTERFACE:include/swe>)
target_compile_features(REDUX INTERFACE cxx_std_20)
install(FILES shared/redux.hpp shared/ariari.hpp DESTINATION include/swe)
# LCD/1: independent namespace-free exact quotient libram.
add_library(LCD INTERFACE)
target_include_directories(LCD INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/shared>
  $<INSTALL_INTERFACE:include/swe>)
target_compile_features(LCD INTERFACE cxx_std_20)
install(FILES shared/LCD.hpp shared/TALON.hpp DESTINATION include/swe)

add_library(ARIARI INTERFACE)
target_link_libraries(ARIARI INTERFACE REDUX)
target_compile_features(ARIARI INTERFACE cxx_std_20)

# WATCHGUARD root build dependency; runtime adapters are explicit.
add_library(WATCHGUARD STATIC shared/WATCHGUARD.cpp shared/SWEATER.cpp shared/BAKED.cpp)
target_compile_features(WATCHGUARD PUBLIC cxx_std_20)
target_include_directories(WATCHGUARD PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/shared>
  $<INSTALL_INTERFACE:include/swe>)
target_link_libraries(WATCHGUARD PRIVATE kernel32)
install(TARGETS WATCHGUARD ARCHIVE DESTINATION lib)
install(FILES shared/WATCHGUARD.hpp shared/SWEATER.hpp shared/BAKED.hpp DESTINATION include/swe)
# BAKED source attestation is optional until an independently approved manifest exists.
set(SWE_BAKED_MANIFEST "" CACHE FILEPATH "Externally approved SHA-256 manifest of all tracked source-tree files")
if(SWE_BAKED_MANIFEST)
  find_program(SWE_BAKED_LOCAL_GIT NAMES git REQUIRED)
  add_custom_target(baked_source_integrity
    COMMAND "${CMAKE_COMMAND}" "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
      "-DMANIFEST=${SWE_BAKED_MANIFEST}" "-DGIT=${SWE_BAKED_LOCAL_GIT}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/ci/BAKED_SOURCE.cmake"
    VERBATIM)
  add_dependencies(WATCHGUARD baked_source_integrity)
else()
  message(STATUS "BAKED source attestation: UNQUALIFIED (no approved manifest)")
endif()
function(swe_watchguard_dependencies directory)
  get_property(targets DIRECTORY "${directory}" PROPERTY BUILDSYSTEM_TARGETS)
  foreach(t IN LISTS targets)
    if(NOT t STREQUAL "WATCHGUARD" AND NOT t STREQUAL "baked_source_integrity")
      add_dependencies(${t} WATCHGUARD)
    endif()
  endforeach()
  get_property(children DIRECTORY "${directory}" PROPERTY SUBDIRECTORIES)
  foreach(child IN LISTS children)
    swe_watchguard_dependencies("${child}")
  endforeach()
endfunction()

option(SWE_STD_FREE_CORE_ONLY
  "Build native STD-free Suite plus canonical DecaSigma/TriPi/COREAO/stability headers" OFF)
option(SWE_FRESH_GITBLOB_QUALIFICATION "Enable native FRESH Git blob qualification" OFF)
if(SWE_FRESH_GITBLOB_QUALIFICATION AND SWE_STD_FREE_CORE_ONLY)
  message(FATAL_ERROR "FRESH|HOLD|archive_only_mode_incompatible")
endif()
if(SWE_STD_FREE_CORE_ONLY)
  add_library(swe_std_free_portable_core STATIC
    tests/std_free_portable_probe.cpp)
  target_include_directories(swe_std_free_portable_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include/swe>)
  target_compile_features(swe_std_free_portable_core PUBLIC cxx_std_20)
  set_target_properties(swe_std_free_portable_core PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  install(TARGETS swe_std_free_portable_core ARCHIVE DESTINATION lib)
  install(FILES
    include/pxor_memory.hpp
    include/pentagonal_xor.hpp
    include/pentagonal_suite.hpp
    shared/pentagonal_xor_std_free.h
    shared/deca_sigma.hpp
    shared/tri_pi.hpp
    shared/euler_pi_inverse_square.hpp
    shared/sigma_form_geometry.hpp
    shared/sigma_form_area_q62.hpp
    shared/right_triangle_f123_original.hpp
    shared/f123_eighth_fold_experiment.hpp
    shared/sigma_e_redaxualchoice.hpp
    shared/sigma_f_redaxualchoice.hpp
    shared/four_pyramid_reduxualchoice.hpp
    shared/u_circle_fit.hpp
    shared/minza_topology_incidence.hpp
    shared/xdr_rdx_fold_tork.hpp
    shared/minza_direct_ping_bidi.hpp
    shared/minza_direct_ping_tridi.hpp
    shared/three_geometric_folds.hpp
    shared/rectangloid_primitive_cxx20.hpp
    shared/toolong_q62_core.hpp
    shared/slidingtoolong.hpp
    shared/eulers_jig_canonical.hpp
    shared/coreao.hpp
    shared/ARTISM.hpp
    shared/FORECASTING.hpp
    shared/TOPOLOGY_MODEL.hpp
    shared/THREAD_TOPOLOGY.hpp
    shared/STRINGYTOOLONG_SHINYJEWEL.hpp
    shared/COLLEGE_HOMEWORK_AKA_DIRECTED_DISCOVERY.hpp
    shared/PROCESSOR.hpp
    shared/CORNERSTONE.hpp
    shared/NEAT.hpp
    shared/STANDARDIZATION.hpp
    shared/TIDY.hpp
    shared/SCAFFOLD.hpp
    shared/KUNTING.hpp
    shared/PSYCHOANALYSIS.hpp
    shared/STARS.hpp
    shared/IDEA.hpp
    shared/redux.hpp
    shared/THAILONGA_KREBS.hpp
    shared/RESPIRATION_LAB.hpp
    shared/THAILONZA.hpp
    shared/ALONZ_ROOM.hpp
    shared/THAILONGA.hpp
    shared/JUNGIAN_ROOF.hpp
    shared/THIRD.hpp
    shared/DISCOVERY_LEARNING.hpp
    shared/coreao_gain.hpp
    shared/euler_native.hpp
    shared/coreo_stereo.hpp
    shared/stability10d.hpp
    shared/quantum_operand_lexicon.hpp
    shared/recovery.hpp
    shared/physicals_swimming.hpp
    shared/spherroid.hpp
    shared/physics_lab_geometry.hpp
    shared/physics_lab_formulium.hpp
    DESTINATION include/swe)
  message(STATUS "IRON native STD-free Suite and canonical scalar audits: archive-only, no legacy targets")
  # Archive-only output is not full PRECISION qualification.
  add_custom_target(PRECISION
    COMMAND "${CMAKE_COMMAND}" -E echo "PRECISION|HOLD|archive_only_no_full_validation"
    COMMAND "${CMAKE_COMMAND}" -E false
    VERBATIM)
  swe_watchguard_dependencies("${CMAKE_CURRENT_SOURCE_DIR}")
  return()
endif()

add_executable(pentagonal_xor pentagonal_xor_cpp20.cpp)
target_compile_features(pentagonal_xor PRIVATE cxx_std_20)
set_target_properties(pentagonal_xor PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

if(MSVC)
    target_compile_options(pentagonal_xor PRIVATE /W4 /permissive-)
else()
    target_compile_options(pentagonal_xor PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Optional throughput library and separate benchmark: the established
# five-feature parity executable remains unmodified and retains its test contract.
add_library(swe_pentagonal_xor_throughput INTERFACE)
target_include_directories(swe_pentagonal_xor_throughput INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(swe_pentagonal_xor_throughput INTERFACE cxx_std_20)
# Independent STD-free five-feature CLI, using the canonical original
# parity function. The legacy STL-backed CLI remains for T-CROSS comparison.
if(WIN32 OR APPLE OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(pentagonal_xor_std_free src/parity_std_free_main.cpp)
  target_link_libraries(pentagonal_xor_std_free
    PRIVATE swe_pentagonal_xor_throughput)
  set_target_properties(pentagonal_xor_std_free PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  install(TARGETS pentagonal_xor_std_free RUNTIME DESTINATION bin)
endif()
# Native OS-backed stdout, monotonic time and memory mapping are
# implemented for Windows, Linux and supported macOS. Android uses the core-only archive.
if(WIN32 OR APPLE OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(pentagonal_xor_cli src/main.cpp)
  target_link_libraries(pentagonal_xor_cli PRIVATE swe_pentagonal_xor_throughput)
  set_target_properties(pentagonal_xor_cli PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  install(TARGETS pentagonal_xor_cli RUNTIME DESTINATION bin)
  add_executable(pentagonal_suite_cli src/suite_main.cpp)
  target_link_libraries(pentagonal_suite_cli PRIVATE swe_pentagonal_xor_throughput)
  set_target_properties(pentagonal_suite_cli PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  install(TARGETS pentagonal_suite_cli RUNTIME DESTINATION bin)
else()
  message(STATUS "STD-free throughput CLI: native I/O backend unsupported on this host")
endif()
# Both headers form the self-contained STD-free API; installing only
# pentagonal_xor.hpp would break downstream include resolution.
install(FILES
  include/pentagonal_xor.hpp
  include/pxor_memory.hpp
  include/pentagonal_suite.hpp
  DESTINATION include/swe)
install(FILES shared/quantum_operand_lexicon.hpp DESTINATION include/swe)

# Independently authored 0BSD NiteRex / Web9.X core and native XHTML projection.
# These targets do not claim a complete browser, certificate verification or
# historical archive certification. Keep existing parity and witness APIs intact.
if(WIN32)
  add_executable(niterex_web9x_xhtml src/niterex_web9x_xhtml_renderer.cpp)
  target_include_directories(niterex_web9x_xhtml PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_features(niterex_web9x_xhtml PRIVATE cxx_std_20)
  set_target_properties(niterex_web9x_xhtml PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  install(TARGETS niterex_web9x_xhtml RUNTIME DESTINATION bin)
endif()
install(FILES shared/polarity.hpp shared/toolonga_positive.hpp shared/toolonga_negative.hpp
  shared/commonlaw_marriage.hpp shared/reforging.hpp shared/nullrpc.hpp DESTINATION include/swe)
install(FILES shared/tsar.hpp DESTINATION include/swe)
install(FILES shared/tree_pli_worker.hpp DESTINATION include/swe)
install(FILES shared/INNOVATION.hpp shared/SDLC_VARIABLE_BEST_PRACTICES_MODEL.hpp DESTINATION include/swe)
include(CTest)
install(FILES shared/JUSTICE.hpp shared/POLICEWORK.hpp shared/UNKNOWN_PRESERVED.hpp shared/ICOR.hpp shared/LASAGNA.hpp shared/FORENSIC_SCIENCES.hpp shared/FORENSICS_CIA_NINE.hpp shared/DIGITAL_FORENSICS.hpp shared/HUMAN_QUESTION.hpp shared/SCALPULA.hpp shared/physics_lab_formulium.hpp DESTINATION include/swe)
install(FILES shared/PSYCHOANALYSIS.hpp shared/STARS.hpp shared/IDEA.hpp shared/COMMON_LAW.hpp shared/KUNTING.hpp shared/TIDY.hpp shared/SCAFFOLD.hpp shared/NEAT.hpp shared/STANDARDIZATION.hpp shared/CORNERSTONE.hpp shared/PROCESSOR.hpp shared/COLLEGE_HOMEWORK_AKA_DIRECTED_DISCOVERY.hpp shared/coreao.hpp shared/tri_pi.hpp shared/deca_sigma.hpp shared/redux.hpp DESTINATION include/swe)
# FORECASTING: exact half-unit aesthetic coordinates and provenance.
install(FILES shared/ARTISM.hpp shared/FORECASTING.hpp shared/TOPOLOGY_MODEL.hpp shared/THREAD_TOPOLOGY.hpp DESTINATION include/swe)
install(FILES shared/ARTISM.hpp shared/FORECASTING.hpp shared/TOPOLOGY_MODEL.hpp shared/THREAD_TOPOLOGY.hpp
  shared/STRINGYTOOLONG_SHINYJEWEL.hpp shared/toolong_q62_core.hpp shared/slidingtoolong.hpp shared/eulers_jig_canonical.hpp DESTINATION include/swe)
if(BUILD_TESTING)
    add_executable(forecasting_test tests/forecasting_test.cpp)
    target_compile_features(forecasting_test PRIVATE cxx_std_20)
    add_test(NAME forecasting_centrix_trace COMMAND forecasting_test)
    add_executable(topology_model_test tests/topology_model_test.cpp)
    target_compile_features(topology_model_test PRIVATE cxx_std_20)
    add_test(NAME topology_quaditionary_fielding COMMAND topology_model_test)
    add_executable(thread_topology_test tests/thread_topology_test.cpp)
    target_compile_features(thread_topology_test PRIVATE cxx_std_20)
    add_test(NAME thread_topology_999 COMMAND thread_topology_test)
    add_executable(dragon_bite_test tests/dragon_bite_test.cpp)
    target_compile_features(dragon_bite_test PRIVATE cxx_std_20)
    add_test(NAME dragon_bite_equal_representations COMMAND dragon_bite_test)
    add_executable(directed_discovery_test tests/directed_discovery_test.cpp)
    target_compile_features(directed_discovery_test PRIVATE cxx_std_20)
    add_test(NAME directed_discovery_core_clock COMMAND directed_discovery_test)
    add_executable(processor_test tests/processor_test.cpp)
    target_compile_features(processor_test PRIVATE cxx_std_20)
    add_test(NAME processor_clock_coreao_airgap COMMAND processor_test)
    add_executable(cornerstone_test tests/cornerstone_test.cpp)
    target_compile_features(cornerstone_test PRIVATE cxx_std_20)
    add_test(NAME cornerstone_frequency_natural_queue COMMAND cornerstone_test)
    add_executable(neat_test tests/neat_test.cpp)
    target_compile_features(neat_test PRIVATE cxx_std_20)
    add_test(NAME neat_evidence_review COMMAND neat_test)
    add_executable(tidy_test tests/tidy_test.cpp)
    target_compile_features(tidy_test PRIVATE cxx_std_20)
    add_test(NAME tidy_study_plan COMMAND tidy_test)
    add_executable(scaffold_test tests/scaffold_test.cpp)
    target_compile_features(scaffold_test PRIVATE cxx_std_20)
    add_test(NAME scaffold_cornerstone_dependencies COMMAND scaffold_test)
    add_executable(kunting_test tests/kunting_test.cpp)
    target_compile_features(kunting_test PRIVATE cxx_std_20)
    add_test(NAME kunting_practicum_review COMMAND kunting_test)
    add_executable(stars_test tests/stars_test.cpp)
    target_compile_features(stars_test PRIVATE cxx_std_20)
    add_test(NAME stars_seven_witness_parity COMMAND stars_test)
    add_executable(idea_test tests/idea_test.cpp)
    target_compile_features(idea_test PRIVATE cxx_std_20)
    add_test(NAME idea_nuance_cling_review COMMAND idea_test)
    add_executable(lasagna_test tests/lasagna_test.cpp)
    target_compile_features(lasagna_test PRIVATE cxx_std_20)
    add_test(NAME lasagna_layered_evidence COMMAND lasagna_test)
endif()
# RESPIRATION LAB: abstract evidence pivot, no physical control.
install(FILES shared/THAILONGA_KREBS.hpp shared/RESPIRATION_LAB.hpp
  shared/THAILONZA.hpp shared/THAILONGA.hpp shared/JUNGIAN_ROOF.hpp shared/ALONZ_ROOM.hpp DESTINATION include/swe)
if(BUILD_TESTING)
    add_executable(respiration_lab_test tests/respiration_lab_test.cpp)
    target_compile_features(respiration_lab_test PRIVATE cxx_std_20)
    add_test(NAME respiration_lab_evidence_pivot COMMAND respiration_lab_test)
    add_executable(alonz_room_test tests/alonz_room_test.cpp)
    target_compile_features(alonz_room_test PRIVATE cxx_std_20)
    add_test(NAME alonz_room_stratifiar COMMAND alonz_room_test)
endif()
# THIRD: exact rational proportion and ARTISM geometry.
install(FILES shared/THIRD.hpp shared/DISCOVERY_LEARNING.hpp DESTINATION include/swe)
if(BUILD_TESTING)
    add_executable(third_test tests/third_test.cpp)
    target_compile_features(third_test PRIVATE cxx_std_20)
    add_test(NAME third_exact_proportion COMMAND third_test)
    add_executable(discovery_learning_test tests/discovery_learning_test.cpp)
    target_compile_features(discovery_learning_test PRIVATE cxx_std_20)
    add_test(NAME discovery_learning_evidence COMMAND discovery_learning_test)
endif()
# SMUDGE: recovered model witnesses, registered once.
if(BUILD_TESTING)
    add_executable(honesty_test tests/honesty_test.cpp)
    target_compile_features(honesty_test PRIVATE cxx_std_20)
    add_test(NAME honesty_qualification COMMAND honesty_test)
    add_executable(continuity_test tests/continuity_test.cpp)
    target_compile_features(continuity_test PRIVATE cxx_std_20)
    add_test(NAME continuity_qualification COMMAND continuity_test)
    add_executable(psychology_thesis_test tests/psychology_thesis_test.cpp)
    target_compile_features(psychology_thesis_test PRIVATE cxx_std_20)
    add_test(NAME psychology_thesis_qualification COMMAND psychology_thesis_test)
    add_executable(tree_pli_worker_test tests/tree_pli_worker_test.cpp)
    target_compile_features(tree_pli_worker_test PRIVATE cxx_std_20)
    add_test(NAME tree_pli_worker_qualification COMMAND tree_pli_worker_test)
    add_executable(elitism_test tests/elitism_test.cpp)
    target_compile_features(elitism_test PRIVATE cxx_std_20)
    add_test(NAME elitism_qualification COMMAND elitism_test)
    add_executable(communism_test tests/communism_test.cpp)
    target_compile_features(communism_test PRIVATE cxx_std_20)
    add_test(NAME communism_qualification COMMAND communism_test)
endif()
install(FILES shared/SigmaSwarmingPi.hpp shared/HONESTY.hpp shared/STANDARD.hpp shared/CONTINUITY.hpp shared/PSYCHOLOGY_THESIS.hpp shared/tree_pli_worker.hpp shared/ELITISM.hpp shared/COMMUNISM.hpp DESTINATION include/swe)

# REJUVINATE / ONE TREE: independent constexpr witnesses.
if(BUILD_TESTING)
    add_executable(rejuvinate_models_test tests/rejuvinate_models_test.cpp)
    target_compile_features(rejuvinate_models_test PRIVATE cxx_std_20)
    add_test(NAME rejuvinate_models COMMAND rejuvinate_models_test)
endif()
install(FILES shared/REJUVINATE.hpp shared/QuadPiSigma.hpp shared/BOND.hpp shared/REJOIYCE.hpp shared/ROUTE.hpp shared/FOXLOXBOX.hpp
    shared/HARNESSING_BASKET.hpp shared/ROP_TIE_KNOT.hpp shared/SMUDGING.hpp
    DESTINATION include/swe)

if(BUILD_TESTING)
    add_executable(innovation_test tests/innovation_test.cpp)
    target_compile_features(innovation_test PRIVATE cxx_std_20)
    add_test(NAME innovation_flat_orb_reconciliation COMMAND innovation_test)
    add_executable(economy_test tests/economy_test.cpp)
    target_compile_features(economy_test PRIVATE cxx_std_20)
    add_test(NAME economy_source_preservation COMMAND economy_test)
    # V406-02: reuse the existing elitism_test target; retain distinct CTest registration.
    target_compile_features(elitism_test PRIVATE cxx_std_20)
    add_test(NAME elitism_no_waiver COMMAND elitism_test)
    # V406-02: reuse the existing communism_test target; retain distinct CTest registration.
    target_compile_features(communism_test PRIVATE cxx_std_20)
    add_test(NAME communism_common_standard COMMAND communism_test)
    add_executable(quantum_vision_test tests/quantum_vision_test.cpp)
    target_compile_features(quantum_vision_test PRIVATE cxx_std_20)
    add_test(NAME quantum_vision_pentapi COMMAND quantum_vision_test)
    install(FILES shared/QUANTUM_VISION.hpp DESTINATION include/swe)
    add_executable(sdlc_variable_best_practices_test tests/sdlc_variable_best_practices_test.cpp)
    target_compile_features(sdlc_variable_best_practices_test PRIVATE cxx_std_20)
    add_test(NAME sdlc_user_type_casing_not_guessing COMMAND sdlc_variable_best_practices_test)

    add_executable(jungian_roof_test tests/jungian_roof_test.cpp)
    target_compile_features(jungian_roof_test PRIVATE cxx_std_20)
    add_test(NAME jungian_roof_dutch_fold COMMAND jungian_roof_test)
endif()

if(BUILD_TESTING)
    # V406-02: reuse the existing tree_pli_worker_test target; retain distinct CTest registration.
    target_compile_features(tree_pli_worker_test PRIVATE cxx_std_20)
    add_test(NAME tree_pli_qualification_testing COMMAND tree_pli_worker_test)

    add_executable(commonlaw_marriage_inverted_test tests/commonlaw_marriage_inverted_test.cpp)
    target_compile_features(commonlaw_marriage_inverted_test PRIVATE cxx_std_20)
    add_test(NAME commonlaw_marriage_inverted_test COMMAND commonlaw_marriage_inverted_test)
    add_executable(tsar_test tests/tsar_test.cpp)
    target_compile_features(tsar_test PRIVATE cxx_std_20)
    add_test(NAME tsar_signed_cancellation COMMAND tsar_test)

    add_executable(reforging_test tests/reforging_test.cpp)
    target_compile_features(reforging_test PRIVATE cxx_std_20)
    add_test(NAME reforging_kite_three_routes COMMAND reforging_test)

    add_executable(polarity_test tests/polarity_test.cpp)
    target_compile_features(polarity_test PRIVATE cxx_std_20)
    add_test(NAME polarity_complementary_witnesses COMMAND polarity_test)

    # WIKI/1: read-only native documentation graph verification.
    # ATTENUATION/1: independent exact numeric and Unicode witnesses.
    add_executable(attenuation_test tests/ATTENUATION_TEST.cpp)
    target_compile_features(attenuation_test PRIVATE cxx_std_20)
    target_compile_options(attenuation_test PRIVATE /WX /utf-8)
    add_test(NAME attenuation_bridge_exact COMMAND attenuation_test)
    add_executable(airman_viewer diaery/airman_viewer.cpp)
    target_compile_features(airman_viewer PRIVATE cxx_std_20)
    target_compile_options(airman_viewer PRIVATE /O2 /W4 /utf-8)
    target_link_libraries(airman_viewer PRIVATE user32 gdi32 kernel32)
    add_executable(thailonga3d_test tests/THAILONGA3D_TEST.cpp)
    target_compile_features(thailonga3d_test PRIVATE cxx_std_20)
    target_compile_options(thailonga3d_test PRIVATE /O2 /W4 /WX /utf-8)
    add_test(NAME thailonga3d_exact_topology COMMAND thailonga3d_test)
    add_executable(wiki wiki.cpp)
    target_compile_features(wiki PRIVATE cxx_std_20)
    target_compile_options(wiki PRIVATE /WX /utf-8 /constexpr:steps1000000)
    add_test(NAME wiki_circular_references COMMAND wiki)
    set_tests_properties(wiki_circular_references PROPERTIES
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
    # Namespace-free composition: co-include independent libraries and compile
    # each standalone permutation as its own translation unit.
    add_executable(namespace_free_test tests/namespace_free_test.cpp
      docs/experiments/fuckitin_standalone.cpp
      docs/experiments/zipitup_standalone.cpp
      docs/experiments/zipitdown_standalone.cpp
      docs/experiments/zipitout_standalone.cpp)
    target_link_libraries(namespace_free_test PRIVATE LCD ARIARI)
    add_test(NAME namespace_free_composition_65025 COMMAND namespace_free_test)
    add_executable(talon_test tests/TALON_TEST.cpp)
    target_link_libraries(talon_test PRIVATE LCD)
    target_compile_options(talon_test PRIVATE /WX /constexpr:steps1000000 /fp:precise)
    add_test(NAME talon_256_cycles_terminal_velocity COMMAND talon_test)
    add_executable(lcd_test tests/LCD_TEST.cpp)
    target_link_libraries(lcd_test PRIVATE LCD)
    target_compile_options(lcd_test PRIVATE /WX)
    add_test(NAME lcd_256_cycles_exact_quotient COMMAND lcd_test)
    add_executable(ariari_test tests/ariari_test.cpp)
    target_link_libraries(ariari_test PRIVATE ARIARI)
    add_test(NAME ariari_fusion_exact_roundtrip COMMAND ariari_test)
    add_executable(ariari_standalone docs/experiments/ARIRANG.cpp)
    target_compile_features(ariari_standalone PRIVATE cxx_std_20)
    add_test(NAME ariari_standalone_exact_roundtrip COMMAND ariari_standalone)
    add_executable(ariari_toolong_test tests/ariari_toolong_test.cpp)
    target_link_libraries(ariari_toolong_test PRIVATE ARIARI)
    add_test(NAME ariari_toolong_gammagamma_composition COMMAND ariari_toolong_test)
    add_executable(redux_test tests/redux_test.cpp)
    target_link_libraries(redux_test PRIVATE REDUX)
    add_test(NAME redux_exact_reduction COMMAND redux_test)
    add_executable(redux_optimization_test tests/redux_optimization_test.cpp)
    target_link_libraries(redux_optimization_test PRIVATE REDUX)
    add_test(NAME redux_source_arithmetic_equivalence COMMAND redux_optimization_test)
    # DAKATANA-01: use existing native CTest pipeline, no new remote jobs.
    add_subdirectory(docs/experiments/LF9WN9Z)
    add_executable(dakatana_physics_test tests/dakatana_physics_test.cpp)
    target_link_libraries(dakatana_physics_test PRIVATE LF9WN9Z)
    add_test(NAME dakatana_physics_exact_batch COMMAND dakatana_physics_test)
    set_tests_properties(dakatana_physics_exact_batch PROPERTIES
      ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:LF9WN9Z>")
    set_source_files_properties(docs/experiments/REDUX.C PROPERTIES LANGUAGE CXX)
    add_executable(redux_standalone docs/experiments/REDUX.C)
    target_compile_options(redux_standalone PRIVATE /TP)
    target_compile_features(redux_standalone PRIVATE cxx_std_20)
    add_test(NAME redux_standalone_exact_reduction COMMAND redux_standalone)

    add_executable(niterex_web9x_ninebit_test tests/niterex_web9x_ninebit_test.cpp)
    target_include_directories(niterex_web9x_ninebit_test PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_compile_features(niterex_web9x_ninebit_test PRIVATE cxx_std_20)
    set_target_properties(niterex_web9x_ninebit_test PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME niterex_web9x_ninebit_exhaustive
      COMMAND niterex_web9x_ninebit_test)
    if(TARGET pentagonal_xor_std_free)
      add_test(NAME parity_std_free_example COMMAND
        pentagonal_xor_std_free 0.80 0.70 0.90 0.60 0.95)
      set_tests_properties(parity_std_free_example PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 51\\.72800000%")
      add_test(NAME parity_std_free_all_zero COMMAND
        pentagonal_xor_std_free 0 0 0 0 0)
      set_tests_properties(parity_std_free_all_zero PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 0\\.00000000%")
      add_test(NAME parity_std_free_odd COMMAND
        pentagonal_xor_std_free 1 1 1 0 0)
      set_tests_properties(parity_std_free_odd PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 100\\.00000000%")
      add_test(NAME parity_std_free_invalid_range COMMAND
        pentagonal_xor_std_free 0.8 0.7 1.2 0.6 0.95)
      set_tests_properties(parity_std_free_invalid_range PROPERTIES WILL_FAIL TRUE)
      add_test(NAME parity_std_free_invalid_nan COMMAND
        pentagonal_xor_std_free 0.8 0.7 nan 0.6 0.95)
      set_tests_properties(parity_std_free_invalid_nan PROPERTIES WILL_FAIL TRUE)
      add_test(NAME parity_std_free_invalid_arity COMMAND
        pentagonal_xor_std_free 0.8 0.7 0.9 0.6)
      set_tests_properties(parity_std_free_invalid_arity PROPERTIES WILL_FAIL TRUE)
    endif()
    add_executable(pentagonal_suite_test
        tests/pentagonal_suite_test.cpp)
    target_link_libraries(pentagonal_suite_test
        PRIVATE swe_pentagonal_xor_throughput)
    set_target_properties(pentagonal_suite_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME pentagonal_suite_operations
        COMMAND pentagonal_suite_test)
    if(TARGET pentagonal_suite_cli)
      add_test(NAME pentagonal_suite_cli_smoke
          COMMAND pentagonal_suite_cli)
      set_tests_properties(pentagonal_suite_cli_smoke PROPERTIES
          PASS_REGULAR_EXPRESSION "Suite pipeline processed in")
    endif()

    add_executable(pentagonal_xor_throughput_test
        tests/pentagonal_xor_throughput_test.cpp)
    target_link_libraries(pentagonal_xor_throughput_test
        PRIVATE swe_pentagonal_xor_throughput)
    set_target_properties(pentagonal_xor_throughput_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME pentagonal_xor_swar_roundtrip
        COMMAND pentagonal_xor_throughput_test)
    if(TARGET pentagonal_xor_cli)
      add_test(NAME pentagonal_xor_throughput_cli_smoke
          COMMAND pentagonal_xor_cli --bytes 65536)
      set_tests_properties(pentagonal_xor_throughput_cli_smoke PROPERTIES
          PASS_REGULAR_EXPRESSION "periodic 256-byte LUT")
    endif()

    # Isolated canonical parity object for machine-level zero-CALL disassembly.
    # Does not alter the production CLI or create an alternate algorithm.
    add_library(swe_zero_call_core_probe OBJECT tests/zero_call_core_probe.cpp)
    target_compile_features(swe_zero_call_core_probe PRIVATE cxx_std_20)
    set_target_properties(swe_zero_call_core_probe PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)

    add_test(NAME parity_example
        COMMAND pentagonal_xor 0.80 0.70 0.90 0.60 0.95)
    set_tests_properties(parity_example PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 51\\.72800000%")

    add_test(NAME parity_all_zero COMMAND pentagonal_xor 0 0 0 0 0)
    set_tests_properties(parity_all_zero PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 0\\.00000000%")

    add_test(NAME parity_odd COMMAND pentagonal_xor 1 1 1 0 0)
    set_tests_properties(parity_odd PROPERTIES
        PASS_REGULAR_EXPRESSION "Pentagonal XOR: 100\\.00000000%")

    add_test(NAME invalid_feature COMMAND pentagonal_xor 0.8 0.7 1.2 0.6 0.95)
    set_tests_properties(invalid_feature PROPERTIES WILL_FAIL TRUE)

    add_test(NAME invalid_nan COMMAND pentagonal_xor 0.8 0.7 nan 0.6 0.95)
    set_tests_properties(invalid_nan PROPERTIES WILL_FAIL TRUE)

    add_test(NAME invalid_arity COMMAND pentagonal_xor 0.8 0.7 0.9 0.6)
    set_tests_properties(invalid_arity PROPERTIES WILL_FAIL TRUE)

    add_executable(parity_reference_test tests/parity_reference_test.cpp)
    target_compile_features(parity_reference_test PRIVATE cxx_std_20)
    set_target_properties(parity_reference_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME parity_reference_exhaustive COMMAND parity_reference_test)

    add_executable(deca_sigma_test tests/deca_sigma_test.cpp)
    target_compile_features(deca_sigma_test PRIVATE cxx_std_20)
    set_target_properties(deca_sigma_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME deca_sigma_roundtrip COMMAND deca_sigma_test)

    add_executable(tri_pi_test tests/tri_pi_test.cpp)
    target_compile_features(tri_pi_test PRIVATE cxx_std_20)
    set_target_properties(tri_pi_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME tri_pi_three_routes COMMAND tri_pi_test)

    # Exploratory punctuation lexicon: exact byte identity, no mathematical
    # execution of unresolved operators. Independent of production parity.
    add_executable(quantum_operand_lexicon_test
        tests/quantum_operand_lexicon_test.cpp)
    target_compile_features(quantum_operand_lexicon_test PRIVATE cxx_std_20)
    set_target_properties(quantum_operand_lexicon_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME quantum_operand_exact_symbol_registry
        COMMAND quantum_operand_lexicon_test)

    add_executable(coreao_test tests/coreao_test.cpp)
    target_compile_features(coreao_test PRIVATE cxx_std_20)
    set_target_properties(coreao_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME coreao_unified_scalar COMMAND coreao_test)

    add_executable(coreao_gain_test tests/coreao_gain_test.cpp)
    target_compile_features(coreao_gain_test PRIVATE cxx_std_20)
    set_target_properties(coreao_gain_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME coreao_rf_9dbi_eirp COMMAND coreao_gain_test)

    add_executable(counterarccosine_secondwave_test
        tests/counterarccosine_secondwave_test.cpp)
    target_compile_features(counterarccosine_secondwave_test PRIVATE cxx_std_20)
    add_test(NAME counterarccosine_secondwave_phase
        COMMAND counterarccosine_secondwave_test)

    add_executable(stability10d_test tests/stability10d_test.cpp)
    target_compile_features(stability10d_test PRIVATE cxx_std_20)
    add_test(NAME stability10d_hexabyte_and_minterms COMMAND stability10d_test)

    add_executable(coreo_stereo_test tests/coreo_stereo_test.cpp)
    target_compile_features(coreo_stereo_test PRIVATE cxx_std_20)
    add_test(NAME coreo_stereo_invertibility COMMAND coreo_stereo_test)

    # COREAO exact GammaGamma and toolong tests: part of the standard
    # CMake/CTest matrix on Linux, macOS, MSVC and supported ARM targets.
    add_executable(gammagamma_pi_precision_test
        tests/gammagamma_pi_precision_test.cpp)
    target_compile_features(gammagamma_pi_precision_test PRIVATE cxx_std_20)
    set_target_properties(gammagamma_pi_precision_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME gammagamma_pi_precision_boundaries
        COMMAND gammagamma_pi_precision_test)

    # Include-free integer-only Euler constant calculation and exact witnesses.
    # This is an independent audit target, not part of production XOR.
    add_executable(euler_native_test tests/euler_native_test.cpp)
    target_compile_features(euler_native_test PRIVATE cxx_std_20)
    set_target_properties(euler_native_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    if(MSVC)
        target_compile_options(euler_native_test PRIVATE /O2 /W4 /permissive-)
    else()
        target_compile_options(euler_native_test PRIVATE -O2 -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME euler_native_integer_interval COMMAND euler_native_test)

    add_executable(toolong_arithmetic_test tests/toolong_arithmetic_test.cpp)
    target_compile_features(toolong_arithmetic_test PRIVATE cxx_std_20)
    set_target_properties(toolong_arithmetic_test PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME toolong_exact_arithmetic
        COMMAND toolong_arithmetic_test)

    if(MSVC)
        target_compile_options(parity_reference_test PRIVATE /W4 /permissive-)
        target_compile_options(deca_sigma_test PRIVATE /W4 /permissive-)
        target_compile_options(tri_pi_test PRIVATE /W4 /permissive-)
        target_compile_options(coreao_test PRIVATE /W4 /permissive-)
        target_compile_options(coreao_gain_test PRIVATE /W4 /permissive-)
        target_compile_options(counterarccosine_secondwave_test PRIVATE /W4 /permissive-)
        target_compile_options(stability10d_test PRIVATE /W4 /permissive-)
        target_compile_options(coreo_stereo_test PRIVATE /W4 /permissive-)
        target_compile_options(gammagamma_pi_precision_test PRIVATE /O2 /W4 /permissive-)
        target_compile_options(toolong_arithmetic_test PRIVATE /O2 /W4 /permissive-)
    else()
        target_compile_options(parity_reference_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(deca_sigma_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(tri_pi_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(coreao_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(coreao_gain_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(counterarccosine_secondwave_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(stability10d_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(coreo_stereo_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(gammagamma_pi_precision_test PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(toolong_arithmetic_test PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

# Ship the usable, header-only audit APIs rather than keeping them only
# as test dependencies. No run-time mode switches or alternate XOR paths.
add_library(swe_audit_headers INTERFACE)
target_compile_features(swe_audit_headers INTERFACE cxx_std_20)
target_include_directories(swe_audit_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/shared>
    $<INSTALL_INTERFACE:include>)
install(TARGETS swe_audit_headers EXPORT swe_audit_headers_targets)
install(EXPORT swe_audit_headers_targets
    FILE SWEAuditHeadersTargets.cmake
    NAMESPACE swe::
    DESTINATION lib/cmake/SWEAuditHeaders)
install(FILES
    shared/deca_sigma.hpp
    shared/tri_pi.hpp
    shared/euler_pi_inverse_square.hpp
    shared/sigma_form_geometry.hpp
    shared/sigma_form_area_q62.hpp
    shared/right_triangle_f123_original.hpp
    shared/f123_eighth_fold_experiment.hpp
    shared/sigma_e_redaxualchoice.hpp
    shared/sigma_f_redaxualchoice.hpp
    shared/four_pyramid_reduxualchoice.hpp
    shared/u_circle_fit.hpp
    shared/minza_topology_incidence.hpp
    shared/xdr_rdx_fold_tork.hpp
    shared/minza_direct_ping_bidi.hpp
    shared/minza_direct_ping_tridi.hpp
    shared/three_geometric_folds.hpp
    shared/rectangloid_primitive_cxx20.hpp
    shared/toolong_q62_core.hpp
    shared/slidingtoolong.hpp
    shared/eulers_jig_canonical.hpp
    shared/coreao.hpp
    shared/coreao_gain.hpp
    shared/gammagamma.hpp
    shared/ariari_toolong.hpp
    shared/pi_precision.hpp
    shared/euler_native.hpp
    shared/toolong.hpp
    shared/toolong_ratio.hpp
    shared/toolong_bits.hpp
    shared/toolong_q62.hpp
    shared/toolong_photon_model.hpp
    shared/stability10d.hpp
    shared/coreo_stereo.hpp
    shared/pentagonal_xor_std_free.h
    DESTINATION include/swe)

install(TARGETS pentagonal_xor RUNTIME DESTINATION bin)
if(MSVC)
    install(FILES "$<TARGET_PDB_FILE:pentagonal_xor>" DESTINATION symbols OPTIONAL)
endif()
install(FILES README.md LICENSE docs/DECASIGMA.md docs/TRI_PI.md docs/COREAO.md docs/BUILD_EVIDENCE.md docs/RELEASE_PREFLIGHT.md docs/STABILITY10D.md docs/ANDROID.md docs/COREAO_GAIN.md docs/TOOLONG.md docs/GAMMAGAMMA_PI_PRECISION.md docs/EULER_NATIVE.md docs/COUNTERARCCOSINE_2NDWAVE.svg DESTINATION share/doc/pentagonal-xor)


# Experimental gate controller, isolated from the original XOR executable.
if(BUILD_TESTING)
  add_executable(pentagonal_gates_test tests/pentagonal_gates_test.cpp)
  target_compile_features(pentagonal_gates_test PRIVATE cxx_std_20)
  add_test(NAME pentagonal_gates_truth_witness_and_flop COMMAND pentagonal_gates_test)
  add_executable(pentagonal_gates_benchmark tests/pentagonal_gates_benchmark.cpp)
  target_compile_features(pentagonal_gates_benchmark PRIVATE cxx_std_20)
endif()
install(FILES shared/pentagonal_gates.hpp DESTINATION include/swe)
install(FILES docs/PENTAGONAL_GATE_CASCADE.md DESTINATION share/doc/pentagonal-xor)


# Separate CLI: old pentagonal_xor executable stays unchanged.
add_executable(pentagonal_control tools/pentagonal_control.cpp)
target_compile_features(pentagonal_control PRIVATE cxx_std_20)
install(TARGETS pentagonal_control RUNTIME DESTINATION bin)
if(BUILD_TESTING)
  add_test(NAME pentagonal_control_json COMMAND pentagonal_control 0x3fffffff 0x3fffffff or)
  set_tests_properties(pentagonal_control_json PROPERTIES
    PASS_REGULAR_EXPRESSION "logical_evaluations")
  add_test(NAME pentagonal_depth_three_benchmark COMMAND pentagonal_gates_benchmark)
  set_tests_properties(pentagonal_depth_three_benchmark PROPERTIES
    PASS_REGULAR_EXPRESSION "Interpretation")
endif()


# Supplier-side GAMP 4-style verification, separate from regulated PQ/QA.
if(BUILD_TESTING)
  add_executable(pentagonal_gamp4_validation_test
                 tests/pentagonal_gamp4_validation_test.cpp)
  target_compile_features(pentagonal_gamp4_validation_test PRIVATE cxx_std_20)
  add_test(NAME gamp4_pentagonal_urs_11_to_22
           COMMAND pentagonal_gamp4_validation_test)
endif()
install(FILES docs/PENTAGONAL_GAMP4_VALIDATION.md
        DESTINATION share/doc/pentagonal-xor)


# LIGAZE: real native C++20 executable distinct from the Java JAR.
add_executable(pentagonal_ligaze tools/pentagonal_ligaze.cpp)
target_compile_features(pentagonal_ligaze PRIVATE cxx_std_20)
install(TARGETS pentagonal_ligaze RUNTIME DESTINATION bin)
install(FILES shared/pentagonal_ligaze.hpp DESTINATION include/swe)
if(BUILD_TESTING)
  add_executable(pentagonal_ligaze_test tests/pentagonal_ligaze_test.cpp)
  target_compile_features(pentagonal_ligaze_test PRIVATE cxx_std_20)
  add_test(NAME pentagonal_ligaze_exhaustive_cor_witness COMMAND pentagonal_ligaze_test)
  add_test(NAME pentagonal_ligaze_native_cli COMMAND pentagonal_ligaze 0x15 0x15 0x1f 0x1f)
  set_tests_properties(pentagonal_ligaze_native_cli PROPERTIES
    PASS_REGULAR_EXPRESSION "native-cxx20")
endif()
install(FILES docs/PENTAGONAL_LIGAZE_NATIVE.md DESTINATION share/doc/pentagonal-xor)


# Platform-matrix LIGAZE COR workload: independent native C++20 benchmark.
add_executable(pentagonal_ligaze_benchmark benchmarks/pentagonal_ligaze_benchmark.cpp)
target_compile_features(pentagonal_ligaze_benchmark PRIVATE cxx_std_20)
if(BUILD_TESTING)
  add_test(NAME pentagonal_ligaze_benchmark_smoke
    COMMAND pentagonal_ligaze_benchmark 1000 100 1)
  set_tests_properties(pentagonal_ligaze_benchmark_smoke PROPERTIES
    PASS_REGULAR_EXPRESSION "SWE-LIGAZE-BENCH-v1")
endif()


# Explicit, opt-in Windows LIGAZE benchmark AB variants.
# Isolated to benchmark target; no default shipping or Win32 API replacement.
set(SWE_LIGAZE_WINDOWS_AB_VARIANT "promoted" CACHE STRING
    "Windows LIGAZE benchmark experiment: promoted|baseline|safe_header|full_header|ltcg|safe_header_ltcg|platform_v2|platform_v2_ltcg|full_header_v2")
set_property(CACHE SWE_LIGAZE_WINDOWS_AB_VARIANT PROPERTY STRINGS
    promoted baseline safe_header full_header ltcg safe_header_ltcg platform_v2 platform_v2_ltcg full_header_v2)
if(MSVC)
  # Actual measured optimization: /GL + /LTCG, enabled in Release only.
  # The default benchmark is promoted; explicit baseline stays unoptimized
  # so later AB runs remain comparable against a real pre-promotion control.
  set_property(TARGET pentagonal_ligaze PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE FALSE)
  if(SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "safe_header" OR
     SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "safe_header_ltcg")
    target_compile_definitions(pentagonal_ligaze_benchmark PRIVATE
      SWE_LIGAZE_WINDOWS_SAFE_HEADER_EXPERIMENT=1)
  elseif(SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "full_header")
    target_compile_definitions(pentagonal_ligaze_benchmark PRIVATE
      SWE_LIGAZE_WINDOWS_FULL_HEADER_EXPERIMENT=1)
  elseif(SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "platform_v2" OR
         SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "platform_v2_ltcg")
    target_compile_definitions(pentagonal_ligaze_benchmark PRIVATE
      SWE_LIGAZE_WINDOWS_PLATFORM_V2_EXPERIMENT=1)
  elseif(SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "full_header_v2")
    target_compile_definitions(pentagonal_ligaze_benchmark PRIVATE
      SWE_LIGAZE_WINDOWS_FULL_HEADER_V2_EXPERIMENT=1)
  elseif(NOT SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "baseline" AND
         NOT SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "promoted" AND
         NOT SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "ltcg")
    message(FATAL_ERROR "Unknown Windows AB experiment variant: ${SWE_LIGAZE_WINDOWS_AB_VARIANT}")
  endif()
  if(SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "promoted" OR
     SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "ltcg" OR
     SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "safe_header_ltcg" OR
     SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "platform_v2_ltcg")
    # MSVC Release already enables /O2; test additional /GL and /LTCG.
    set_property(TARGET pentagonal_ligaze_benchmark PROPERTY INTERPROCEDURAL_OPTIMIZATION FALSE)
  endif()
else()
  if(NOT SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "baseline" AND
     NOT SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "promoted")
    message(FATAL_ERROR "Windows-specific AB variant selected on non-MSVC compiler")
  endif()
endif()

# Version-2 safe platform metadata and API integrity, including negative
# compile-only test of the user's do-nothing Win32 API replacement header.
add_executable(pentagonal_platform_v2_contract_test tests/pentagonal_platform_v2_contract.cpp)
target_compile_features(pentagonal_platform_v2_contract_test PRIVATE cxx_std_20)
if(MSVC AND SWE_LIGAZE_WINDOWS_AB_VARIANT STREQUAL "full_header_v2")
  target_compile_definitions(pentagonal_platform_v2_contract_test PRIVATE
    SWE_LIGAZE_WINDOWS_FULL_HEADER_V2_EXPERIMENT=1)
endif()
if(BUILD_TESTING)
  add_test(NAME pentagonal_ligaze_platform_v2_api_contract
    COMMAND pentagonal_platform_v2_contract_test)
endif()

# Native PowerShell release-gate contract; tested wherever PowerShell 7 exists.
if(BUILD_TESTING)
  find_program(SWE_PWSH7 NAMES pwsh)
  if(SWE_PWSH7)
    add_test(NAME release_safety_negative_fixture_contract
      COMMAND "${SWE_PWSH7}" -NoLogo -NoProfile -File
        "${CMAKE_CURRENT_SOURCE_DIR}/ci/Test-ReleaseSafetyPolicy.ps1")
  endif()
endif()


# Experimental 9x9 VISTA audit extension.
# Keeps original six-gate Machine and its canonical XOR implementation unchanged.
add_executable(pentagonal_vista9x9 tools/pentagonal_vista9x9.cpp)
target_compile_features(pentagonal_vista9x9 PRIVATE cxx_std_20)
install(TARGETS pentagonal_vista9x9 RUNTIME DESTINATION bin)
install(FILES shared/pentagonal_vista_9x9.hpp DESTINATION include/swe)
install(FILES docs/VISTA_9X9.md docs/VISTA_9X9_SHOWCASE.md
              docs/VISTA_9X9_LADDER.svg
        DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(pentagonal_vista_9x9_test tests/pentagonal_vista_9x9_test.cpp)
  target_compile_features(pentagonal_vista_9x9_test PRIVATE cxx_std_20)
  add_test(NAME pentagonal_vista_9x9_complete_and_readonly
           COMMAND pentagonal_vista_9x9_test)
  add_test(NAME pentagonal_vista_9x9_native_demo
           COMMAND pentagonal_vista9x9 0x17 0x1f)
  set_tests_properties(pentagonal_vista_9x9_native_demo PROPERTIES
    PASS_REGULAR_EXPRESSION "total=81")
endif()


# SIGMA-PENTA-PING v1 and SigmaDi / HANDecaSigma[11] OSI-6 display.
# Exploratory derived measurements; canonical six-stage Machine stays intact.
add_library(swe_sigma_penta_ping INTERFACE)
target_compile_features(swe_sigma_penta_ping INTERFACE cxx_std_20)
target_include_directories(swe_sigma_penta_ping INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/shared>
  $<INSTALL_INTERFACE:include>)
install(TARGETS swe_sigma_penta_ping EXPORT swe_sigma_penta_ping_targets)
install(EXPORT swe_sigma_penta_ping_targets
  FILE SWESigmaPentaPingTargets.cmake
  NAMESPACE swe::
  DESTINATION lib/cmake/SWESigmaPentaPing)
install(FILES
  shared/sigma_penta_ping.hpp
  shared/handi_sigmapi.hpp
  shared/handi_rot_triad.hpp
  shared/sigmadi_handecasigma_presentation.hpp
  shared/sigmadi_collision12.hpp
  DESTINATION include/swe)
install(FILES
  docs/SIGMA_PENTA_HAN_PRESENTATION.md
  docs/SIGMA_PENTA_HAN_VISTA_BOARD.svg
  DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(handi_sigmapi_test tests/handi_sigmapi_test.cpp)
  target_compile_features(handi_sigmapi_test PRIVATE cxx_std_20)
  set_target_properties(handi_sigmapi_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  if(MSVC)
    target_compile_options(handi_sigmapi_test PRIVATE /O2)
  else()
    target_compile_options(handi_sigmapi_test PRIVATE -O2)
  endif()
  add_test(NAME handi_sigmapi_observation_not_automatic_pass
           COMMAND handi_sigmapi_test)
  add_executable(sigma_penta_ping_test tests/sigma_penta_ping_test.cpp)
  target_compile_features(sigma_penta_ping_test PRIVATE cxx_std_20)
  add_test(NAME sigma_penta_ping_triple_ring_and_braid
           COMMAND sigma_penta_ping_test)
  add_executable(sigmadi_handecasigma_presentation_test
    tests/sigmadi_handecasigma_presentation_test.cpp)
  target_compile_features(sigmadi_handecasigma_presentation_test PRIVATE cxx_std_20)
  add_test(NAME sigma_di_han_osi6_audit
           COMMAND sigmadi_handecasigma_presentation_test)
endif()

# 12-axis declaration witness (exploratory, nonmutating on collision).
install(FILES docs/SIGMADI_COLLISION12.md
        DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(sigmadi_collision12_test tests/sigmadi_collision12_test.cpp)
  target_compile_features(sigmadi_collision12_test PRIVATE cxx_std_20)
  add_test(NAME sigmadi_collision12_declaration_custody
           COMMAND sigmadi_collision12_test)
endif()

# MINZA Pinwheel Atlas · Hanzeye 九眼: independent C++20 color/time audit.
# No modifications to canonical Pentagonal XOR, COR, or VISTA machinery.
install(FILES shared/MINZA_Color_Eyes_Gate_Core_CXX20.hpp DESTINATION include/swe)
install(FILES
  docs/MINZA_PINWHEEL_ATLAS.md
  docs/MINZA_COLOR_EYES_RGBA64.md
  docs/MINZA_TEMPORAL_PENTAGONAL.md
  docs/MINZA_FEMTOSECOND_GEOMETRY.md
  DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(minza_color_eyes_test tests/minza_color_eyes_test.cpp)
  target_compile_features(minza_color_eyes_test PRIVATE cxx_std_20)
  set_target_properties(minza_color_eyes_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  add_test(NAME minza_color_eyes_rgba64_temporal_integrity
           COMMAND minza_color_eyes_test)
endif()

# Verify experimental nine-loop terminal labels separately from native FLOP.
if(BUILD_TESTING)
  add_test(NAME vista9x9_separate_terminal_route
           COMMAND pentagonal_vista9x9 0x17 0x1f)
  set_tests_properties(vista9x9_separate_terminal_route PROPERTIES
    PASS_REGULAR_EXPRESSION "terminal_flops=5.*terminal_flips=4.*final_reversed=0")
endif()

# Ship all public documentation in the same flat directory as the register,
# including HANDI, the writing procedure and other sibling-linked pages.
# The original files remain in docs/ with their Git history unchanged.
install(DIRECTORY docs/
  DESTINATION share/doc/pentagonal-xor
  FILES_MATCHING PATTERN "*.md" PATTERN "*.svg")

# Ship the copyright/0BSD/marks boundary and the outstanding review audit.
install(FILES
  docs/LICENSE_AND_MARKS.md
  docs/DOCUMENT_REVIEW_REGISTER.md
  DESTINATION share/doc/pentagonal-xor)

# Independent NINZA (copy comparison) and PING (permutation inverse) adapter.
# The original Sigma-PENTA producer and six-stage Machine remain unchanged.
install(FILES shared/minza_ninza_ping_unfold.hpp DESTINATION include/swe)
install(FILES docs/NINZA_PING_UNFORGE_UNTWIRL.md
        DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(minza_ninza_ping_unfold_test tests/minza_ninza_ping_unfold_test.cpp)
  target_compile_features(minza_ninza_ping_unfold_test PRIVATE cxx_std_20)
  set_target_properties(minza_ninza_ping_unfold_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  add_test(NAME minza_ninza_ping_54byte_inverse_and_mismatch
           COMMAND minza_ninza_ping_unfold_test)
  # Exact nine-face incidence and the scoped AC-hinge witness.
  add_executable(minza_topology_design_test tests/minza_topology_design_test.cpp)
  target_compile_features(minza_topology_design_test PRIVATE cxx_std_20)
  set_target_properties(minza_topology_design_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(minza_topology_design_test PRIVATE
    /O2 /W4 /permissive- /constexpr:steps2000000)
  add_test(NAME minza_topology_design COMMAND minza_topology_design_test)

  # The original nine-lane byte route has a separate STL-backed API.
  add_executable(minza_byte_pipeline_test tests/minza_byte_pipeline_test.cpp)
  target_compile_features(minza_byte_pipeline_test PRIVATE cxx_std_20)
  set_target_properties(minza_byte_pipeline_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(minza_byte_pipeline_test PRIVATE /O2 /W4 /permissive-)
  add_test(NAME minza_byte_pipeline_wildcard COMMAND minza_byte_pipeline_test)
endif()

# Distribute source-independent Dolphin subject-catalog instructions, not private media.
install(FILES docs/DOLPHIN_SUBJECT_SEARCH.md
        DESTINATION share/doc/pentagonal-xor)

# Source-free v12 centered-Centrix geometry and symmetric R10 illumination.
install(FILES shared/minza_centrix_light_cxx20.hpp DESTINATION include/swe)
install(FILES docs/MINZA_CENTRIX_NATIVE_DOM_V12.md
        DESTINATION share/doc/pentagonal-xor)
if(BUILD_TESTING)
  add_executable(minza_centrix_light_test tests/minza_centrix_light_test.cpp)
  target_compile_features(minza_centrix_light_test PRIVATE cxx_std_20)
  set_target_properties(minza_centrix_light_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  add_test(NAME minza_centrix_light_symmetry COMMAND minza_centrix_light_test)
endif()

# Opt-in host scheduler, outside STD-free core-only path.
option(SWE_NINZA_PING_EXECUTOR "Enable experimental host PING executor" OFF)
if(SWE_NINZA_PING_EXECUTOR)
  find_package(Threads REQUIRED)
  add_library(swe_ninza_ping_executor INTERFACE)
  target_compile_features(swe_ninza_ping_executor INTERFACE cxx_std_20)
  target_include_directories(swe_ninza_ping_executor INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/shared")
  target_link_libraries(swe_ninza_ping_executor INTERFACE Threads::Threads)
  if(BUILD_TESTING)
    add_executable(ninza_ping_scheduler_test tests/ninza_ping_scheduler_test.cpp)
    target_link_libraries(ninza_ping_scheduler_test PRIVATE swe_ninza_ping_executor)
    if(MSVC)
      target_compile_options(ninza_ping_scheduler_test PRIVATE /O2)
    else()
      target_compile_options(ninza_ping_scheduler_test PRIVATE -O2)
    endif()
    add_test(NAME ninza_ping_scheduler_explicit_order COMMAND ninza_ping_scheduler_test)
    set_tests_properties(ninza_ping_scheduler_explicit_order PROPERTIES TIMEOUT 20)
  endif()
endif()

# FIFONFU subprocess recovery is an opt-in host-side PowerShell fixture.
if(SWE_NINZA_PING_EXECUTOR AND BUILD_TESTING)
  find_program(SWE_NINZA_PWSH NAMES pwsh)
  if(SWE_NINZA_PWSH)
    add_test(NAME ninza_fifonfu_parent_supervision
      COMMAND "${SWE_NINZA_PWSH}" -NoLogo -NoProfile -NonInteractive
        -ExecutionPolicy Bypass -File "${CMAKE_CURRENT_SOURCE_DIR}/tests/Test-NinzaFifonfu.ps1")
    set_tests_properties(ninza_fifonfu_parent_supervision PROPERTIES TIMEOUT 90)
  endif()
endif()

# Opt-in PiPi dual scheduling and idle-retirement fixture.
if(SWE_NINZA_PING_EXECUTOR AND BUILD_TESTING AND SWE_NINZA_PWSH)
  add_test(NAME ninza_pipi_star_supervision
    COMMAND "${SWE_NINZA_PWSH}" -NoLogo -NoProfile -NonInteractive
      -ExecutionPolicy Bypass -File "${CMAKE_CURRENT_SOURCE_DIR}/tests/Test-NinzaPiPi.ps1")
  set_tests_properties(ninza_pipi_star_supervision PROPERTIES TIMEOUT 180)
endif()

# DIAERY native XHTML Strict-profile inspector (experimental).
# The root native-MSVC and release HOLD policies remain authoritative.
add_subdirectory(diaery)

# FREERADICAL/1: independent native recovery qualification.
if(MSVC AND BUILD_TESTING)
  add_executable(freeradical_test tests/FREERADICAL_TEST.cpp)
  target_compile_features(freeradical_test PRIVATE cxx_std_20)
  set_target_properties(freeradical_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(freeradical_test PRIVATE /W4 /permissive-)
  add_test(NAME freeradical_registering_pennyworth COMMAND freeradical_test)
endif()
install(FILES shared/FREERADICAL.hpp DESTINATION include/swe)

# DEPTHVISION/1: native byte discrepancy and recovery qualification.
if(MSVC AND BUILD_TESTING)
  add_executable(depthvision_test tests/DEPTHVISION_TEST.cpp)
  target_compile_features(depthvision_test PRIVATE cxx_std_20)
  set_target_properties(depthvision_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(depthvision_test PRIVATE /O2 /W4 /permissive-)
  add_test(NAME depthvision_thailonga_glint COMMAND depthvision_test)
endif()
install(FILES shared/DEPTHVISION.hpp DESTINATION include/swe)

# LODESTARSTAR: independent nine-ligand attribution and topology model.
if(MSVC AND BUILD_TESTING)
  add_executable(lodestarstar_test tests/LODESTARSTAR_TEST.cpp)
  target_compile_features(lodestarstar_test PRIVATE cxx_std_20)
  set_target_properties(lodestarstar_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(lodestarstar_test PRIVATE /W4 /permissive- /constexpr:steps2000000)
  add_test(NAME lodestarstar_thailong_reconicious COMMAND lodestarstar_test)
endif()
if(MSVC AND BUILD_TESTING)
  add_executable(objective_test tests/OBJECTIVE_TEST.cpp)
  target_compile_features(objective_test PRIVATE cxx_std_20)
  set_target_properties(objective_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(objective_test PRIVATE /W4 /permissive- /utf-8)
  add_test(NAME objective_pipipipipi_reverse_cross COMMAND objective_test)
endif()
if(MSVC AND BUILD_TESTING)
  add_executable(persian_jig_test tests/PERSIAN_JIG_TEST.cpp)
  target_compile_features(persian_jig_test PRIVATE cxx_std_20)
  set_target_properties(persian_jig_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(persian_jig_test PRIVATE /W4 /permissive- /utf-8)
  add_test(NAME persian_jig_lossless_restore COMMAND persian_jig_test)
endif()
install(FILES shared/PERSIAN_JIG.hpp shared/eulers_jig_canonical.hpp DESTINATION include/swe)
install(FILES shared/OBJECTIVE.hpp DESTINATION include/swe)
install(FILES shared/LODESTARSTAR.hpp shared/THAILONGA.hpp DESTINATION include/swe)

# GLINT13D: bounded membership and reversible ordered-route model.
if(MSVC AND BUILD_TESTING)
  add_executable(glint13d_test tests/glint13d_test.cpp)
  target_compile_features(glint13d_test PRIVATE cxx_std_20)
  set_target_properties(glint13d_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(glint13d_test PRIVATE /O2 /W4 /WX /permissive- /utf-8)
  add_test(NAME glint13d_membership_and_routes COMMAND glint13d_test)
endif()
install(FILES shared/GLINT13D.hpp DESTINATION include/swe)

# Explicit runtime entry adapters, preserving original program arguments and outcomes.
foreach(t IN ITEMS pentagonal_xor pentagonal_xor_cli pentagonal_xor_std_free pentagonal_suite_cli)
  if(TARGET ${t})
    target_link_libraries(${t} PRIVATE WATCHGUARD)
  endif()
endforeach()
if(BUILD_TESTING)
  add_executable(watchguard_test tests/WATCHGUARD_TEST.cpp)
  target_link_libraries(watchguard_test PRIVATE WATCHGUARD)
  add_test(NAME watchguard_risil_hardware_counter COMMAND watchguard_test)
  add_executable(sweater_test tests/SWEATER_TEST.cpp)
  target_link_libraries(sweater_test PRIVATE WATCHGUARD)
  add_test(NAME sweater_resource_growth COMMAND sweater_test)
  add_executable(baked_test tests/BAKED_TEST.cpp)
  target_link_libraries(baked_test PRIVATE WATCHGUARD)
  add_test(NAME baked_psychozizer_image_metadata COMMAND baked_test)
endif()
# UNTRUSTED/1: isolated return-79 trial using the actual throughput main.
if(TARGET pentagonal_xor_cli)
  add_executable(watchguard_untrusted src/main.cpp)
  target_compile_definitions(watchguard_untrusted PRIVATE SWE_UNTRUSTED_TRIAL=1)
  target_link_libraries(watchguard_untrusted PRIVATE WATCHGUARD swe_pentagonal_xor_throughput)
  if(BUILD_TESTING)
    add_test(NAME watchguard_untrusted_exact_79
      COMMAND "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:watchguard_untrusted>"
        "-DBASELINE=$<TARGET_FILE:pentagonal_xor_cli>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/WATCHGUARD_UNTRUSTED.cmake")
  endif()
endif()
# CHESTER CHEETO: separate, opt-in FASTPI-only object/CLI comparison.
# Existing default CLI and WATCHGUARD gates remain available.
option(SWE_CHESTER_FASTPI_TARGET "Enable CHESTER FASTPI-only native candidate" OFF)
option(SWE_CHESTER_RUNTIME_TESTS "Opt in to CHESTER runtime tests only after external admission" OFF)
if(SWE_CHESTER_FASTPI_TARGET AND TARGET pentagonal_xor_cli)
  add_executable(chester_cheeto_fastpi src/main.cpp)
  target_compile_definitions(chester_cheeto_fastpi PRIVATE SWE_CHESTER_FASTPI_ONLY=1)
  target_compile_features(chester_cheeto_fastpi PRIVATE cxx_std_20)
  target_compile_options(chester_cheeto_fastpi PRIVATE /GS /Ob0 /options:strict /WX)
  target_link_libraries(chester_cheeto_fastpi PRIVATE WATCHGUARD swe_pentagonal_xor_throughput)
  add_executable(chester_cheeto_fastpi_r01_control src/main.cpp)
  target_compile_definitions(chester_cheeto_fastpi_r01_control PRIVATE SWE_CHESTER_FASTPI_ONLY=1 SWE_CHESTER_FASTPI_R01_CONTROL=1)
  target_compile_features(chester_cheeto_fastpi_r01_control PRIVATE cxx_std_20)
  target_compile_options(chester_cheeto_fastpi_r01_control PRIVATE /GS /Ob0 /options:strict /WX)
  target_link_libraries(chester_cheeto_fastpi_r01_control PRIVATE WATCHGUARD swe_pentagonal_xor_throughput)
  if(BUILD_TESTING AND SWE_CHESTER_RUNTIME_TESTS)
    add_test(NAME chester_fastpi_r02_witness
      COMMAND "${CMAKE_COMMAND}" "-DBASELINE=$<TARGET_FILE:pentagonal_xor_cli>"
        "-DFAST_ONLY=$<TARGET_FILE:chester_cheeto_fastpi>"
        "-DR01_CONTROL=$<TARGET_FILE:chester_cheeto_fastpi_r01_control>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/CHESTER_FASTPI_R02.cmake")
  endif()
endif()
# R03 is separate from the already qualified R02 candidate.
option(SWE_CHESTER_R03_TARGET "Enable CHESTER R03 experimental FASTPI target" OFF)
if(SWE_CHESTER_R03_TARGET)
  if(NOT MSVC OR NOT TARGET chester_cheeto_fastpi)
    message(FATAL_ERROR "CHESTER R03 requires native MSVC and SWE_CHESTER_FASTPI_TARGET")
  endif()
  add_executable(chester_cheeto_fastpi_r03 src/main.cpp)
  target_compile_definitions(chester_cheeto_fastpi_r03 PRIVATE SWE_CHESTER_FASTPI_ONLY=1 SWE_CHESTER_R03=1)
  target_compile_features(chester_cheeto_fastpi_r03 PRIVATE cxx_std_20)
  target_compile_options(chester_cheeto_fastpi_r03 PRIVATE /GS /Ob0 /options:strict /WX)
  target_link_libraries(chester_cheeto_fastpi_r03 PRIVATE WATCHGUARD swe_pentagonal_xor_throughput)
  if(BUILD_TESTING AND SWE_CHESTER_RUNTIME_TESTS)
    add_test(NAME chester_fastpi_r03_witness
      COMMAND "${CMAKE_COMMAND}"
        "-DR02_CONTROL=$<TARGET_FILE:chester_cheeto_fastpi>"
        "-DR03_CANDIDATE=$<TARGET_FILE:chester_cheeto_fastpi_r03>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/CHESTER_FASTPI_R03.cmake")
  endif()
endif()
swe_watchguard_dependencies("${CMAKE_CURRENT_SOURCE_DIR}")

if(MSVC AND BUILD_TESTING)
  add_executable(perspective_test tests/PERSPECTIVE_TEST.cpp)
  add_test(NAME perspective_exact_projection COMMAND perspective_test)
endif()
install(FILES shared/PERSPECTIVE.hpp DESTINATION include/swe)

install(FILES shared/ECONOMY.hpp DESTINATION include/swe)

install(FILES shared/ELITISM.hpp DESTINATION include/swe)

install(FILES shared/COMMUNISM.hpp DESTINATION include/swe)
# APEX CRYSTAL: canonical geometry bridge and synthetic armature regression.
if(MSVC AND BUILD_TESTING)
  add_executable(apex_crystal_test tests/APEX_CRYSTAL_TEST.cpp)
  target_compile_features(apex_crystal_test PRIVATE cxx_std_20)
  set_target_properties(apex_crystal_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(apex_crystal_test PRIVATE /W4 /permissive- /utf-8)
  add_test(NAME apex_crystal_rigger_shark COMMAND apex_crystal_test)
endif()
install(FILES shared/APEX_CRYSTAL.hpp DESTINATION include/swe)

# LIGHT: circular geometry and exact photon integration.
if(MSVC AND BUILD_TESTING)
  add_executable(light_test tests/LIGHT_TEST.cpp)
  target_compile_features(light_test PRIVATE cxx_std_20)
  set_target_properties(light_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(light_test PRIVATE /W4 /permissive- /utf-8)
  add_test(NAME light_nicer_casting COMMAND light_test)
  if(NOT TARGET physics_lab_formulium_test)
    add_executable(physics_lab_formulium_test tests/physics_lab_formulium_test.cpp)
    target_compile_features(physics_lab_formulium_test PRIVATE cxx_std_20)
    add_test(NAME physics_lab_formulium_integrity COMMAND physics_lab_formulium_test)
  endif()
endif()
install(FILES shared/LIGHT.hpp DESTINATION include/swe)
install(FILES shared/longa_vectoring.hpp DESTINATION include/swe)

# PiPi educational qualification regression.
if(MSVC AND BUILD_TESTING)
  add_executable(common_core_learning_test tests/common_core_learning_test.cpp)
  add_test(NAME common_core_learning_test COMMAND common_core_learning_test)
endif()
install(FILES shared/COMMON_CORE_LEARNING_FOUNDATIONAL_MODEL.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  # V406-02: reuse the existing honesty_test target; retain distinct CTest registration.
  add_test(NAME honesty_test COMMAND honesty_test)
endif()
install(FILES shared/HONESTY.hpp DESTINATION include/swe)
install(FILES shared/JUNGIAN_ROOF.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  # V406-02: reuse the existing psychology_thesis_test target; retain distinct CTest registration.
  set_target_properties(psychology_thesis_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(psychology_thesis_test PRIVATE /O2 /W4 /permissive- /utf-8)
  add_test(NAME psychology_thesis_standard COMMAND psychology_thesis_test)
endif()
install(FILES shared/STANDARD.hpp shared/PSYCHOLOGY_THESIS.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  # V406-02: reuse the existing continuity_test target; retain distinct CTest registration.
  set_target_properties(continuity_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(continuity_test PRIVATE /O2 /W4 /permissive- /utf-8)
  add_test(NAME continuity_exact_inventory COMMAND continuity_test)
endif()
install(FILES shared/CONTINUITY.hpp DESTINATION include/swe)
if(MSVC AND BUILD_TESTING)
  add_executable(kumate_test tests/KUMATE_TEST.cpp)
  target_compile_features(kumate_test PRIVATE cxx_std_20)
  set_target_properties(kumate_test PROPERTIES CXX_EXTENSIONS NO)
  add_test(NAME kumate_sundial_juggle COMMAND kumate_test)
endif()

if(MSVC AND BUILD_TESTING)
  add_executable(alloy_test tests/ALLOY_TEST.cpp)
  target_compile_features(alloy_test PRIVATE cxx_std_20)
  set_target_properties(alloy_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  add_test(NAME middle_dot_hell_255 COMMAND alloy_test)
endif()
install(FILES shared/ALLOY.hpp DESTINATION include/swe)

# STARYA trident and symbolic geometry.
if(MSVC AND BUILD_TESTING)
  add_executable(starya_test tests/starya_test.cpp)
  target_compile_features(starya_test PRIVATE cxx_std_20)
  set_target_properties(starya_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(starya_test PRIVATE /O2 /W4 /permissive-)
  add_test(NAME starya_trident COMMAND starya_test)
endif()
install(FILES shared/STARYA.hpp shared/STARYA_CONSTANTS.hpp shared/JURTANGALER.hpp DESTINATION include/swe)

# COMMON_LAW and CHROMOTID qualification fixtures.
if(MSVC AND BUILD_TESTING)
  add_executable(common_law_test tests/common_law_test.cpp)
  target_compile_features(common_law_test PRIVATE cxx_std_20)
  set_target_properties(common_law_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(common_law_test PRIVATE /O2 /W4 /permissive-)
  add_test(NAME common_law_chromotid COMMAND common_law_test)
endif()
install(FILES shared/COMMON_LAW.hpp shared/UNIT_JIG.hpp shared/CHROMOTID.hpp shared/SOS.hpp shared/KEY_PAIRS.hpp DESTINATION include/swe)

# HUALAO GATE / BEST_TEST serialized qualification circuit.
if(MSVC AND BUILD_TESTING)
  add_executable(best_test tests/best_test.cpp)
  target_compile_features(best_test PRIVATE cxx_std_20)
  set_target_properties(best_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(best_test PRIVATE /W4 /permissive-)
  add_test(NAME hualao_gate_null0_best_test COMMAND best_test)
endif()
install(FILES shared/HUALAO_GATE.hpp DESTINATION include/swe)

# REEL_POLITIQUE / TIMELINE native observation boundary.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(timeline_test tests/timeline_test.cpp)
  target_compile_features(timeline_test PRIVATE cxx_std_20)
  set_target_properties(timeline_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(timeline_test PRIVATE /W4 /permissive-)
  add_test(NAME reel_politique_timeline_boundary COMMAND timeline_test)
endif()
install(FILES shared/TIMELINE.hpp shared/TIMELINE_NATIVE.hpp shared/REEL_POLITIQUE.hpp DESTINATION include/swe)

install(FILES shared/REASONABLE.hpp DESTINATION include/swe)

# TOGETHERNESS: additive recovery and historical witness retention.
if(MSVC AND BUILD_TESTING)
  add_executable(togetherness_test tests/togetherness_test.cpp)
  target_compile_features(togetherness_test PRIVATE cxx_std_20)
  set_target_properties(togetherness_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(togetherness_test PRIVATE /W4 /permissive-)
  add_test(NAME togetherness_grounding_history COMMAND togetherness_test)
endif()
install(FILES shared/GROUNDING.hpp shared/TOGETHERNESS.hpp DESTINATION include/swe)

# MILADRE: exact rational normalization and bounded recursion.
if(MSVC AND BUILD_TESTING)
  add_executable(miladre_test tests/miladre_test.cpp)
  target_compile_features(miladre_test PRIVATE cxx_std_20)
  set_target_properties(miladre_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(miladre_test PRIVATE /W4 /permissive-)
  add_test(NAME miladre_exact_fraction_form COMMAND miladre_test)
endif()
install(FILES shared/MILADRE.hpp shared/FINAL_FORMALIZATION_OF_QUADRATIC_EQUATION.hpp DESTINATION include/swe)

# PiPiPiPiPi: nine-step hair atlas and visibility guards.
if(MSVC AND BUILD_TESTING)
  add_executable(pipipipipi_test tests/pipipipipi_test.cpp)
  target_compile_features(pipipipipi_test PRIVATE cxx_std_20)
  set_target_properties(pipipipipi_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(pipipipipi_test PRIVATE /W4 /permissive-)
  add_test(NAME pipipipipi_nine_step_spinner COMMAND pipipipipi_test)
endif()
install(FILES shared/PiPiPiPiPi.hpp DESTINATION include/swe)

# GOVERNOR / PROOF_OF_TRUST / IMAGINATION qualification.
if(MSVC AND BUILD_TESTING)
  add_executable(proof_of_trust_test tests/proof_of_trust_test.cpp)
  target_compile_features(proof_of_trust_test PRIVATE cxx_std_20)
  set_target_properties(proof_of_trust_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(proof_of_trust_test PRIVATE /W4 /permissive-)
  add_test(NAME governor_proof_of_trust COMMAND proof_of_trust_test)
endif()
install(FILES shared/GOVERNOR.hpp shared/PROOF_OF_TRUST.hpp shared/REASONABLE_GEOMETRY.hpp shared/IMAGINATION.hpp DESTINATION include/swe)

# TOPAZ: explicit exception-enabled runtime boundary only.
if(MSVC AND BUILD_TESTING)
  add_executable(flawless_topaz_test tests/flawless_topaz_test.cpp)
  target_compile_features(flawless_topaz_test PRIVATE cxx_std_20)
  set_target_properties(flawless_topaz_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(flawless_topaz_test PRIVATE /EHsc /W4 /permissive-)
  add_test(NAME flawless_topaz_recycling COMMAND flawless_topaz_test)
endif()
install(FILES shared/NEVERNEVERNEVER.hpp shared/TRASH.hpp shared/RECYCLING.hpp shared/EXCEPTION_HANDLING.hpp shared/FLAWLESS_TOPAZ.hpp shared/STRING_CUSTODY.hpp DESTINATION include/swe)

# FINITE_LOVE / MEMORY_NAT / ENOUGH rollup.
if(MSVC AND BUILD_TESTING)
  add_executable(memory_nat_test tests/memory_nat_test.cpp)
  target_compile_features(memory_nat_test PRIVATE cxx_std_20)
  set_target_properties(memory_nat_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(memory_nat_test PRIVATE /W4 /permissive-)
  add_test(NAME memory_nat_lifecycle COMMAND memory_nat_test)
endif()
if(MSVC AND BUILD_TESTING)
  add_executable(finite_love_test tests/finite_love_test.cpp)
  target_compile_features(finite_love_test PRIVATE cxx_std_20)
  set_target_properties(finite_love_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(finite_love_test PRIVATE /W4 /permissive-)
  add_test(NAME finite_love_exact_invarient COMMAND finite_love_test)
endif()
if(MSVC AND BUILD_TESTING)
  add_executable(enough_test tests/enough_test.cpp)
  target_compile_features(enough_test PRIVATE cxx_std_20)
  set_target_properties(enough_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(enough_test PRIVATE /W4 /permissive-)
  add_test(NAME enough_wiggler_truth_table COMMAND enough_test)
endif()
install(FILES shared/MEMORY_NAT.hpp shared/MEMORY_BGP.hpp shared/FINITE_LOVE.hpp shared/SURVIVAL_IS_NOT_FUN_ASSHOLE.hpp shared/I_KNOW_YOU_LIE_TOO.hpp shared/I_KEEP_SECRETS_TOO_LOL.hpp DESTINATION include/swe)

# KIND / SPRITE: 66 rotation planes, fail-closed policy and reversible castle.
if(MSVC AND BUILD_TESTING)
  add_executable(sprite_test tests/sprite_test.cpp)
  target_compile_features(sprite_test PRIVATE cxx_std_20)
  set_target_properties(sprite_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(sprite_test PRIVATE /W4 /permissive-)
  add_test(NAME sprite_kind_geometry COMMAND sprite_test)
endif()
install(FILES shared/KIND.hpp shared/BOREALS.hpp shared/SOVIETA_MINSA_STAR_REPOSED.hpp DESTINATION include/swe)

# BANKING and ELECTRICSLIDES laboratory 04.
if(MSVC AND BUILD_TESTING)
  add_executable(banking_electricslides_test tests/banking_electricslides_test.cpp)
  target_compile_features(banking_electricslides_test PRIVATE cxx_std_20)
  set_target_properties(banking_electricslides_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(banking_electricslides_test PRIVATE /W4 /permissive-)
  add_test(NAME banking_electricslides_integrity COMMAND banking_electricslides_test)
endif()
install(FILES shared/BANKING.hpp shared/ELECTRICSLIDES.hpp shared/BENGALISCOOL.hpp DESTINATION include/swe)

# AERODYNAMICS: symbolic four-domain shadow and accessibility source contracts.
if(MSVC AND BUILD_TESTING)
  add_executable(aerodynamics_shadow_test tests/aerodynamics_shadow_test.cpp)
  target_compile_features(aerodynamics_shadow_test PRIVATE cxx_std_20)
  set_target_properties(aerodynamics_shadow_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(aerodynamics_shadow_test PRIVATE /W4 /permissive-)
  add_test(NAME aerodynamics_shadow_integrity COMMAND aerodynamics_shadow_test)
endif()
install(FILES shared/AERODYNAMICS.hpp DESTINATION include/swe)

install(FILES shared/AERODYNAMIX.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(hualao_accessibility_test tests/hualao_accessibility_test.cpp)
  target_compile_features(hualao_accessibility_test PRIVATE cxx_std_20)
  set_target_properties(hualao_accessibility_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(hualao_accessibility_test PRIVATE /W4 /permissive-)
  add_test(NAME hualao_accessibility_integrity COMMAND hualao_accessibility_test)
endif()
install(FILES shared/HUALAO_ACCESSIBILITY.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(opensource_little_endean_test tests/opensource_little_endean_test.cpp)
  target_compile_features(opensource_little_endean_test PRIVATE cxx_std_20)
  set_target_properties(opensource_little_endean_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(opensource_little_endean_test PRIVATE /W4 /permissive-)
  add_test(NAME opensource_little_endean_integrity COMMAND opensource_little_endean_test)
endif()
install(FILES shared/OPENSOURCE_LITTLE_ENDEAN.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(yeagerfwa_test tests/yeagerfwa_test.cpp)
  target_compile_features(yeagerfwa_test PRIVATE cxx_std_20)
  set_target_properties(yeagerfwa_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(yeagerfwa_test PRIVATE /W4 /permissive-)
  add_test(NAME yeagerfwa_opm_integrity COMMAND yeagerfwa_test)
endif()
install(FILES shared/YEAGERFWA.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(toolongfractions_test tests/toolongfractions_test.cpp)
  target_compile_features(toolongfractions_test PRIVATE cxx_std_20)
  set_target_properties(toolongfractions_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(toolongfractions_test PRIVATE /W4 /permissive-)
  add_test(NAME toolongfractions_integrity COMMAND toolongfractions_test)
endif()
install(FILES shared/TOOLONGFRACTIONS.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(foldingtoolong_test tests/foldingtoolong_test.cpp)
  target_compile_features(foldingtoolong_test PRIVATE cxx_std_20)
  set_target_properties(foldingtoolong_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(foldingtoolong_test PRIVATE /W4 /permissive-)
  add_test(NAME foldingtoolong_integrity COMMAND foldingtoolong_test)
endif()
install(FILES shared/FOLDINGTOOLONG.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(toolongfractionsexpansion_test tests/toolongfractionsexpansion_test.cpp)
  target_compile_features(toolongfractionsexpansion_test PRIVATE cxx_std_20)
  set_target_properties(toolongfractionsexpansion_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(toolongfractionsexpansion_test PRIVATE /W4 /permissive-)
  add_test(NAME toolongfractionsexpansion_integrity COMMAND toolongfractionsexpansion_test)
endif()
install(FILES shared/TOOLONGFRACTIONSEXPANSION.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(haltedtoolong_test tests/haltedtoolong_test.cpp)
  target_compile_features(haltedtoolong_test PRIVATE cxx_std_20)
  set_target_properties(haltedtoolong_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(haltedtoolong_test PRIVATE /W4 /permissive-)
  add_test(NAME haltedtoolong_integrity COMMAND haltedtoolong_test)
endif()
install(FILES shared/HALTEDTOOLONG.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(atomictoolong_test tests/atomictoolong_test.cpp)
  target_compile_features(atomictoolong_test PRIVATE cxx_std_20)
  set_target_properties(atomictoolong_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(atomictoolong_test PRIVATE /W4 /permissive-)
  add_test(NAME atomictoolong_integrity COMMAND atomictoolong_test)
endif()
install(FILES shared/ATOMICTOOLONG.hpp DESTINATION include/swe)

# RAINBONE: native cross-laboratory compile and regression probe.
if(MSVC AND BUILD_TESTING)
  add_executable(rainbone_test tests/rainbone_test.cpp)
  target_compile_features(rainbone_test PRIVATE cxx_std_20)
  set_target_properties(rainbone_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(rainbone_test PRIVATE /W4 /permissive-)
  add_test(NAME rainbone_cross_laboratory_integrity COMMAND rainbone_test)
endif()
install(FILES
  shared/ACADEMIC_INTEGRITY.hpp
  shared/BATCHING.hpp
  shared/CABESA.hpp
  shared/CARCADEAN_RHYTHYM.hpp
  shared/CBT_HEAL.hpp
  shared/CELL.hpp
  shared/COPYRIGHT.hpp
  shared/ERROR_RECOVERY.hpp
  shared/EXPLOSION.hpp
  shared/FACTORIO.hpp
  shared/FOLDINGDATUM.hpp
  shared/HUMANISM_COREAO.hpp
  shared/INCLINATION.hpp
  shared/INVEHICLES.hpp
  shared/KINDOFNICE.hpp
  shared/MANUFACTURING.hpp
  shared/METRONOME.hpp
  shared/OLIFACTORY.hpp
  shared/ORPHAN.hpp
  shared/PENTAGONAL_ACAS.hpp
  shared/PHYSICAL_SCIENCES_SCALE.hpp
  shared/PLATELETS.hpp
  shared/POUNDS_PER_SQUARE_INCHES_CUBEDOFF.hpp
  shared/REASONING.hpp
  shared/RULER.hpp
  shared/STAR_OF_ADVENTURE.hpp
  shared/STAR_STRATEGY.hpp
  shared/TALIS.hpp
  shared/TISSUES_FAMILY_SYSTEMS.hpp
  shared/TRYST.hpp
  shared/TRYSTED.hpp
  shared/TWERKY.hpp
  DESTINATION include/swe)

install(FILES shared/CLEARED_VIAL_LINE.hpp DESTINATION include/swe)

install(FILES shared/XQ.hpp DESTINATION include/swe)

install(FILES shared/STARLINES.hpp DESTINATION include/swe)

# SIGNAL: independent native regression; existing COREAO remains unchanged.
if(MSVC AND BUILD_TESTING)
  add_executable(signal_septogonal_test tests/signal_septogonal_test.cpp)
  target_compile_features(signal_septogonal_test PRIVATE cxx_std_20)
  set_target_properties(signal_septogonal_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(signal_septogonal_test PRIVATE /W4 /permissive-)
  add_test(NAME signal_septogonal_integrity COMMAND signal_septogonal_test)
endif()
install(FILES shared/SIGNAL.hpp shared/SEPTOGONAL_XOR.hpp DESTINATION include/swe)

if(MSVC AND BUILD_TESTING)
  add_executable(network_prime_test tests/network_prime_test.cpp)
  target_compile_features(network_prime_test PRIVATE cxx_std_20)
  set_target_properties(network_prime_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(network_prime_test PRIVATE /W4 /permissive-)
  add_test(NAME network_prime_integrity COMMAND network_prime_test)
endif()
install(FILES shared/NETWORK_PRIME.hpp DESTINATION include/swe)

# FARSI: exact symbolic routes, independent of physical dimensions.
if(MSVC AND BUILD_TESTING)
  add_executable(farsi_route_test tests/farsi_route_test.cpp)
  target_compile_features(farsi_route_test PRIVATE cxx_std_20)
  set_target_properties(farsi_route_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(farsi_route_test PRIVATE /W4 /permissive-)
  add_test(NAME farsi_route_integrity COMMAND farsi_route_test)
endif()
install(FILES shared/FARSI.hpp shared/SYMBOLS.hpp shared/BURNEDRATEBITS.hpp DESTINATION include/swe)

# HALO: bounded synthetic-only local evidence inspection.
if(MSVC AND BUILD_TESTING)
  add_executable(halo_synthetic_test tests/halo_synthetic_test.cpp)
  target_compile_features(halo_synthetic_test PRIVATE cxx_std_20)
  set_target_properties(halo_synthetic_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(halo_synthetic_test PRIVATE /W4 /permissive-)
  add_test(NAME halo_synthetic_integrity COMMAND halo_synthetic_test)
endif()
install(FILES shared/HALO.hpp DESTINATION include/swe)

# Five recovered mathematical models: synthetic scope only.
if(MSVC AND BUILD_TESTING)
  add_executable(recovered_mathematical_models_test tests/recovered_mathematical_models_test.cpp)
  target_compile_features(recovered_mathematical_models_test PRIVATE cxx_std_20)
  set_target_properties(recovered_mathematical_models_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(recovered_mathematical_models_test PRIVATE /W4 /permissive-)
  add_test(NAME recovered_mathematical_models_integrity COMMAND recovered_mathematical_models_test)
endif()
install(FILES shared/PENTASTAR.hpp shared/HEREAO.hpp shared/LIFECYCLE.hpp shared/HISTOGRAM.hpp shared/BARDICHE.hpp DESTINATION include/swe)

# BOOLEANSTAR: explicit static projection and Boolean operator atlas.
if(MSVC AND BUILD_TESTING)
  add_executable(booleanstar_test tests/booleanstar_test.cpp)
  target_compile_features(booleanstar_test PRIVATE cxx_std_20)
  set_target_properties(booleanstar_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(booleanstar_test PRIVATE /W4 /permissive-)
  add_test(NAME booleanstar_integrity COMMAND booleanstar_test)
endif()
install(FILES shared/BOOLEANSTAR.hpp DESTINATION include/swe)

# THROAT and HUMANIST: synthetic symbol origin and participation model.
if(MSVC AND BUILD_TESTING)
  add_executable(throat_humanist_test tests/throat_humanist_test.cpp)
  target_compile_features(throat_humanist_test PRIVATE cxx_std_20)
  set_target_properties(throat_humanist_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(throat_humanist_test PRIVATE /W4 /permissive-)
  add_test(NAME throat_humanist_integrity COMMAND throat_humanist_test)
endif()
install(FILES shared/THROAT.hpp DESTINATION include/swe)

# Component admission is separate from historical license reference custody.
# The approval pin must be independently reviewed, never auto-generated here.
set(SWE_APPROVED_COMPONENT_INVENTORY_SHA256 "" CACHE STRING "Independently approved component inventory SHA256")
set(SWE_APPROVED_COMPONENT_EVIDENCE_SHA256 "" CACHE STRING "Independently approved component evidence SHA256")
add_custom_target(component_admission
  COMMAND "${CMAKE_COMMAND}" "-DROOT=${CMAKE_CURRENT_SOURCE_DIR}"
    "-DAPPROVED_INVENTORY_SHA256=${SWE_APPROVED_COMPONENT_INVENTORY_SHA256}"
    "-DAPPROVED_EVIDENCE_SHA256=${SWE_APPROVED_COMPONENT_EVIDENCE_SHA256}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/ci/Assert-ComponentAdmission.cmake"
  VERBATIM)
if(BUILD_TESTING)
  add_test(NAME component_admission_rejections
    COMMAND "${CMAKE_COMMAND}"
      "-DVALIDATOR=${CMAKE_CURRENT_SOURCE_DIR}/ci/Assert-ComponentAdmission.cmake"
      "-DCANONICAL=${CMAKE_CURRENT_SOURCE_DIR}/LICENSES/text/0BSD.txt"
      "-DTEST_ROOT=${CMAKE_CURRENT_BINARY_DIR}/component-admission-fixtures"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/component_admission_test.cmake")
endif()

# GOLDENFOLD: synthetic software-record recovery only.
if(MSVC AND BUILD_TESTING)
  add_executable(goldenfold_recovery_test tests/goldenfold_recovery_test.cpp)
  target_compile_features(goldenfold_recovery_test PRIVATE cxx_std_20)
  set_target_properties(goldenfold_recovery_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(goldenfold_recovery_test PRIVATE /W4 /permissive-)
  add_dependencies(goldenfold_recovery_test WATCHGUARD)
  add_test(NAME goldenfold_recovery_82 COMMAND goldenfold_recovery_test)
endif()

# GLONASS TOPAZ: native ownership and receipt admission fixtures.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(topaz_custody_native_test tests/topaz_custody_native_test.cpp)
  target_compile_features(topaz_custody_native_test PRIVATE cxx_std_20)
  set_target_properties(topaz_custody_native_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(topaz_custody_native_test PRIVATE /EHsc /W4 /permissive-)
  add_test(NAME topaz_custody_native COMMAND topaz_custody_native_test)
endif()

# GIS/STATION/001: native PRE/POST qualification; excluded from archive-only mode.
if(MSVC AND WIN32 AND BUILD_TESTING)
  foreach(gis_target IN ITEMS GLONASS_GIS_STATION_test GLONASS_GIS_ROUTE_test)
    add_executable(${gis_target} tests/${gis_target}.cpp)
    target_compile_features(${gis_target} PRIVATE cxx_std_20)
    set_target_properties(${gis_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    target_compile_options(${gis_target} PRIVATE /W4 /permissive-)
    add_dependencies(${gis_target} WATCHGUARD)
    add_test(NAME ${gis_target} COMMAND ${gis_target})
  endforeach()
endif()

# GLONASS FRESH: opt-in native Git blob qualification, before PRECISION discovery.
if(SWE_FRESH_GITBLOB_QUALIFICATION)
  include("${CMAKE_CURRENT_SOURCE_DIR}/ci/FRESH_GitBlob_Qualification.cmake")
endif()

# GLONASS LOT15 FEARMYID: historical baseline and adversarial characterization.
# Full-build only; the archive-only route returns earlier. R02 is not release approval.
if(BUILD_TESTING)
  add_executable(glonass_fearmyid_r01_test
    tests/GLONASS_PIPELINE_FEARMYID_test.cpp)
  add_executable(glonass_fearmyid_r02_test
    tests/GLONASS_PIPELINE_FEARMYID_R02_audit_test.cpp)
  foreach(fearmyid_target IN ITEMS glonass_fearmyid_r01_test glonass_fearmyid_r02_test)
    target_compile_features(${fearmyid_target} PRIVATE cxx_std_20)
    set_target_properties(${fearmyid_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_dependencies(${fearmyid_target} WATCHGUARD)
  endforeach()
  add_test(NAME glonass_fearmyid_r01_baseline COMMAND glonass_fearmyid_r01_test)
  add_test(NAME glonass_fearmyid_r02_known_defect_characterization COMMAND glonass_fearmyid_r02_test)
  set_tests_properties(glonass_fearmyid_r02_known_defect_characterization
    PROPERTIES LABELS "baseline;known_defects;not_release_qualification")
endif()

# GLONASS LOT16-18: explicit full-build native fixture registration.
# Inherit the root MSVC-only C++20 /O2 policy; archive-only returns earlier.
# Register before PRECISION enumerates its executable dependencies.
if(BUILD_TESTING)
  foreach(lot IN ITEMS 16 17 18)
    add_executable(glonass_lot${lot}_test
      tests/GLONASS_PIPELINE_LOT${lot}_test.cpp)
    target_compile_features(glonass_lot${lot}_test PRIVATE cxx_std_20)
    set_target_properties(glonass_lot${lot}_test PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_dependencies(glonass_lot${lot}_test WATCHGUARD)
    add_test(NAME glonass_lot${lot}_qualification
      COMMAND glonass_lot${lot}_test)
  endforeach()
endif()

# GLONASS PR435: two explicit runtime passes per native fixture.
# Same binary per pass; independent build reproducibility remains separate.
if(MSVC AND WIN32 AND BUILD_TESTING)
  foreach(literacy_target IN ITEMS GLONASS_LITERACY_test GLONASS_LITERACY_TEXTILE_test GLONASS_DOWELL_TEMPORAL_RECOVERY_test GLONASS_SALTY_CRYSTALIS_test GLONASS_STORMING_RECOVERY_test GLONASS_BESAFELIVELONGA_test GLONASS_BESAFELIVELONGA_TT_NATIVE_test GLONASS_WIN64_OVERLAPPED_test GLONASS_FEARYRAGON_test GLONASS_DRAVENSONGRIDGE_test GLONASS_VERTEX23D_YAGI_test GLONASS_VERTEX23D_FREE_AXIS_test GLONASS_RASTER23D_CPU_SHADER_test GLONASS_VERTEX23D_SPLENDID_test GLONASS_VERTEX23D_REMSTAR_test GLONASS_VERTEX23D_BONVOYAGE_test GLONASS_VERTEX23D_COMPIBAKING_test)
    add_executable(${literacy_target} tests/${literacy_target}.cpp)
    target_compile_features(${literacy_target} PRIVATE cxx_std_20)
    set_target_properties(${literacy_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_dependencies(${literacy_target} WATCHGUARD)
    foreach(literacy_pass IN ITEMS 01 02)
      add_test(NAME ${literacy_target}_pass${literacy_pass} COMMAND ${literacy_target})
      set_tests_properties(${literacy_target}_pass${literacy_pass}
        PROPERTIES LABELS "PR435;LITERACY;repeatability")
    endforeach()
  endforeach()
endif()

# GLONASS PR442: experimental spatial calculator; two runtime passes, not release qualification.
# Register before PRECISION discovers ordinary executable dependencies.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(GLONASS_MODEL_SET_SCENE_test tests/GLONASS_MODEL_SET_SCENE_test.cpp)
  target_compile_features(GLONASS_MODEL_SET_SCENE_test PRIVATE cxx_std_20)
  set_target_properties(GLONASS_MODEL_SET_SCENE_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(GLONASS_MODEL_SET_SCENE_test PRIVATE /W4 /permissive-)
  add_dependencies(GLONASS_MODEL_SET_SCENE_test WATCHGUARD)
  foreach(model_set_scene_pass IN ITEMS 01 02)
    add_test(NAME GLONASS_MODEL_SET_SCENE_test_pass${model_set_scene_pass}
      COMMAND GLONASS_MODEL_SET_SCENE_test)
    set_tests_properties(GLONASS_MODEL_SET_SCENE_test_pass${model_set_scene_pass}
      PROPERTIES LABELS "PR442;MODEL_SET_SCENE;repeatability;not_release_qualification")
  endforeach()
endif()


# GLONASS RIFLING: experimental spatial arithmetic.
# Native repeatability, not release qualification.

if(MSVC AND WIN32 AND BUILD_TESTING)

  add_executable(
    GLONASS_RIFLING_test
    tests/GLONASS_RIFLING_test.cpp
  )

  target_compile_features(
    GLONASS_RIFLING_test
    PRIVATE cxx_std_20
  )

  set_target_properties(
    GLONASS_RIFLING_test
    PROPERTIES
      CXX_STANDARD 20
      CXX_STANDARD_REQUIRED YES
      CXX_EXTENSIONS NO
  )

  target_compile_options(
    GLONASS_RIFLING_test
    PRIVATE /W4 /permissive-
  )

  add_dependencies(
    GLONASS_RIFLING_test
    WATCHGUARD
  )

  foreach(rifling_pass IN ITEMS 01 02)

    add_test(
      NAME GLONASS_RIFLING_test_pass${rifling_pass}
      COMMAND GLONASS_RIFLING_test
    )

    set_tests_properties(
      GLONASS_RIFLING_test_pass${rifling_pass}
      PROPERTIES LABELS
      "PR442;RIFLING;repeatability;not_release_qualification"
    )

  endforeach()

endif()


# GLONASS PR445: native experimental signal and automation fixtures.
# Two runtime passes per executable; not independent builds or release approval.
if(MSVC AND WIN32 AND BUILD_TESTING)
  foreach(glonass445_target IN ITEMS automation_test automation_omni_test totumkhaf_test thailon_ecg_vcg_test heart_primes_test double_cleft_test modelgenic_fusion_test)
    add_executable(${glonass445_target} tests/${glonass445_target}.cpp)
    target_compile_features(${glonass445_target} PRIVATE cxx_std_20)
    set_target_properties(${glonass445_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    target_compile_options(${glonass445_target} PRIVATE /W4 /permissive-)
    add_dependencies(${glonass445_target} WATCHGUARD)
    foreach(glonass445_pass IN ITEMS 01 02)
      add_test(NAME ${glonass445_target}_pass${glonass445_pass} COMMAND ${glonass445_target})
      set_tests_properties(${glonass445_target}_pass${glonass445_pass}
        PROPERTIES LABELS "PR445;repeatability;not_release_qualification")
    endforeach()
  endforeach()
endif()

# GLONASS PEEKINGSTAR custody candidate: native repeatability only.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(peekingstar_custody_test tests/peekingstar_custody_test.cpp)
  target_compile_features(peekingstar_custody_test PRIVATE cxx_std_20)
  set_target_properties(peekingstar_custody_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(peekingstar_custody_test PRIVATE /W4 /permissive-)
  add_dependencies(peekingstar_custody_test WATCHGUARD)
  foreach(peekingstar_pass IN ITEMS 01 02)
    add_test(NAME peekingstar_custody_test_pass${peekingstar_pass} COMMAND peekingstar_custody_test)
    set_tests_properties(peekingstar_custody_test_pass${peekingstar_pass} PROPERTIES
      LABELS "PEEKINGSTAR;PLATINIUM;repeatability;not_release_qualification")
  endforeach()
endif()

# GLONASS PLATINIUM: synthetic observer fixtures; not durable or release qualification.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(platinium_observer14_test tests/platinium_observer14_test.cpp)
  target_compile_features(platinium_observer14_test PRIVATE cxx_std_20)
  set_target_properties(platinium_observer14_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(platinium_observer14_test PRIVATE /W4 /permissive-)
  add_dependencies(platinium_observer14_test WATCHGUARD)
  foreach(pt RANGE 9 21)
    foreach(lap IN ITEMS 01 02)
      add_test(NAME platinium_pt${pt}_pass${lap} COMMAND platinium_observer14_test ${pt})
      set_tests_properties(platinium_pt${pt}_pass${lap} PROPERTIES LABELS "PLATINIUM;OBSERVER14;synthetic;not_release_qualification")
    endforeach()
  endforeach()
endif()

# GLONASS PLATINIUM canonical Git tree hash qualification candidate.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(platinium_tree_hash_test tests/platinium_tree_hash_test.cpp)
  target_compile_features(platinium_tree_hash_test PRIVATE cxx_std_20)
  set_target_properties(platinium_tree_hash_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(platinium_tree_hash_test PRIVATE /W4 /permissive-)
  add_dependencies(platinium_tree_hash_test WATCHGUARD)
  foreach(tree_hash_lap IN ITEMS 01 02)
    add_test(NAME platinium_tree_hash_test_pass${tree_hash_lap} COMMAND platinium_tree_hash_test)
    set_tests_properties(platinium_tree_hash_test_pass${tree_hash_lap} PROPERTIES LABELS "PLATINIUM;TREE_HASH;repeatability;not_release_qualification")
  endforeach()
endif()

# GLONASS PLATINIUM atomic custody: model fault injection, native adapter compile.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(platinium_atomic_custody_test tests/platinium_atomic_custody_test.cpp)
  target_compile_features(platinium_atomic_custody_test PRIVATE cxx_std_20)
  set_target_properties(platinium_atomic_custody_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(platinium_atomic_custody_test PRIVATE /W4 /permissive-)
  add_dependencies(platinium_atomic_custody_test WATCHGUARD)
  foreach(custody_lap IN ITEMS 01 02)
    add_test(NAME platinium_atomic_custody_test_pass${custody_lap} COMMAND platinium_atomic_custody_test)
    set_tests_properties(platinium_atomic_custody_test_pass${custody_lap} PROPERTIES LABELS "PLATINIUM;ATOMIC_CUSTODY;model;not_release_qualification")
  endforeach()
endif()

# GLONASS PLATINIUM raw Git object evidence qualification candidate.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(platinium_object_evidence_test tests/platinium_object_evidence_test.cpp)
  target_compile_features(platinium_object_evidence_test PRIVATE cxx_std_20)
  set_target_properties(platinium_object_evidence_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(platinium_object_evidence_test PRIVATE /W4 /permissive-)
  add_dependencies(platinium_object_evidence_test WATCHGUARD)
  foreach(object_evidence_lap IN ITEMS 01 02)
    add_test(NAME platinium_object_evidence_test_pass${object_evidence_lap} COMMAND platinium_object_evidence_test)
    set_tests_properties(platinium_object_evidence_test_pass${object_evidence_lap} PROPERTIES LABELS "PLATINIUM;OBJECT_EVIDENCE;not_release_qualification")
  endforeach()
endif()

# GLONASS PLATINIUM frozen manifest native ingestion.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(platinium_manifest_r01_test tests/platinium_manifest_r01_test.cpp)
  target_compile_features(platinium_manifest_r01_test PRIVATE cxx_std_20)
  set_target_properties(platinium_manifest_r01_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(platinium_manifest_r01_test PRIVATE /W4 /permissive-)
  add_dependencies(platinium_manifest_r01_test WATCHGUARD)
  foreach(manifest_lap IN ITEMS 01 02)
    add_test(NAME platinium_manifest_r01_test_pass${manifest_lap} COMMAND platinium_manifest_r01_test)
    set_tests_properties(platinium_manifest_r01_test_pass${manifest_lap} PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" LABELS "PLATINIUM;MANIFEST_R01;not_release_qualification")
  endforeach()
endif()

# GLONASS EPISOLGAMMABETA modelgenic exact physical capacity.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(episolgammabeta_test tests/episolgammabeta_test.cpp)
  target_compile_features(episolgammabeta_test PRIVATE cxx_std_20)
  set_target_properties(episolgammabeta_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(episolgammabeta_test PRIVATE /W4 /permissive-)
  add_dependencies(episolgammabeta_test WATCHGUARD)
  foreach(episol_lap IN ITEMS 01 02)
    add_test(NAME episolgammabeta_test_pass${episol_lap} COMMAND episolgammabeta_test)
    set_tests_properties(episolgammabeta_test_pass${episol_lap} PROPERTIES LABELS "MODELGENIC;PLATINIUM;EPISOLGAMMABETA;not_release_qualification")
  endforeach()
endif()

# GLONASS MIDSUMMERSTAR qualification contract model tests.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(midsummerstar_test tests/midsummerstar_test.cpp)
  target_compile_features(midsummerstar_test PRIVATE cxx_std_20)
  set_target_properties(midsummerstar_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(midsummerstar_test PRIVATE /W4 /permissive-)
  add_dependencies(midsummerstar_test WATCHGUARD)
  foreach(sumstar_lap IN ITEMS 01 02)
    add_test(NAME midsummerstar_test_pass${sumstar_lap} COMMAND midsummerstar_test)
    set_tests_properties(midsummerstar_test_pass${sumstar_lap} PROPERTIES LABELS "SUMSTAR;MIDSUMMERSTAR;model;not_release_qualification")
  endforeach()
endif()

# GLONASS CONCERTO independent temporal coordinate model.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(concerto_test tests/concerto_test.cpp)
  target_compile_features(concerto_test PRIVATE cxx_std_20)
  set_target_properties(concerto_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(concerto_test PRIVATE /W4 /permissive-)
  add_dependencies(concerto_test WATCHGUARD)
  foreach(concerto_lap IN ITEMS 01 02)
    add_test(NAME concerto_test_pass${concerto_lap} COMMAND concerto_test)
    set_tests_properties(concerto_test_pass${concerto_lap} PROPERTIES LABELS "CONCERTO;MIDSUMMERSTAR;model;not_release_qualification")
  endforeach()
endif()

# GLONASS SLACKLINE contractual temporal model.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(slackline_test tests/slackline_test.cpp)
  target_compile_features(slackline_test PRIVATE cxx_std_20)
  set_target_properties(slackline_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(slackline_test PRIVATE /W4 /permissive-)
  add_dependencies(slackline_test WATCHGUARD)
  foreach(slackline_lap IN ITEMS 01 02)
    add_test(NAME slackline_test_pass${slackline_lap} COMMAND slackline_test)
    set_tests_properties(slackline_test_pass${slackline_lap} PROPERTIES LABELS "CONCERTO;SLACKLINE;model;not_release_qualification")
  endforeach()
endif()

# GLONASS RUSHHOUR offline traffic model.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(rushhour_test tests/rushhour_test.cpp)
  target_compile_features(rushhour_test PRIVATE cxx_std_20)
  set_target_properties(rushhour_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(rushhour_test PRIVATE /W4 /permissive-)
  add_dependencies(rushhour_test WATCHGUARD)
  foreach(rushhour_lap IN ITEMS 01 02)
    add_test(NAME rushhour_test_pass${rushhour_lap} COMMAND rushhour_test)
    set_tests_properties(rushhour_test_pass${rushhour_lap} PROPERTIES LABELS "TRAFFICSTAR;CONCERTO;model;not_release_qualification")
  endforeach()
endif()

# GLONASS TIMECULTURA YINYANG offline model.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(yinyang_test tests/yinyang_test.cpp)
  target_compile_features(yinyang_test PRIVATE cxx_std_20)
  set_target_properties(yinyang_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(yinyang_test PRIVATE /W4 /permissive-)
  add_dependencies(yinyang_test WATCHGUARD)
  foreach(yinyang_lap IN ITEMS 01 02)
    add_test(NAME yinyang_test_pass${yinyang_lap} COMMAND yinyang_test)
    set_tests_properties(yinyang_test_pass${yinyang_lap} PROPERTIES LABELS "TIMECULTURA;YINYANG;RUSHHOUR;model;not_release_qualification")
  endforeach()
endif()

# PR451 BLOCKCHANGE native model and link qualification.
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/BLOCKCHANGE_qualification.cmake")

# PR453 BIGLOT B06: model regression, not measured performance.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_executable(GLONASS_UNICORN_B06_test tests/GLONASS_UNICORN_B06_test.cpp)
  target_compile_features(GLONASS_UNICORN_B06_test PRIVATE cxx_std_20)
  set_target_properties(GLONASS_UNICORN_B06_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(GLONASS_UNICORN_B06_test PRIVATE /W4 /permissive-)
  add_dependencies(GLONASS_UNICORN_B06_test WATCHGUARD)
  foreach(b06_lap IN ITEMS 01 02)
    add_test(NAME GLONASS_UNICORN_B06_test_pass${b06_lap} COMMAND GLONASS_UNICORN_B06_test)
    set_tests_properties(GLONASS_UNICORN_B06_test_pass${b06_lap} PROPERTIES
      LABELS "PR453;HAODA;BIGLOT_B06;model;not_release_qualification")
  endforeach()
endif()

# RF23 NATIVE.05: explicit RADIANT candidate roster; source registration is not qualification.
# Opt-in preserves all existing default and archive-only build behavior.
option(SWE_RADIANT_QUALIFICATION "Register twenty RADIANT native regression candidates" OFF)
if(SWE_RADIANT_QUALIFICATION)
  if(NOT BUILD_TESTING OR NOT WIN32 OR NOT MSVC OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    message(FATAL_ERROR "RADIANT|HOLD|native_MSVC_BUILD_TESTING_required")
  endif()
  if(NOT CMAKE_VERSION VERSION_EQUAL "3.30.0")
    message(FATAL_ERROR "RADIANT|HOLD|pinned_CMake_3.30.0_required")
  endif()
  execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --version
    RESULT_VARIABLE radiant_ctest_exit OUTPUT_VARIABLE radiant_ctest_version
    ERROR_VARIABLE radiant_ctest_error OUTPUT_STRIP_TRAILING_WHITESPACE)
  if(NOT radiant_ctest_exit STREQUAL "0" OR
     NOT radiant_ctest_version MATCHES "^ctest version 3[.]30[.]0([\r\n]|$)")
    message(FATAL_ERROR "RADIANT|HOLD|pinned_CTest_3.30.0_required")
  endif()
  set(radiant_roster
    CALCI COMPASS CROWN SOLIDSTAR ARCSTAR SIGMOIDSTAR BOOLEANSTAR HERTZMARK
    QUADRATURE SPECTRUM FILTERSTAR MODULATION MULTIPLEX SIDECHANNEL DWDM
    PENTIBIT MEMORYGON OCTAPLEX SMURF PCMR)
  list(LENGTH radiant_roster radiant_count)
  if(NOT radiant_count EQUAL 20)
    message(FATAL_ERROR "RADIANT|HOLD|roster_count_mismatch")
  endif()
  foreach(radiant_module IN LISTS radiant_roster)
    set(radiant_target "GLONASS_RADIANT_${radiant_module}_test")
    set(radiant_source "${CMAKE_CURRENT_SOURCE_DIR}/tests/${radiant_target}.cpp")
    if(NOT EXISTS "${radiant_source}" OR TARGET "${radiant_target}")
      message(FATAL_ERROR "RADIANT|HOLD|missing_source_or_duplicate_target|${radiant_target}")
    endif()
    add_executable(${radiant_target} "${radiant_source}")
    target_compile_features(${radiant_target} PRIVATE cxx_std_20)
    set_target_properties(${radiant_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    target_compile_options(${radiant_target} PRIVATE /O2 /W4 /permissive-)
    add_dependencies(${radiant_target} WATCHGUARD)
    if(radiant_module STREQUAL "PENTIBIT")
      target_link_libraries(${radiant_target} PRIVATE bcrypt)
    endif()
    add_test(NAME ${radiant_target} COMMAND ${radiant_target})
    set_tests_properties(${radiant_target} PROPERTIES
      LABELS "RADIANT;RF23;candidate;not_release_qualification" RUN_SERIAL TRUE)
  endforeach()
endif()

# PRECISION: single aggregate validation entry point. Existing checks remain.
# Build all ordinary registered targets before running the configured tests.
# This is build/test evidence, not independent release or standards certification.
if(BUILD_TESTING)
  add_executable(precision_test tests/precision_test.cpp)
  target_compile_features(precision_test PRIVATE cxx_std_20)
  set_target_properties(precision_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  add_dependencies(precision_test WATCHGUARD)
  add_test(NAME precision_boolean_airgap_contract COMMAND precision_test)
  add_custom_target(PRECISION
    COMMAND "${CMAKE_CTEST_COMMAND}" --build-config "$<CONFIG>" --output-on-failure --no-tests=error
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    USES_TERMINAL VERBATIM)
  function(swe_precision_dependencies directory)
    get_property(targets DIRECTORY "${directory}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(t IN LISTS targets)
      get_target_property(kind "${t}" TYPE)
      get_target_property(excluded "${t}" EXCLUDE_FROM_ALL)
      if(NOT excluded AND kind MATCHES "^(EXECUTABLE|STATIC_LIBRARY|SHARED_LIBRARY|MODULE_LIBRARY|OBJECT_LIBRARY)$")
        add_dependencies(PRECISION "${t}")
      endif()
    endforeach()
    get_property(children DIRECTORY "${directory}" PROPERTY SUBDIRECTORIES)
    foreach(child IN LISTS children)
      get_property(excluded DIRECTORY "${child}" PROPERTY EXCLUDE_FROM_ALL)
      if(NOT excluded)
        swe_precision_dependencies("${child}")
      endif()
    endforeach()
  endfunction()
  swe_precision_dependencies("${CMAKE_CURRENT_SOURCE_DIR}")
  add_dependencies(PRECISION component_admission)
else()
  add_custom_target(PRECISION
    COMMAND "${CMAKE_COMMAND}" -E echo "PRECISION|HOLD|BUILD_TESTING_disabled"
    COMMAND "${CMAKE_COMMAND}" -E false
    VERBATIM)
endif()
