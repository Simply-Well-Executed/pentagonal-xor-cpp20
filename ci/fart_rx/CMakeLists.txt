# SPDX-License-Identifier: 0BSD
cmake_minimum_required(VERSION 3.30.0)
if(NOT CMAKE_VERSION STREQUAL "3.30.0" OR NOT CMAKE_HOST_WIN32)
  message(FATAL_ERROR "FART_RX HOLD: native Windows and CMake 3.30.0 required")
endif()
project(FartRx LANGUAGES CXX)
if(NOT MSVC OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message(FATAL_ERROR "FART_RX HOLD: native MSVC required")
endif()
enable_testing()
add_library(fart_wia STATIC ../../native/PRINTEXAS_FART_WIA.cpp)
target_link_libraries(fart_wia PRIVATE ole32 oleaut32 wiaguid)
add_executable(fart_rx_test ../../tests/PRINTEXAS_FART_RX_test.cpp)
foreach(t IN ITEMS fart_wia fart_rx_test)
  set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(${t} PRIVATE /W4 /permissive-)
endforeach()
add_test(NAME FART_RX_identity COMMAND fart_rx_test)

add_executable(fart_acquire_test ../../tests/PRINTEXAS_FART_ACQUIRE_test.cpp)
set_target_properties(fart_acquire_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_acquire_test PRIVATE /W4 /permissive-)
add_test(NAME FART_RX_acquisition_custody COMMAND fart_acquire_test)

target_sources(fart_wia PRIVATE ../../native/PRINTEXAS_FART_TRANSFER.cpp ../../native/PRINTEXAS_FART_HASH.cpp)
target_link_libraries(fart_wia PRIVATE bcrypt ole32 oleaut32 wiaguid uuid)

add_executable(fart_widths_test ../../tests/PRINTEXAS_FART_WIDTHS_test.cpp)
set_target_properties(fart_widths_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_widths_test PRIVATE /W4 /permissive-)
add_test(NAME FART_RX_widths COMMAND fart_widths_test)

add_executable(goldilocks_vec9a_test ../../tests/PRINTEXAS_GOLDILOCKS_VEC9A_test.cpp)
set_target_properties(goldilocks_vec9a_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(goldilocks_vec9a_test PRIVATE /W4 /permissive-)
add_test(NAME PRINTEXAS_GOLDILOCKS_VEC9A COMMAND goldilocks_vec9a_test)

add_executable(hypernion_test ../../tests/PRINTEXAS_HYPERNION_test.cpp)
set_target_properties(hypernion_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(hypernion_test PRIVATE /W4 /permissive-)
add_test(NAME PRINTEXAS_HYPERNION COMMAND hypernion_test)

add_executable(faecalculator_test ../../tests/PRINTEXAS_FAECALCULATOR_test.cpp)
set_target_properties(faecalculator_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(faecalculator_test PRIVATE /W4 /permissive-)
add_test(NAME PRINTEXAS_FAECALCULATOR COMMAND faecalculator_test)

# Hardware-free local stream and intent qualification.
add_executable(fart_stream_intent_test ../../tests/PRINTEXAS_FART_STREAM_INTENT_test.cpp)
set_target_properties(fart_stream_intent_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_stream_intent_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_stream_intent_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_stream_intent COMMAND fart_stream_intent_test)

# Explicit acquisition API compiles with native exception handling.
target_compile_options(fart_wia PRIVATE /EHsc)
add_executable(fart_terminal_test ../../tests/PRINTEXAS_FART_TERMINAL_test.cpp)
set_target_properties(fart_terminal_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_terminal_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_terminal_test PRIVATE fart_wia ole32 uuid bcrypt)
add_test(NAME FART_RX_terminal_recovery COMMAND fart_terminal_test)

# Exploratory BWP and local-only durable FIFO qualification.
add_executable(bwp_test ../../tests/PRINTEXAS_BWP_test.cpp)
set_target_properties(bwp_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(bwp_test PRIVATE /W4 /permissive-)
add_test(NAME PRINTEXAS_BWP_ARCSIGN COMMAND bwp_test)

add_executable(goldilocks_journal_test ../../tests/PRINTEXAS_GOLDILOCKS_JOURNAL_test.cpp)
set_target_properties(goldilocks_journal_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(goldilocks_journal_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(goldilocks_journal_test PRIVATE ole32 uuid bcrypt)
add_test(NAME GOLDILOCKS_durable_replay COMMAND goldilocks_journal_test)

# REGENERON and read-only pixel admission, no hardware invocation.
add_executable(regeneron_test ../../tests/PRINTEXAS_REGENERON_test.cpp)
set_target_properties(regeneron_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(regeneron_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(regeneron_test PRIVATE ole32 uuid bcrypt)
add_test(NAME GOLDILOCKS_REGENERON COMMAND regeneron_test)

add_executable(fart_pixels_test ../../tests/PRINTEXAS_FART_PIXELS_test.cpp)
set_target_properties(fart_pixels_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_pixels_test PRIVATE /W4 /permissive-)
add_test(NAME FART_RX_pixels_dream COMMAND fart_pixels_test)

# Admitted immutable original reader, local synthetic BMP only.
add_executable(fart_admitted_source_test ../../tests/PRINTEXAS_FART_ADMITTED_SOURCE_test.cpp)
set_target_properties(fart_admitted_source_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_admitted_source_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_admitted_source_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_admitted_source COMMAND fart_admitted_source_test)

# Non-destructive crash-window classification and explicit repair fixture.
add_executable(regeneron_recovery_test ../../tests/PRINTEXAS_REGENERON_RECOVERY_test.cpp)
set_target_properties(regeneron_recovery_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(regeneron_recovery_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(regeneron_recovery_test PRIVATE ole32 uuid bcrypt)
add_test(NAME GOLDILOCKS_REGENERON_cross_store COMMAND regeneron_recovery_test)

# Synthetic two-segment DREAM, local PDF candidate and isolated worker.
add_executable(fart_multi_segment_test ../../tests/PRINTEXAS_FART_MULTI_SEGMENT_test.cpp)
add_executable(fart_pdf_test ../../tests/PRINTEXAS_FART_PDF_test.cpp)
add_executable(memory_job_test ../../tests/PRINTEXAS_MEMORY_JOB_test.cpp)
foreach(t IN ITEMS fart_multi_segment_test fart_pdf_test memory_job_test)
  set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(${t} PRIVATE /W4 /permissive- /EHsc)
  target_link_libraries(${t} PRIVATE ole32 uuid bcrypt)
endforeach()
add_test(NAME FART_RX_multi_segment COMMAND fart_multi_segment_test)
add_test(NAME FART_RX_pdf_candidate COMMAND fart_pdf_test)
add_test(NAME HYPERNION_worker_job COMMAND memory_job_test)
set_tests_properties(HYPERNION_worker_job PROPERTIES TIMEOUT 60)

# Actual RX_DREAM destination -> independently reconciled local PDF candidate.
add_executable(fart_dream_pdf_test ../../tests/PRINTEXAS_FART_DREAM_PDF_test.cpp)
set_target_properties(fart_dream_pdf_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_dream_pdf_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_dream_pdf_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_dream_destination_pdf COMMAND fart_dream_pdf_test)

# Page-buffered destination spool: synthetic sink only.
add_executable(fart_spool_test ../../tests/PRINTEXAS_FART_SPOOL_test.cpp)
set_target_properties(fart_spool_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_spool_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_spool_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_spool_blocks COMMAND fart_spool_test)

# Force native WIA/COM linking without any provider/device invocation.
add_executable(fart_native_link_test ../../tests/PRINTEXAS_FART_NATIVE_LINK_test.cpp)
set_target_properties(fart_native_link_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_native_link_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_native_link_test PRIVATE fart_wia ole32 oleaut32 wiaguid uuid bcrypt)
add_test(NAME FART_RX_native_link COMMAND fart_native_link_test)

# Bounded traversal, independent mathematical oracles and concurrent ledger.
add_executable(goldilocks_traversal_test ../../tests/PRINTEXAS_GOLDILOCKS_TRAVERSAL_test.cpp)
add_executable(faecalculator_oracle_test ../../tests/PRINTEXAS_FAECALCULATOR_ORACLE_test.cpp)
add_executable(memory_concurrent_test ../../tests/PRINTEXAS_MEMORY_CONCURRENT_test.cpp)
foreach(t IN ITEMS goldilocks_traversal_test faecalculator_oracle_test memory_concurrent_test)
  set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_compile_options(${t} PRIVATE /W4 /permissive-)
endforeach()
target_compile_options(memory_concurrent_test PRIVATE /EHsc)
target_link_libraries(memory_concurrent_test PRIVATE ole32 uuid bcrypt)
add_test(NAME GOLDILOCKS_nested_traversal COMMAND goldilocks_traversal_test)
add_test(NAME FAECALCULATOR_independent_oracle COMMAND faecalculator_oracle_test)
add_test(NAME HYPERNION_concurrent_admission COMMAND memory_concurrent_test)
set_tests_properties(HYPERNION_concurrent_admission PROPERTIES TIMEOUT 30)

# Full-volume six-direction traversal and hierarchical complete gridmaps.
add_executable(goldilocks_six_direction_test ../../tests/PRINTEXAS_GOLDILOCKS_SIX_DIRECTION_test.cpp)
add_executable(goldilocks_gridmap_test ../../tests/PRINTEXAS_GOLDILOCKS_GRIDMAP_test.cpp)
foreach(t IN ITEMS goldilocks_six_direction_test goldilocks_gridmap_test)
 set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
 target_compile_options(${t} PRIVATE /W4 /permissive-)
endforeach()
add_test(NAME GOLDILOCKS_six_direction COMMAND goldilocks_six_direction_test)
add_test(NAME GOLDILOCKS_complete_gridmap COMMAND goldilocks_gridmap_test)

# Rational pi enclosure, typed custody projection and concurrent process limits.
add_executable(faecalculator_pi_bounds_test ../../tests/PRINTEXAS_FAECALCULATOR_PI_BOUNDS_test.cpp)
add_executable(vec9a_typed_test ../../tests/PRINTEXAS_VEC9A_TYPED_test.cpp)
add_executable(memory_multiprocess_test ../../tests/PRINTEXAS_MEMORY_MULTIPROCESS_test.cpp)
foreach(t IN ITEMS faecalculator_pi_bounds_test vec9a_typed_test memory_multiprocess_test)
 set_target_properties(${t} PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
 target_compile_options(${t} PRIVATE /W4 /permissive-)
endforeach()
target_compile_options(memory_multiprocess_test PRIVATE /EHsc)
target_link_libraries(memory_multiprocess_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FAECALCULATOR_pi_bounds COMMAND faecalculator_pi_bounds_test)
add_test(NAME Vec9a_typed_custody COMMAND vec9a_typed_test)
add_test(NAME HYPERNION_multiprocess_memory COMMAND memory_multiprocess_test)
set_tests_properties(HYPERNION_multiprocess_memory PROPERTIES TIMEOUT 90)

# Isolated exploratory STANDARDS five-lateral-face model.
add_executable(standards_test ../../tests/PRINTEXAS_STANDARDS_test.cpp)
set_target_properties(standards_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(standards_test PRIVATE /W4 /permissive-)
add_test(NAME STANDARDS_hydromaster_precision COMMAND standards_test)

# Independent geometric KERNING / SLICE OF PIE certificate.
add_executable(standards_slice_of_pie_test ../../tests/PRINTEXAS_STANDARDS_SLICE_OF_PIE_test.cpp)
set_target_properties(standards_slice_of_pie_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(standards_slice_of_pie_test PRIVATE /W4 /permissive-)
add_test(NAME STANDARDS_slice_of_pie_fastpi COMMAND standards_slice_of_pie_test)

# Isolated BUILT ENGINEERING FATHOMS geometry and custody projection.
add_executable(built_engineering_fathoms_test ../../tests/PRINTEXAS_BUILT_ENGINEERING_FATHOMS_test.cpp)
set_target_properties(built_engineering_fathoms_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(built_engineering_fathoms_test PRIVATE /W4 /permissive-)
add_test(NAME FATHOMS_garden_quadrant_custody COMMAND built_engineering_fathoms_test)

# anena: isolated symbolic co-pilot display, no flight authority.
add_executable(anena_test ../../tests/PRINTEXAS_ANENA_test.cpp)
set_target_properties(anena_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(anena_test PRIVATE /W4 /permissive-)
add_test(NAME ANENA_symbolic_fastpi_hypernion COMMAND anena_test)

# Independent mathematical pi review; no flight or release authority.
add_executable(anena_pi_test ../../tests/PRINTEXAS_ANENA_PI_test.cpp)
set_target_properties(anena_pi_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(anena_pi_test PRIVATE /W4 /permissive-)
add_test(NAME ANENA_pi_independent_enclosures COMMAND anena_pi_test)

# NORP: fictional archive annotation with BANJO symbolic enclosure.
add_executable(norp_test ../../tests/PRINTEXAS_NORP_test.cpp)
set_target_properties(norp_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(norp_test PRIVATE /W4 /permissive-)
add_test(NAME NORP_banjo_fiction_custody COMMAND norp_test)

# Logical HOPSCOTCH completion and canonical handoff; no hardware or dispatch.
add_executable(goldilocks_preparation_test ../../tests/PRINTEXAS_GOLDILOCKS_PREPARATION_test.cpp)
set_target_properties(goldilocks_preparation_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(goldilocks_preparation_test PRIVATE /W4 /permissive-)
add_test(NAME GOLDILOCKS_preparation_order COMMAND goldilocks_preparation_test)

# Supplemental acquisition custody fixture; historical test IDs unchanged.
add_executable(fart_dispatch_guard_test ../../tests/PRINTEXAS_FART_DISPATCH_GUARD_test.cpp)
set_target_properties(fart_dispatch_guard_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_dispatch_guard_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_dispatch_guard_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_dispatch_guard COMMAND fart_dispatch_guard_test)

# Supplemental terminal publication identity fixture; no scan or overwrite.
add_executable(fart_terminal_identity_test ../../tests/PRINTEXAS_FART_TERMINAL_IDENTITY_test.cpp)
set_target_properties(fart_terminal_identity_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
target_compile_options(fart_terminal_identity_test PRIVATE /W4 /permissive- /EHsc)
target_link_libraries(fart_terminal_identity_test PRIVATE ole32 uuid bcrypt)
add_test(NAME FART_RX_terminal_identity COMMAND fart_terminal_identity_test)
