cmake_minimum_required(VERSION 3.20)
project(morse_plugin VERSION 0.3.2.1 LANGUAGES CXX)
include("${CMAKE_CURRENT_SOURCE_DIR}/../tools/windows/clang-cl.cmake")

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
option(MORSE_RUN_VST_VALIDATOR "Run Steinberg official VST3 validator on MORSE.vst3" ON)
option(MORSE_ENABLE_EXPERIMENTAL_GUI "Legacy M2.6 alias for MORSE_GUI_BACKEND=OFFSCREEN" OFF)

# Explicit M2.7 GUI Backend selection: NONE (Generic) | OFFSCREEN | VSTGUI
set(MORSE_GUI_BACKEND "NONE" CACHE STRING "GUI backend for MORSE.vst3: NONE, OFFSCREEN, or VSTGUI")
set_property(CACHE MORSE_GUI_BACKEND PROPERTY STRINGS NONE OFFSCREEN VSTGUI)

string(TOUPPER "${MORSE_GUI_BACKEND}" MORSE_GUI_BACKEND_UPPER)
if(MORSE_ENABLE_EXPERIMENTAL_GUI AND MORSE_GUI_BACKEND_UPPER STREQUAL "NONE")
  set(MORSE_GUI_BACKEND_UPPER "OFFSCREEN")
endif()
if(NOT MORSE_GUI_BACKEND_UPPER MATCHES "^(NONE|OFFSCREEN|VSTGUI)$")
  message(FATAL_ERROR "Invalid MORSE_GUI_BACKEND='${MORSE_GUI_BACKEND}'. Expected NONE, OFFSCREEN, or VSTGUI.")
endif()

# Pinned Steinberg VST3 SDK v3.8.1_build_84 (MIT licensed)
set(MORSE_VST3_SDK_DIR "" CACHE PATH "Path to pre-downloaded Steinberg VST3 SDK v3.8.1_build_84")
set(MORSE_VST3_SDK_TAG "v3.8.1_build_84" CACHE STRING "Pinned Steinberg VST3 SDK Git tag (MIT)")

