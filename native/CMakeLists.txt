cmake_minimum_required(VERSION 3.20)
project(morse_native_dsp LANGUAGES CXX)
include("${CMAKE_CURRENT_SOURCE_DIR}/../tools/windows/clang-cl.cmake")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MORSE_CONFIG "release" CACHE STRING "Build configuration (release, o2, debug, asan, tsan, lsan)")
option(MORSE_RUNTIME_COMPACT "Enable GEA_RUNTIME_COMPACT_ALLOCATION=1 (preserves multithreading)" OFF)
set(MORSE_GENERATED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/generated")
set(MORSE_SOURCES_FILE "${MORSE_GENERATED_DIR}/geatsc-sources.txt")

if(NOT EXISTS "${MORSE_SOURCES_FILE}")
  message(FATAL_ERROR "Missing ${MORSE_SOURCES_FILE}. Run `npm run native:generate` before configuring CMake.")
endif()

file(STRINGS "${MORSE_SOURCES_FILE}" RAW_GEA_SOURCES)
set(GEA_SOURCES "")
foreach(src IN LISTS RAW_GEA_SOURCES)
  string(STRIP "${src}" src_trimmed)
  if(NOT "${src_trimmed}" STREQUAL "")
    if(IS_ABSOLUTE "${src_trimmed}")
      list(APPEND GEA_SOURCES "${src_trimmed}")
    else()
      list(APPEND GEA_SOURCES "${MORSE_GENERATED_DIR}/${src_trimmed}")
    endif()
  endif()
endforeach()

set(MORSE_IS_SANITIZER OFF)
if(MORSE_CONFIG STREQUAL "san" OR MORSE_CONFIG STREQUAL "asan" OR MORSE_CONFIG STREQUAL "tsan" OR MORSE_CONFIG STREQUAL "lsan")
  set(MORSE_IS_SANITIZER ON)
endif()

if(MSVC AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR
    "Raw MSVC cl.exe cannot compile GeaStack's gea_runtime.h (uses GCC/Clang builtins). "
    "On Windows x64, configure with clang-cl: `-T ClangCL` or `-G Ninja -DCMAKE_CXX_COMPILER=clang-cl`."
  )
endif()

if(MSVC)
  set(MORSE_COMMON_FLAGS /W3 /fp:precise -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare -Wno-missing-field-initializers)
  set(MORSE_LINK_FLAGS "")
  if(MORSE_CONFIG STREQUAL "debug")
    list(APPEND MORSE_COMMON_FLAGS /Od /Zi)
  else()
    list(APPEND MORSE_COMMON_FLAGS /O2 /DNDEBUG)
  endif()
else()
  set(MORSE_COMMON_FLAGS
    -fno-fast-math
    -fPIC
    -Wall
    -Wextra
    -Wno-unused-parameter
    -Wno-unused-variable
    -Wno-unused-but-set-variable
    -Wno-sign-compare
    -Wno-missing-field-initializers
  )
  if(MORSE_CONFIG STREQUAL "san" OR MORSE_CONFIG STREQUAL "asan")
    list(APPEND MORSE_COMMON_FLAGS -O1 -g1 -fsanitize=address,undefined -fno-omit-frame-pointer)
    set(MORSE_LINK_FLAGS -fsanitize=address,undefined)
  elseif(MORSE_CONFIG STREQUAL "tsan")
    list(APPEND MORSE_COMMON_FLAGS -O1 -g1 -fsanitize=thread -fno-omit-frame-pointer)
    set(MORSE_LINK_FLAGS -fsanitize=thread)
  elseif(MORSE_CONFIG STREQUAL "lsan")
    list(APPEND MORSE_COMMON_FLAGS -O1 -g1 -fsanitize=leak -fno-omit-frame-pointer)
    set(MORSE_LINK_FLAGS -fsanitize=leak)
  elseif(MORSE_CONFIG STREQUAL "o2")
    list(APPEND MORSE_COMMON_FLAGS -O2 -DNDEBUG)
    set(MORSE_LINK_FLAGS "")
  elseif(MORSE_CONFIG STREQUAL "debug")
    list(APPEND MORSE_COMMON_FLAGS -O0 -g)
    set(MORSE_LINK_FLAGS "")
  else()
    list(APPEND MORSE_COMMON_FLAGS -O3 -DNDEBUG)
    set(MORSE_LINK_FLAGS "")
  endif()
endif()

if(MORSE_RUNTIME_COMPACT)
  add_compile_definitions(GEA_RUNTIME_COMPACT_ALLOCATION=1)
endif()

find_package(Threads REQUIRED)

if(EXISTS "${MORSE_GENERATED_DIR}/morse_native_entry.hpp")
  add_library(morse_geastack STATIC ${GEA_SOURCES})
  target_include_directories(morse_geastack PUBLIC "${MORSE_GENERATED_DIR}")
  target_compile_options(morse_geastack PRIVATE ${MORSE_COMMON_FLAGS})
  target_precompile_headers(morse_geastack PRIVATE "${MORSE_GENERATED_DIR}/morse_native_entry.hpp")

  add_library(morse_c_api STATIC "${CMAKE_CURRENT_SOURCE_DIR}/adapter/morse_c_api.cpp")
  target_include_directories(morse_c_api PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/adapter")
  target_link_libraries(morse_c_api PUBLIC morse_geastack Threads::Threads)
  target_compile_options(morse_c_api PRIVATE ${MORSE_COMMON_FLAGS})
  target_precompile_headers(morse_c_api REUSE_FROM morse_geastack)
else()
  add_library(morse_c_api STATIC "${CMAKE_CURRENT_SOURCE_DIR}/adapter/morse_c_api.cpp")
  target_include_directories(morse_c_api PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/adapter" PRIVATE "${MORSE_GENERATED_DIR}")
  target_link_libraries(morse_c_api PUBLIC Threads::Threads)
  target_compile_options(morse_c_api PRIVATE ${MORSE_COMMON_FLAGS})
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

function(morse_apply_wrap target)
  if(MORSE_IS_SANITIZER OR MSVC OR APPLE)
    target_compile_definitions(${target} PRIVATE MORSE_ALLOC_NO_WRAP=1)
    target_link_options(${target} PRIVATE ${MORSE_LINK_FLAGS})
  else()
    target_link_options(${target} PRIVATE
      ${MORSE_LINK_FLAGS}
      -Wl,--wrap=malloc
      -Wl,--wrap=calloc
      -Wl,--wrap=realloc
      -Wl,--wrap=free
    )
  endif()
endfunction()

add_executable(morse_native_runner "${CMAKE_CURRENT_SOURCE_DIR}/runner/morse_native_runner.cpp")
target_link_libraries(morse_native_runner PRIVATE morse_c_api)
target_compile_options(morse_native_runner PRIVATE ${MORSE_COMMON_FLAGS})
target_link_options(morse_native_runner PRIVATE ${MORSE_LINK_FLAGS})

add_executable(morse_native_parity "${CMAKE_CURRENT_SOURCE_DIR}/runner/morse_native_parity.cpp")
target_link_libraries(morse_native_parity PRIVATE morse_c_api)
target_compile_options(morse_native_parity PRIVATE ${MORSE_COMMON_FLAGS})
target_link_options(morse_native_parity PRIVATE ${MORSE_LINK_FLAGS})

add_executable(morse_native_allocation_test "${CMAKE_CURRENT_SOURCE_DIR}/allocation/morse_native_allocation_test.cpp")
target_link_libraries(morse_native_allocation_test PRIVATE morse_c_api)
target_compile_options(morse_native_allocation_test PRIVATE ${MORSE_COMMON_FLAGS})
morse_apply_wrap(morse_native_allocation_test)

add_executable(morse_native_benchmark "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/morse_native_benchmark.cpp")
target_include_directories(morse_native_benchmark PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks")
target_link_libraries(morse_native_benchmark PRIVATE morse_c_api)
target_compile_options(morse_native_benchmark PRIVATE ${MORSE_COMMON_FLAGS})
target_link_options(morse_native_benchmark PRIVATE ${MORSE_LINK_FLAGS})

add_executable(morse_native_memory_profile "${CMAKE_CURRENT_SOURCE_DIR}/allocation/morse_native_memory_profile.cpp")
target_link_libraries(morse_native_memory_profile PRIVATE morse_c_api)
target_compile_options(morse_native_memory_profile PRIVATE ${MORSE_COMMON_FLAGS})
morse_apply_wrap(morse_native_memory_profile)

add_executable(morse_native_alloc_trace "${CMAKE_CURRENT_SOURCE_DIR}/allocation/morse_native_alloc_trace.cpp")
target_link_libraries(morse_native_alloc_trace PRIVATE morse_c_api)
target_compile_options(morse_native_alloc_trace PRIVATE ${MORSE_COMMON_FLAGS})
if(NOT MSVC)
  target_compile_options(morse_native_alloc_trace PRIVATE -g1 -fno-omit-frame-pointer)
  target_link_options(morse_native_alloc_trace PRIVATE -rdynamic)
endif()
morse_apply_wrap(morse_native_alloc_trace)

add_executable(morse_alloc_negative_fixture "${CMAKE_CURRENT_SOURCE_DIR}/allocation/morse_alloc_negative_fixture.cpp")
target_compile_options(morse_alloc_negative_fixture PRIVATE ${MORSE_COMMON_FLAGS})
morse_apply_wrap(morse_alloc_negative_fixture)

add_executable(morse_native_concurrency_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/morse_native_concurrency_test.cpp")
target_link_libraries(morse_native_concurrency_test PRIVATE morse_c_api)
target_compile_options(morse_native_concurrency_test PRIVATE ${MORSE_COMMON_FLAGS})
morse_apply_wrap(morse_native_concurrency_test)

add_executable(morse_native_buffer_safety_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/morse_native_buffer_safety_test.cpp")
target_link_libraries(morse_native_buffer_safety_test PRIVATE morse_c_api)
target_compile_options(morse_native_buffer_safety_test PRIVATE ${MORSE_COMMON_FLAGS})
target_link_options(morse_native_buffer_safety_test PRIVATE ${MORSE_LINK_FLAGS})
