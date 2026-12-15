# SPDX-License-Identifier: 0BSD
# Native MSVC only; no network, no filesystem-writing test invocation.
if(MSVC AND WIN32 AND BUILD_TESTING)
  add_library(blockchange_native STATIC
    native/BLOCKCHANGE_PAGEFILE_NATIVE.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_INSPECT.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.cpp
    native/BLOCKCHANGE_THAIZARKEEPERS_OBSERVE.cpp
    native/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.cpp)
  target_compile_features(blockchange_native PUBLIC cxx_std_20)
  set_target_properties(blockchange_native PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_link_libraries(blockchange_native PRIVATE kernel32)
  add_dependencies(blockchange_native WATCHGUARD)
  # Explicit operator-run disk fixture: build only, never automatic CTest.
  add_executable(BLOCKCHANGE_THAIZARKEEPERS_DISK_test
    tests/BLOCKCHANGE_THAIZARKEEPERS_DISK_test.cpp)
  target_compile_features(BLOCKCHANGE_THAIZARKEEPERS_DISK_test PRIVATE cxx_std_20)
  set_target_properties(BLOCKCHANGE_THAIZARKEEPERS_DISK_test PROPERTIES
    CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
  target_link_libraries(BLOCKCHANGE_THAIZARKEEPERS_DISK_test PRIVATE blockchange_native)
  add_dependencies(BLOCKCHANGE_THAIZARKEEPERS_DISK_test WATCHGUARD)
  foreach(bc_target IN ITEMS CGMPX_test BITTPARING_test BITTPARING_BINDER_test
      BLOCKCHANGE_test BLOCKCHANGE_PAGEFILE_test BLOCKCHANGE_PAGEFILE_ALLOCATOR_test
      BLOCKCHANGE_PAGEFILE_WRITEBACK_test BLOCKCHANGE_PAGEFILE_QUARANTINE_test
      BLOCKCHANGE_PAGEFILE_MULTIPAGE_test BLOCKCHANGE_PAGEFILE_BATCH_SCAN_test
      BLOCKCHANGE_PAGEFILE_BOUNDARY_test
      BLOCKCHANGE_QJECTS_test
      BLOCKCHANGE_QJECTS_EVIDENCE_test
      BLOCKCHANGE_HIERARCHY_test
      BLOCKCHANGE_DIMEPIECE_RECEIPT_test
      BLOCKCHANGE_COREAO_test
      BLOCKCHANGE_INTERRUPTION_test
      BLOCKCHANGE_PRECISION_EVIDENCE_test
      BLOCKCHANGE_PRECISION_WIRE_test
      BLOCKCHANGE_THAIZARKEEPERS_RECEIPT_test
      BLOCKCHANGE_PAGEFILE_NATIVE_LINK_test)
    add_executable(${bc_target} tests/${bc_target}.cpp)
    target_compile_features(${bc_target} PRIVATE cxx_std_20)
    set_target_properties(${bc_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_dependencies(${bc_target} WATCHGUARD)
    if(bc_target STREQUAL "BLOCKCHANGE_PAGEFILE_NATIVE_LINK_test")
      target_link_libraries(${bc_target} PRIVATE blockchange_native)
    endif()
    foreach(bc_pass IN ITEMS 01 02)
      add_test(NAME ${bc_target}_pass${bc_pass} COMMAND ${bc_target})
      set_tests_properties(${bc_target}_pass${bc_pass} PROPERTIES
        LABELS "PR451;BLOCKCHANGE;repeatability;not_release_qualification")
    endforeach()
  endforeach()
endif()