# Compiler guard for Windows: GeaStack's generated gea_runtime.h uses Clang/GCC
# intrinsics supported by clang-cl (LLVM/MSVC ABI), not raw cl.exe.
if(MSVC AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  message(FATAL_ERROR
    "Raw MSVC cl.exe cannot compile GeaStack's gea_runtime.h (uses GCC/Clang builtins). "
    "On Windows x64, configure with clang-cl: e.g. `-T ClangCL` (Visual Studio generator) "
    "or `-G Ninja -DCMAKE_CXX_COMPILER=clang-cl`."
  )
endif()

set(MORSE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(MORSE_NATIVE_DIR "${MORSE_ROOT}/native")
set(MORSE_GEN_DIR "${MORSE_NATIVE_DIR}/generated")
set(MORSE_ADAPTER_DIR "${MORSE_NATIVE_DIR}/adapter")
set(MORSE_EXP_GUI_ROOT "${MORSE_ROOT}/experiments/geastack-ui")

if(NOT EXISTS "${MORSE_GEN_DIR}/geatsc-sources.txt")
  message(FATAL_ERROR "Missing native/generated/geatsc-sources.txt. Run `npm run native:generate` first.")
endif()

file(STRINGS "${MORSE_GEN_DIR}/geatsc-sources.txt" GEATSC_RAW_LINES)
set(MORSE_GEATSC_SOURCES)
foreach(line IN LISTS GEATSC_RAW_LINES)
  string(STRIP "${line}" clean_line)
  if(clean_line)
    if(EXISTS "${clean_line}")
      list(APPEND MORSE_GEATSC_SOURCES "${clean_line}")
    else()
      get_filename_component(base_name "${clean_line}" NAME)
      if(EXISTS "${MORSE_GEN_DIR}/${base_name}")
        list(APPEND MORSE_GEATSC_SOURCES "${MORSE_GEN_DIR}/${base_name}")
      else()
        message(FATAL_ERROR "Generated source listed in geatsc-sources.txt not found: ${clean_line}")
      endif()
    endif()
  endif()
endforeach()

# 1. GeaStack generated DSP core + C ABI v2 adapter
add_library(morse_geastack STATIC ${MORSE_GEATSC_SOURCES})
target_include_directories(morse_geastack PUBLIC "${MORSE_GEN_DIR}")
if(EXISTS "${MORSE_GEN_DIR}/gea_runtime.h")
  target_precompile_headers(morse_geastack PRIVATE "${MORSE_GEN_DIR}/gea_runtime.h")
endif()
if(MORSE_RUNTIME_COMPACT)
  target_compile_definitions(morse_geastack PUBLIC GEA_RUNTIME_COMPACT_ALLOCATION=1)
endif()

add_library(morse_c_api STATIC "${MORSE_ADAPTER_DIR}/morse_c_api.cpp")
target_include_directories(morse_c_api PUBLIC "${MORSE_ADAPTER_DIR}" "${MORSE_GEN_DIR}")
target_link_libraries(morse_c_api PUBLIC morse_geastack)

# 2. Host-independent MORSE Plugin Core Engine
add_library(morse_plugin_core STATIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common/MorsePluginEngine.cpp"
)
target_include_directories(morse_plugin_core PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common"
  "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
  "${MORSE_ADAPTER_DIR}"
)
target_link_libraries(morse_plugin_core PUBLIC morse_c_api)

foreach(tgt IN ITEMS morse_geastack morse_c_api morse_plugin_core)
  if(MSVC)
    target_compile_definitions(${tgt} PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS _USE_MATH_DEFINES)
    target_compile_options(${tgt} PRIVATE
      /fp:precise /W3 -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare
      -Wno-missing-field-initializers -Wno-deprecated-declarations
    )
  else()
    target_compile_options(${tgt} PRIVATE
      -fno-fast-math -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable
      -Wno-unused-but-set-variable -Wno-sign-compare -Wno-missing-field-initializers
    )
    if(MORSE_ENABLE_SANITIZERS)
      target_compile_options(${tgt} PUBLIC -O1 -g1 -fsanitize=address,undefined -fno-omit-frame-pointer)
      target_link_options(${tgt} PUBLIC -fsanitize=address,undefined)
    elseif(MORSE_ENABLE_TSAN)
      target_compile_options(${tgt} PUBLIC -O1 -g1 -fsanitize=thread -fno-omit-frame-pointer)
      target_link_options(${tgt} PUBLIC -fsanitize=thread)
    endif()
  endif()
endforeach()

# 3. Host simulation, parity, state, M2.5, M2.6, and M2.7 GUI & Concurrency tests
if(MORSE_BUILD_TESTS)
  set(MORSE_HOST_TEST_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/HostSimulation.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginParity.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginStateTests.cpp"
  )
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginM25CorrectnessTests.cpp")
    list(APPEND MORSE_HOST_TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginM25CorrectnessTests.cpp")
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginM26StabilizationTests.cpp")
    list(APPEND MORSE_HOST_TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginM26StabilizationTests.cpp")
  endif()
  add_executable(morse_plugin_host_tests ${MORSE_HOST_TEST_SOURCES})
  target_link_libraries(morse_plugin_host_tests PRIVATE morse_plugin_core)
  if(NOT MSVC)
    target_compile_options(morse_plugin_host_tests PRIVATE -fno-fast-math -Wall -Wextra -Wno-unused-parameter)
    if(UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
      target_link_options(morse_plugin_host_tests PRIVATE
        -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
      )
    else()
      target_compile_definitions(morse_plugin_host_tests PRIVATE MORSE_ALLOC_NO_WRAP=1)
    endif()
    target_link_libraries(morse_plugin_host_tests PRIVATE pthread)
  else()
    target_compile_definitions(morse_plugin_host_tests PRIVATE MORSE_ALLOC_NO_WRAP=1)
    target_compile_options(morse_plugin_host_tests PRIVATE /fp:precise /W3)
  endif()

  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginCommonSanitizerTest.cpp")
    add_executable(morse_plugin_common_sanitizer_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginCommonSanitizerTest.cpp"
    )
    target_include_directories(morse_plugin_common_sanitizer_test PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
    )
    if(NOT MSVC)
      target_compile_options(morse_plugin_common_sanitizer_test PRIVATE -fno-fast-math -Wall -Wextra -Wno-unused-parameter)
      if(MORSE_ENABLE_SANITIZERS)
        target_compile_options(morse_plugin_common_sanitizer_test PRIVATE -O1 -g1 -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(morse_plugin_common_sanitizer_test PRIVATE -fsanitize=address,undefined)
      elseif(MORSE_ENABLE_TSAN)
        target_compile_options(morse_plugin_common_sanitizer_test PRIVATE -O1 -g1 -fsanitize=thread -fno-omit-frame-pointer)
        target_link_options(morse_plugin_common_sanitizer_test PRIVATE -fsanitize=thread)
      endif()
      target_link_libraries(morse_plugin_common_sanitizer_test PRIVATE pthread)
    endif()
  endif()

  # M2.7 GeaStack DSP + UI Multi-Thread Concurrency, Binding (G01-G25), and Benchmark Suite
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M27GuiAndConcurrencyTests.cpp" AND
     EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
    add_executable(morse_m27_gui_concurrency_tests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M27GuiAndConcurrencyTests.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_rasterizer.cpp"
    )
    target_include_directories(morse_m27_gui_concurrency_tests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(morse_m27_gui_concurrency_tests PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m27_gui_concurrency_tests PRIVATE
        -fno-fast-math -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare
      )
      if(UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
        target_compile_definitions(morse_m27_gui_concurrency_tests PRIVATE MORSE_M27_WRAP_MALLOC=1)
        target_link_options(morse_m27_gui_concurrency_tests PRIVATE
          -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
        )
      endif()
      target_link_libraries(morse_m27_gui_concurrency_tests PRIVATE pthread)
    else()
      target_compile_options(morse_m27_gui_concurrency_tests PRIVATE /fp:precise /W3)
    endif()
  endif()

  # M2.7.1 Native C++20 Articulation Suite (M01-M25)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271ArticulationTests.cpp" AND
     EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
    add_executable(morse_m271_articulation_tests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271ArticulationTests.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
    )
    target_include_directories(morse_m271_articulation_tests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(morse_m271_articulation_tests PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m271_articulation_tests PRIVATE -fno-fast-math -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare)
      target_link_libraries(morse_m271_articulation_tests PRIVATE pthread)
    else()
      target_compile_options(morse_m271_articulation_tests PRIVATE /fp:precise /W3)
    endif()
  endif()

  # M2.7.1 Native C++20 End-to-End GUI-to-Audio Suite (E01-E15)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271EndToEndAudioTests.cpp" AND
     EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
    add_executable(morse_m271_e2e_audio_tests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271EndToEndAudioTests.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
    )
    target_include_directories(morse_m271_e2e_audio_tests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(morse_m271_e2e_audio_tests PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m271_e2e_audio_tests PRIVATE -fno-fast-math -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare)
      target_link_libraries(morse_m271_e2e_audio_tests PRIVATE pthread)
    else()
      target_compile_options(morse_m271_e2e_audio_tests PRIVATE /fp:precise /W3)
    endif()
  endif()

  # M3.2 Native C++20 MIDI, Performance Lock, User Presets & v2 State Suite (MIDI01-MIDI30, P01-P15)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M32MidiAndPerformanceTests.cpp")
    add_executable(morse_m32_tests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M32MidiAndPerformanceTests.cpp"
    )
    target_link_libraries(morse_m32_tests PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m32_tests PRIVATE -fno-fast-math -Wall -Wextra -Wno-unused-parameter)
      if(UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
        target_compile_definitions(morse_m32_tests PRIVATE MORSE_WRAP_ALLOC=1)
        target_link_options(morse_m32_tests PRIVATE
          -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
        )
      endif()
      target_link_libraries(morse_m32_tests PRIVATE pthread)
    else()
      target_compile_options(morse_m32_tests PRIVATE /fp:precise /W3)
    endif()
  endif()

  # M3.2.1 Stabilization Suite (Groups A-G: Contract, Compiled UI, DSP MIDI, Learn, Disk User Presets, State, RT Alloc)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M321StabilizationTests.cpp" AND
     EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
    add_executable(morse_m321_tests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M321StabilizationTests.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
    )
    target_include_directories(morse_m321_tests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(morse_m321_tests PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m321_tests PRIVATE
        -fno-fast-math -Wall -Wextra -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare
      )
      if(UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
        target_compile_definitions(morse_m321_tests PRIVATE MORSE_WRAP_ALLOC=1)
        target_link_options(morse_m321_tests PRIVATE
          -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc
        )
      endif()
      target_link_libraries(morse_m321_tests PRIVATE pthread)
    else()
      target_compile_options(morse_m321_tests PRIVATE /fp:precise /W3)
    endif()
  endif()
endif()

# 4. Benchmarks
if(MORSE_BUILD_BENCHMARKS)
  add_executable(morse_plugin_benchmarks "${CMAKE_CURRENT_SOURCE_DIR}/tests/PluginBenchmarks.cpp")
  target_link_libraries(morse_plugin_benchmarks PRIVATE morse_plugin_core)
  if(NOT MSVC)
    target_compile_options(morse_plugin_benchmarks PRIVATE -O3 -fno-fast-math)
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/AutomationQueueBenchmark.cpp")
    add_executable(morse_automation_queue_benchmark "${CMAKE_CURRENT_SOURCE_DIR}/tests/AutomationQueueBenchmark.cpp")
    target_include_directories(morse_automation_queue_benchmark PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/common")
    if(NOT MSVC)
      target_compile_options(morse_automation_queue_benchmark PRIVATE -O3 -fno-fast-math)
    endif()
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271PerformanceBenchmarks.cpp" AND
     EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
    add_executable(morse_m271_benchmarks
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M271PerformanceBenchmarks.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
    )
    target_include_directories(morse_m271_benchmarks PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(morse_m271_benchmarks PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m271_benchmarks PRIVATE -O3 -fno-fast-math -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare)
      if(UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN)
        target_compile_definitions(morse_m271_benchmarks PRIVATE MORSE_M27_WRAP_MALLOC=1)
        target_link_options(morse_m271_benchmarks PRIVATE
          -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
        )
      endif()
      target_link_libraries(morse_m271_benchmarks PRIVATE pthread)
    else()
      target_compile_options(morse_m271_benchmarks PRIVATE /O2 /fp:precise /W3)
    endif()
  endif()
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/M32Benchmarks.cpp")
    add_executable(morse_m32_benchmarks
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/M32Benchmarks.cpp"
    )
    target_link_libraries(morse_m32_benchmarks PRIVATE morse_plugin_core)
    if(NOT MSVC)
      target_compile_options(morse_m32_benchmarks PRIVATE -O3 -fno-fast-math -Wno-unused-parameter)
      target_link_libraries(morse_m32_benchmarks PRIVATE pthread)
    else()
      target_compile_options(morse_m32_benchmarks PRIVATE /O2 /fp:precise /W3)
    endif()
  endif()
endif()

# 5. Steinberg VST3 Plugin Bundle (MORSE.vst3)
if(MORSE_BUILD_VST3)
  if(MORSE_GUI_BACKEND_UPPER STREQUAL "VSTGUI")
    set(SMTG_ENABLE_VSTGUI_SUPPORT ON CACHE BOOL "" FORCE)
  else()
    set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
    set(SMTG_ENABLE_WAYLAND_SUPPORT OFF CACHE BOOL "" FORCE)
  endif()
  set(VSTGUI_STANDALONE OFF CACHE BOOL "" FORCE)
  set(VSTGUI_STANDALONE_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(VSTGUI_TOOLS OFF CACHE BOOL "" FORCE)
  set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
  set(SMTG_RUN_VST_VALIDATOR ${MORSE_RUN_VST_VALIDATOR} CACHE BOOL "" FORCE)

  if(MORSE_VST3_SDK_DIR AND EXISTS "${MORSE_VST3_SDK_DIR}/CMakeLists.txt")
    set(SMTG_VST3_SDK_ROOT "${MORSE_VST3_SDK_DIR}")
  else()
    include(FetchContent)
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
    add_subdirectory("${SMTG_VST3_SDK_ROOT}" "${CMAKE_BINARY_DIR}/vst3sdk" EXCLUDE_FROM_ALL)
  endif()

  set(public_sdk_SOURCE_DIR "${SMTG_VST3_SDK_ROOT}/public.sdk")

  set(MORSE_VST3_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseProcessor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseController.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseFactory.cpp"
  )

  if(MORSE_GUI_BACKEND_UPPER STREQUAL "VSTGUI")
    if(NOT EXISTS "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp" OR
       NOT EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
      message(FATAL_ERROR "MORSE_GUI_BACKEND=VSTGUI requires GeaStack UI C++. Run `npm run ui:generate` first.")
    endif()
    list(APPEND MORSE_VST3_SOURCES
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vstgui/MorseVstguiRenderer.cpp"
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vstgui/MorseVstguiView.cpp"
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vstgui/MorseVstguiEditor.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
    )
  elseif(MORSE_GUI_BACKEND_UPPER STREQUAL "OFFSCREEN")
    if(NOT EXISTS "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp" OR
       NOT EXISTS "${MORSE_EXP_GUI_ROOT}/native/generated/morse_ui_entry.cpp")
      message(FATAL_ERROR "MORSE_GUI_BACKEND=OFFSCREEN requires GeaStack UI C++. Run `npm run ui:generate` first.")
    endif()
    list(APPEND MORSE_VST3_SOURCES
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vst3/MorseExperimentalPlugView.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_rasterizer.cpp"
    )
  endif()

  smtg_add_vst3plugin(MORSE ${MORSE_VST3_SOURCES})
  if(WIN32 AND NOT CMAKE_CONFIGURATION_TYPES)
    # SDK 3.8.1 iterates configuration types in the caller's directory.
    # Single-config Ninja has none here, even if the SDK subdirectory sets them.
    get_target_property(package MORSE SMTG_PLUGIN_PACKAGE_PATH)
    get_target_property(arch MORSE SMTG_WIN_ARCHITECTURE_NAME)
    if(NOT arch STREQUAL "x86_64-win")
      message(FATAL_ERROR "Unexpected VST3 architecture: ${arch}")
    endif()
    set_target_properties(MORSE PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${package}/Contents/${arch}")
  endif()
  target_compile_definitions(MORSE PRIVATE MORSE_HAS_VST3_SDK=1)
  if(MORSE_GUI_BACKEND_UPPER STREQUAL "VSTGUI")
    target_compile_definitions(MORSE PRIVATE
      MORSE_GUI_BACKEND_VSTGUI=1
      MORSE_ENABLE_EXPERIMENTAL_GUI=1
    )
    target_include_directories(MORSE PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vstgui"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
    target_link_libraries(MORSE PRIVATE vstgui_support)
  elseif(MORSE_GUI_BACKEND_UPPER STREQUAL "OFFSCREEN")
    target_compile_definitions(MORSE PRIVATE
      MORSE_GUI_BACKEND_OFFSCREEN=1
      MORSE_ENABLE_EXPERIMENTAL_GUI=1
    )
    target_include_directories(MORSE PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
  endif()

  if(MORSE_RUNTIME_COMPACT)
    target_compile_definitions(MORSE PRIVATE GEA_RUNTIME_COMPACT_ALLOCATION=1)
  endif()
  if(MSVC)
    target_compile_options(MORSE PRIVATE /fp:precise /W3 /wd4100 /wd4189 /wd4244 /wd4267 /wd4996)
  else()
    target_compile_options(MORSE PRIVATE -fno-fast-math -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare)
    if(UNIX AND NOT APPLE)
      target_link_options(MORSE PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/vst3/morse_vst3_linux.map")
    endif()
  endif()

  target_link_libraries(MORSE PRIVATE sdk morse_plugin_core)
  smtg_target_configure_version_file(MORSE)
  if(COMMAND smtg_target_setup_universal_binary)
    smtg_target_setup_universal_binary(MORSE)
  endif()

  # Layer E real VST3 bundle host-harness test
  if(MORSE_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/Vst3BundleTest.cpp")
    add_executable(morse_vst3_layer_e_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/Vst3BundleTest.cpp")
    target_compile_definitions(morse_vst3_layer_e_test PRIVATE MORSE_HAS_VST3_SDK=1)
    target_include_directories(morse_vst3_layer_e_test PRIVATE
      "${SMTG_VST3_SDK_ROOT}"
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
    )
    target_link_libraries(morse_vst3_layer_e_test PRIVATE sdk morse_plugin_core)
    if(UNIX AND NOT APPLE)
      target_link_libraries(morse_vst3_layer_e_test PRIVATE dl pthread)
    endif()
  endif()

  if(MORSE_BUILD_TESTS AND WIN32 AND MORSE_GUI_BACKEND_UPPER STREQUAL "VSTGUI")
    add_executable(morse_vstgui_host_window_test tests/VstguiHostWindowTest.cpp)
    target_include_directories(morse_vstgui_host_window_test PRIVATE "${SMTG_VST3_SDK_ROOT}" common vst3)
    target_link_libraries(morse_vstgui_host_window_test PRIVATE sdk_hosting sdk user32 ole32)
  endif()

  # Real Linux X11/Xvfb VSTGUI host window embedding & XGetImage capture test
  if(MORSE_BUILD_TESTS AND UNIX AND NOT APPLE AND MORSE_GUI_BACKEND_UPPER STREQUAL "VSTGUI" AND
     EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/VstguiHostWindowTest.cpp")
    find_package(X11 REQUIRED)
    add_executable(morse_vstgui_host_window_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/VstguiHostWindowTest.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_rasterizer.cpp"
    )
    target_compile_definitions(morse_vstgui_host_window_test PRIVATE
      MORSE_HAS_VST3_SDK=1
      MORSE_GUI_BACKEND_VSTGUI=1
    )
    target_include_directories(morse_vstgui_host_window_test PRIVATE
      "${SMTG_VST3_SDK_ROOT}"
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      ${X11_INCLUDE_DIR}
    )
    target_link_libraries(morse_vstgui_host_window_test PRIVATE sdk_hosting sdk morse_plugin_core ${X11_LIBRARIES} dl pthread)
  endif()
endif()

if(MORSE_BUILD_TESTS)
  add_executable(morse_native_parity EXCLUDE_FROM_ALL ../native/runner/morse_native_parity.cpp)
  target_link_libraries(morse_native_parity PRIVATE morse_c_api)
  if(WIN32 AND MORSE_BUILD_VST3)
    foreach(t IN ITEMS MORSE validator morse_vstgui_host_window_test morse_native_parity morse_plugin_host_tests
        morse_vst3_layer_e_test morse_m271_articulation_tests morse_m271_e2e_audio_tests
        morse_m27_gui_concurrency_tests morse_m271_benchmarks morse_m32_tests morse_m321_tests morse_m32_benchmarks)
      if(TARGET ${t})
        file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/paths/$<CONFIG>/${t}.txt" CONTENT "$<TARGET_FILE:${t}>")
      endif()
    endforeach()
  endif()
endif()
