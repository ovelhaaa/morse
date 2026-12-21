cmake_minimum_required(VERSION 3.20)
project(morse_plugin VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(MORSE_BUILD_VST3 "Build Steinberg VST3 plugin bundle (requires VST3 SDK)" OFF)
option(MORSE_BUILD_TESTS "Build MORSE plugin host simulation & parity tests" ON)
option(MORSE_BUILD_BENCHMARKS "Build MORSE native/plugin benchmarks" OFF)
option(MORSE_RUNTIME_COMPACT "Enable GEA_RUNTIME_COMPACT_ALLOCATION=1 (preserves multithreading)" ON)
option(MORSE_ENABLE_SANITIZERS "Enable ASan + UBSan" OFF)
option(MORSE_ENABLE_TSAN "Enable TSan" OFF)

set(MORSE_VST3_SDK_DIR "" CACHE PATH "Path to pre-downloaded Steinberg VST3 SDK v3.7.12_build_20")
set(MORSE_VST3_SDK_TAG "v3.7.12_build_20" CACHE STRING "Pinned Steinberg VST3 SDK Git tag")

set(MORSE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(MORSE_NATIVE_DIR "${MORSE_ROOT}/native")
set(MORSE_GEN_DIR "${MORSE_NATIVE_DIR}/generated")
set(MORSE_ADAPTER_DIR "${MORSE_NATIVE_DIR}/adapter")

if(NOT EXISTS "${MORSE_GEN_DIR}/geatsc-sources.txt")
  message(FATAL_ERROR "Missing native/generated/geatsc-sources.txt. Run `npm run native:generate` first.")
endif()

file(STRINGS "${MORSE_GEN_DIR}/geatsc-sources.txt" MORSE_RAW_GEN_SOURCES)
set(MORSE_GEN_SOURCES "")
foreach(src ${MORSE_RAW_GEN_SOURCES})
  string(STRIP "${src}" src_trimmed)
  if(NOT "${src_trimmed}" STREQUAL "")
    get_filename_component(src_name "${src_trimmed}" NAME)
    list(APPEND MORSE_GEN_SOURCES "${MORSE_GEN_DIR}/${src_name}")
  endif()
endforeach()

# 1. GeaStack-generated C++20 DSP static library
add_library(morse_geastack STATIC ${MORSE_GEN_SOURCES})
target_include_directories(morse_geastack PUBLIC "${MORSE_GEN_DIR}")

# 2. MORSE C ABI v2 static library
add_library(morse_c_api STATIC "${MORSE_ADAPTER_DIR}/morse_c_api.cpp")
target_include_directories(morse_c_api PUBLIC "${MORSE_ADAPTER_DIR}" PRIVATE "${MORSE_GEN_DIR}")
target_link_libraries(morse_c_api PUBLIC morse_geastack)

# 3. Host-agnostic plugin engine core
add_library(morse_plugin_core STATIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common/MorsePluginEngine.cpp"
)
target_include_directories(morse_plugin_core PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common"
  "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
  "${MORSE_ADAPTER_DIR}"
)
target_link_libraries(morse_plugin_core PUBLIC morse_c_api)

set(MORSE_COMMON_TARGETS morse_geastack morse_c_api morse_plugin_core)
foreach(tgt ${MORSE_COMMON_TARGETS})
  if(MORSE_RUNTIME_COMPACT)
    target_compile_definitions(${tgt} PUBLIC GEA_RUNTIME_COMPACT_ALLOCATION=1)
  endif()
  if(MSVC)
    target_compile_options(${tgt} PRIVATE /fp:precise /W3)
  else()
    target_compile_options(${tgt} PRIVATE -fno-fast-math -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers)
    if(MORSE_ENABLE_SANITIZERS)
      target_compile_options(${tgt} PUBLIC -O1 -g1 -fsanitize=address,undefined -fno-omit-frame-pointer)
      target_link_options(${tgt} PUBLIC -fsanitize=address,undefined)
    elseif(MORSE_ENABLE_TSAN)
      target_compile_options(${tgt} PUBLIC -O1 -g1 -fsanitize=thread -fno-omit-frame-pointer)
      target_link_options(${tgt} PUBLIC -fsanitize=thread)
    endif()
  endif()
endforeach()

# 4. Plugin host simulation, parity (Layer C/D), state, and V01-V25 test executable
if(MORSE_BUILD_TESTS)
  add_executable(morse_plugin_host_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/HostSimulation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginParity.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginStateTests.cpp"
  )
  target_include_directories(morse_plugin_host_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/common"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests"
    "${MORSE_ADAPTER_DIR}"
  )
  target_link_libraries(morse_plugin_host_tests PRIVATE morse_plugin_core)
  if(UNIX AND NOT APPLE)
    target_link_libraries(morse_plugin_host_tests PRIVATE pthread m)
    if(NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
      target_link_options(morse_plugin_host_tests PRIVATE
        -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
      )
    else()
      target_compile_definitions(morse_plugin_host_tests PRIVATE MORSE_ALLOC_NO_WRAP=1)
    endif()
  endif()
endif()

# 5. Steinberg VST3 plugin target (pinned SDK v3.7.12_build_20)
if(MORSE_BUILD_VST3)
  if(MORSE_VST3_SDK_DIR AND EXISTS "${MORSE_VST3_SDK_DIR}/CMakeLists.txt")
    set(SMTG_VST3_SDK_ROOT "${MORSE_VST3_SDK_DIR}")
  else()
    include(FetchContent)
    set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
    set(SMTG_ADD_VSTGUI OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
      vst3sdk
      GIT_REPOSITORY https://github.com/steinbergmedia/vst3sdk.git
      GIT_TAG "${MORSE_VST3_SDK_TAG}"
      GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(vst3sdk)
    set(SMTG_VST3_SDK_ROOT "${vst3sdk_SOURCE_DIR}")
  endif()

  if(NOT TARGET sdk)
    set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
    set(SMTG_ADD_VSTGUI OFF CACHE BOOL "" FORCE)
    add_subdirectory("${SMTG_VST3_SDK_ROOT}" "${CMAKE_BINARY_DIR}/vst3sdk" EXCLUDE_FROM_ALL)
  endif()

  smtg_add_vst3plugin(MORSE
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseProcessor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseController.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseFactory.cpp"
  )
  target_compile_definitions(MORSE PRIVATE MORSE_HAS_VST3_SDK=1)
  target_link_libraries(MORSE PRIVATE sdk morse_plugin_core)
  smtg_target_setup_universal_binary(MORSE)
endif()
