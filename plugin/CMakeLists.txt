cmake_minimum_required(VERSION 3.20)
project(morse_plugin VERSION 0.2.6 LANGUAGES CXX)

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
option(MORSE_ENABLE_EXPERIMENTAL_GUI "Enable isolated M2.6 experimental GeaStack native GUI IPlugView (OFF by default)" OFF)

set(MORSE_VST3_SDK_DIR "" CACHE PATH "Path to pre-downloaded Steinberg VST3 SDK v3.7.12_build_20")
set(MORSE_VST3_SDK_TAG "v3.7.12_build_20" CACHE STRING "Pinned Steinberg VST3 SDK Git tag")

# Compiler guard for Windows: GeaStack's generated gea_runtime.h uses Clang/GCC
# intrinsics (__builtin_add_overflow, __attribute__((always_inline)), vector_size)
# which are supported by clang-cl (LLVM/MSVC ABI) on Windows, but NOT by raw cl.exe.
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

# Guard single-TU GeaStack layouts: when morse_native_entry.hpp does NOT exist,
# morse_generated_binding.hpp includes morse_native_entry.cpp directly into
# morse_c_api.cpp, so we must NOT compile MORSE_GEN_SOURCES a second time.
if(EXISTS "${MORSE_GEN_DIR}/morse_native_entry.hpp")
  set(MORSE_SINGLE_TU OFF)
else()
  set(MORSE_SINGLE_TU ON)
endif()

# 1. GeaStack-generated C++20 DSP + MORSE C ABI v2 static libraries
if(MORSE_SINGLE_TU)
  add_library(morse_c_api STATIC "${MORSE_ADAPTER_DIR}/morse_c_api.cpp")
  target_include_directories(morse_c_api PUBLIC "${MORSE_ADAPTER_DIR}" PRIVATE "${MORSE_GEN_DIR}")
  set(MORSE_DSP_TARGETS morse_c_api)
else()
  add_library(morse_geastack STATIC ${MORSE_GEN_SOURCES})
  target_include_directories(morse_geastack PUBLIC "${MORSE_GEN_DIR}")
  target_precompile_headers(morse_geastack PRIVATE "${MORSE_GEN_DIR}/morse_native_entry.hpp")

  add_library(morse_c_api STATIC "${MORSE_ADAPTER_DIR}/morse_c_api.cpp")
  target_include_directories(morse_c_api PUBLIC "${MORSE_ADAPTER_DIR}" PRIVATE "${MORSE_GEN_DIR}")
  target_link_libraries(morse_c_api PUBLIC morse_geastack)
  target_precompile_headers(morse_c_api REUSE_FROM morse_geastack)
  set(MORSE_DSP_TARGETS morse_geastack morse_c_api)
endif()

# 2. Host-agnostic plugin engine core
add_library(morse_plugin_core STATIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common/MorsePluginEngine.cpp"
)
target_include_directories(morse_plugin_core PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/common"
  "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
  "${MORSE_ADAPTER_DIR}"
)
target_link_libraries(morse_plugin_core PUBLIC morse_c_api)

