# SPDX-License-Identifier: 0BSD
# Native MSVC only; no network, no filesystem-writing test invocation.
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" AND WIN32 AND BUILD_TESTING)
  add_library(blockchange_native STATIC
    native/BLOCKCHANGE_PAGEFILE_NATIVE.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_INSPECT.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH.cpp
    native/BLOCKCHANGE_PAGEFILE_NATIVE_BATCH_INSPECT.cpp
    native/BLOCKCHANGE_THAIZARKEEPERS_OBSERVE.cpp
    native/BLOCKCHANGE_THAIZARKEEPERS_NATIVE_ARCHIVE.cpp
    native/BLOCKCHANGE_PRECISION_NATIVE.cpp
    native/SILVERLINE_BLOCKCHAIN_NATIVE.cpp)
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
  include("${CMAKE_CURRENT_LIST_DIR}/BLOCKCHANGE_roster.cmake")
  # Generate the C++ registry from the exact same source as CTest.
  set(bc_registry "// SPDX-License-Identifier: 0BSD\n#pragma once\nnamespace GLONASS::BLOCKCHANGE::PRECISION::ROSTER {\ninline constexpr const char* automatic_names[]={\n")
  foreach(bc_name IN LISTS BLOCKCHANGE_AUTOMATIC_TARGETS)
    string(APPEND bc_registry "  \"${bc_name}\",\n")
  endforeach()
  string(APPEND bc_registry "};\ninline constexpr const char* manual_name=\"${BLOCKCHANGE_MANUAL_TARGET}\";\n}\n")
  file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/BLOCKCHANGE_roster_generated.hpp" CONTENT "${bc_registry}")
  foreach(bc_target IN LISTS BLOCKCHANGE_AUTOMATIC_TARGETS)
    add_executable(${bc_target} tests/${bc_target}.cpp)
    target_include_directories(${bc_target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    target_compile_features(${bc_target} PRIVATE cxx_std_20)
    set_target_properties(${bc_target} PROPERTIES
      CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_dependencies(${bc_target} WATCHGUARD)
    if(bc_target STREQUAL "BLOCKCHANGE_PAGEFILE_NATIVE_LINK_test" OR
       bc_target STREQUAL "BLOCKCHANGE_PRECISION_COLLECT_test" OR
       bc_target STREQUAL "SILVERLINE_BLOCKCHAIN_NATIVE_test")
      target_link_libraries(${bc_target} PRIVATE blockchange_native)
    endif()
    foreach(bc_pass IN ITEMS 01 02)
      add_test(NAME ${bc_target}_pass${bc_pass} COMMAND ${bc_target})
      set_tests_properties(${bc_target}_pass${bc_pass} PROPERTIES
        LABELS "PR451;BLOCKCHANGE;repeatability;not_release_qualification")
    endforeach()
  endforeach()
endif()