set(MORSE_COMMON_TARGETS ${MORSE_DSP_TARGETS} morse_plugin_core)
foreach(tgt ${MORSE_COMMON_TARGETS})
  if(MORSE_RUNTIME_COMPACT)
    target_compile_definitions(${tgt} PUBLIC GEA_RUNTIME_COMPACT_ALLOCATION=1)
  endif()
  if(MSVC)
    # clang-cl with MSVC ABI on Windows
    target_compile_options(${tgt} PRIVATE
      /fp:precise
      /W3
      -Wno-unused-parameter
      -Wno-unused-variable
      -Wno-sign-compare
      -Wno-missing-field-initializers
      -Wno-deprecated-declarations
    )
  else()
    target_compile_options(${tgt} PRIVATE
      -fno-fast-math
      -Wall
      -Wextra
      -Wno-unused-parameter
      -Wno-unused-variable
      -Wno-unused-but-set-variable
      -Wno-sign-compare
      -Wno-missing-field-initializers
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

# 3. Plugin host simulation, parity (Layer C/D), state, V01-V25, M2.5 S/P/H/A, and M2.6 B01-B12 regression suite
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
  elseif(MSVC)
    target_compile_definitions(morse_plugin_host_tests PRIVATE MORSE_ALLOC_NO_WRAP=1)
  endif()
endif()

if(MORSE_BUILD_BENCHMARKS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/AutomationQueueBenchmark.cpp")
  add_executable(morse_automation_benchmark
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/AutomationQueueBenchmark.cpp"
  )
  target_include_directories(morse_automation_benchmark PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/common"
  )
  if(UNIX AND NOT APPLE)
    target_compile_options(morse_automation_benchmark PRIVATE -fno-fast-math)
    target_link_options(morse_automation_benchmark PRIVATE
      -Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free
    )
    target_link_libraries(morse_automation_benchmark PRIVATE pthread m)
  elseif(MSVC)
    target_compile_definitions(morse_automation_benchmark PRIVATE MORSE_ALLOC_NO_WRAP=1)
  endif()
endif()

# 4. Steinberg VST3 plugin target (pinned SDK v3.7.12_build_20, verified CMake options)
if(MORSE_BUILD_VST3)
  # Verified Steinberg VST3 SDK v3.7.12_build_20 options:
  # - SMTG_ENABLE_VSTGUI_SUPPORT OFF (NOT SMTG_ADD_VSTGUI!) disables VSTGUI/GTK/X11 dependencies
  # - SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF skips example plugins
  # - SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF skips audiohost/editorhost (validator still builds!)
  # - SMTG_CREATE_PLUGIN_LINK OFF avoids writing symlinks to system/user VST3 folders
  set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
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

  # Ensure Steinberg's smtg_target_add_library_main() sees public_sdk_SOURCE_DIR in
  # parent CMake scope so linuxmain.cpp / dllmain.cpp / macmain.cpp are linked and
  # ModuleEntry / InitDll / bundleEntry symbols are exported properly!
  set(public_sdk_SOURCE_DIR "${SMTG_VST3_SDK_ROOT}/public.sdk")

  set(MORSE_VST3_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseProcessor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseController.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vst3/MorseFactory.cpp"
  )

  if(MORSE_ENABLE_EXPERIMENTAL_GUI)
    set(MORSE_EXP_GUI_ROOT "${MORSE_ROOT}/experiments/geastack-ui")
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gui/vst3/MorseExperimentalPlugView.cpp" OR
       NOT EXISTS "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp")
      message(FATAL_ERROR
        "MORSE_ENABLE_EXPERIMENTAL_GUI=ON requires experiments/geastack-ui generated C++ and "
        "plugin/gui/vst3/MorseExperimentalPlugView.cpp."
      )
    endif()
    list(APPEND MORSE_VST3_SOURCES
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vst3/MorseExperimentalPlugView.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_ui_bridge.cpp"
      "${MORSE_EXP_GUI_ROOT}/native/morse_rasterizer.cpp"
    )
  endif()

  smtg_add_vst3plugin(MORSE ${MORSE_VST3_SOURCES})
  target_compile_definitions(MORSE PRIVATE MORSE_HAS_VST3_SDK=1)
  if(MORSE_ENABLE_EXPERIMENTAL_GUI)
    target_compile_definitions(MORSE PRIVATE MORSE_ENABLE_EXPERIMENTAL_GUI=1)
    target_include_directories(MORSE PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/gui/vst3"
      "${MORSE_EXP_GUI_ROOT}/native"
      "${MORSE_EXP_GUI_ROOT}/native/generated"
    )
  endif()
  target_link_libraries(MORSE PRIVATE sdk morse_plugin_core)
  if(UNIX AND NOT APPLE)
    target_link_libraries(MORSE PRIVATE pthread m)
  endif()
  smtg_target_setup_universal_binary(MORSE)

  # Layer E test: dynamically loads the compiled MORSE.vst3 binary and verifies
  # factory metadata, FUIDs, IUnitInfo, IProcessContextRequirements, BIT_EXACT audio,
  # partial-chunk IBStream, P0-1 automation state persistence, and 16-preset consistency.
  if(MORSE_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/Vst3BundleTest.cpp")
    add_executable(morse_vst3_layer_e_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/Vst3BundleTest.cpp"
    )
    target_compile_definitions(morse_vst3_layer_e_test PRIVATE MORSE_HAS_VST3_SDK=1)
    target_include_directories(morse_vst3_layer_e_test PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_ADAPTER_DIR}"
      "${SMTG_VST3_SDK_ROOT}"
    )
    target_link_libraries(morse_vst3_layer_e_test PRIVATE sdk_hosting sdk_common morse_plugin_core)
    if(UNIX AND NOT APPLE)
      target_link_libraries(morse_vst3_layer_e_test PRIVATE dl pthread m)
    endif()
    add_dependencies(morse_vst3_layer_e_test MORSE)
  endif()

  if(MORSE_BUILD_TESTS AND MORSE_ENABLE_EXPERIMENTAL_GUI AND
     EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/ExperimentalGuiViewTest.cpp")
    add_executable(morse_experimental_gui_view_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/ExperimentalGuiViewTest.cpp"
    )
    target_compile_definitions(morse_experimental_gui_view_test PRIVATE
      MORSE_HAS_VST3_SDK=1
      MORSE_ENABLE_EXPERIMENTAL_GUI=1
    )
    target_include_directories(morse_experimental_gui_view_test PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/common"
      "${CMAKE_CURRENT_SOURCE_DIR}/vst3"
      "${MORSE_ADAPTER_DIR}"
      "${SMTG_VST3_SDK_ROOT}"
    )
    target_link_libraries(morse_experimental_gui_view_test PRIVATE sdk_hosting sdk_common morse_plugin_core)
    if(UNIX AND NOT APPLE)
      target_link_libraries(morse_experimental_gui_view_test PRIVATE dl pthread m)
    endif()
    add_dependencies(morse_experimental_gui_view_test MORSE)
  endif()
endif()
