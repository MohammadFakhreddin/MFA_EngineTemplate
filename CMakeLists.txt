cmake_minimum_required(VERSION 3.21)
project(MFA_Engine VERSION 3.0.0 LANGUAGES C CXX)

# The MFA engine. A project uses it as a git submodule:
#
#   set(MFA_ENGINE_WITH_WEBVIEW ON)          # optional modules are off unless the project asks for them
#   add_subdirectory(engine)
#   target_link_libraries(MyGame PRIVATE mfa::render mfa::shared)
#
# Built on its own, every module, the examples and the tests are on. See docs/STRUCTURE.md.

set(MFA_IS_TOP_LEVEL ${PROJECT_IS_TOP_LEVEL})
set(MFA_ENGINE_DIR "${CMAKE_CURRENT_SOURCE_DIR}" CACHE INTERNAL "Root folder of the MFA engine")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

if(MFA_IS_TOP_LEVEL)
    set_property(GLOBAL PROPERTY USE_FOLDERS ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # compile_commands.json for clangd
    if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
    endif()
endif()

# C++23. The standard travels to every target that links an engine module. GCC 13 is the oldest compiler with
# std::format (MinGW-w64 GCC 13 builds on Windows); the logger uses std::print where the library has it (GCC 14+).
if(NOT DEFINED CMAKE_CXX_STANDARD OR CMAKE_CXX_STANDARD LESS 23)
    set(CMAKE_CXX_STANDARD 23)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 13)
    message(FATAL_ERROR "The MFA engine needs GCC 13 or newer for C++23 <format> (found ${CMAKE_CXX_COMPILER_VERSION}). "
        "On Ubuntu 22.04 / Mint 21: sudo add-apt-repository ppa:ubuntu-toolchain-r/test && sudo apt install g++-14, "
        "then configure with -DCMAKE_C_COMPILER=gcc-14 -DCMAKE_CXX_COMPILER=g++-14.")
endif()

#################################################################################
# Options
#################################################################################

option(MFA_ENGINE_WITH_RENDER "Vulkan + SDL2 rendering: mfa::time, entity, assets, importer, render" ON)
option(MFA_ENGINE_WITH_SHARED "mfa::shared: scene render pass, grid and Blinn-Phong pipelines" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_WITH_WEBVIEW "mfa::webview: HTML/CSS user interface on litehtml" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_WITH_GIZMOS "mfa::gizmos: debug lines and points" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_WITH_PHYSICS2D "mfa::physics2d: 2D bodies and AABB colliders (turns on gizmos)" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_WITH_SOUND "mfa::sound: sound effects and music with SDL2_mixer" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_BUILD_EXAMPLES "Build the examples in executables/" ${MFA_IS_TOP_LEVEL})
option(MFA_ENGINE_BUILD_TESTS "Build the unit tests in tests/" ${MFA_IS_TOP_LEVEL})
option(MFA_UPDATE_SUBMODULES "Run git submodule update --init for the needed submodules when one is missing" ON)

# The project's own assets (Path::Get). Engine assets are separate (Path::GetEngine).
set(MFA_ASSET_DIR "${CMAKE_SOURCE_DIR}/assets" CACHE PATH "Asset folder of the project, used by mfa::Path::Get")
set(MFA_ENGINE_ASSET_OUTPUT_DIR "${PROJECT_BINARY_DIR}/assets" CACHE PATH
    "Folder the engine's compiled shaders are written to, used by mfa::Path::GetEngine")

if(MFA_ENGINE_WITH_PHYSICS2D)
    set(MFA_ENGINE_WITH_GIZMOS ON)
endif()
foreach(module SHARED WEBVIEW GIZMOS PHYSICS2D SOUND)
    if(MFA_ENGINE_WITH_${module} AND NOT MFA_ENGINE_WITH_RENDER)
        message(FATAL_ERROR "MFA_ENGINE_WITH_${module} needs MFA_ENGINE_WITH_RENDER")
    endif()
endforeach()
if(MFA_ENGINE_BUILD_EXAMPLES AND NOT (MFA_ENGINE_WITH_SHARED AND MFA_ENGINE_WITH_WEBVIEW))
    message(STATUS "MFA engine: examples skipped (they need MFA_ENGINE_WITH_SHARED and MFA_ENGINE_WITH_WEBVIEW)")
    set(MFA_ENGINE_BUILD_EXAMPLES OFF)
endif()

#################################################################################
# Submodules: fetch the ones the enabled modules need when they are missing
#################################################################################

set(MFA_SUBMODULES "")
set(MFA_SUBMODULE_MARKERS "")
if(MFA_ENGINE_WITH_RENDER)
    list(APPEND MFA_SUBMODULES submodules/SDL2 submodules/Vulkan-Headers submodules/Vulkan-Loader)
    list(APPEND MFA_SUBMODULE_MARKERS
        submodules/SDL2/CMakeLists.txt
        submodules/Vulkan-Headers/CMakeLists.txt
        submodules/Vulkan-Loader/CMakeLists.txt)
endif()
if(MFA_ENGINE_WITH_SOUND)
    list(APPEND MFA_SUBMODULES submodules/SDL2_mixer)
    list(APPEND MFA_SUBMODULE_MARKERS submodules/SDL2_mixer/CMakeLists.txt)
endif()

function(mfa_missing_submodules out)
    set(missing "")
    foreach(marker IN LISTS MFA_SUBMODULE_MARKERS)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${marker}")
            list(APPEND missing "${marker}")
        endif()
    endforeach()
    set(${out} "${missing}" PARENT_SCOPE)
endfunction()

mfa_missing_submodules(missing_submodules)
if(missing_submodules AND MFA_UPDATE_SUBMODULES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    find_package(Git QUIET)
    if(GIT_FOUND)
        message(STATUS "MFA engine: fetching submodules (missing: ${missing_submodules})")
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" submodule update --init -- ${MFA_SUBMODULES}
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE submodule_result)
        if(NOT submodule_result EQUAL 0)
            message(WARNING "git submodule update failed with code ${submodule_result}")
        endif()
        mfa_missing_submodules(missing_submodules)
    endif()
endif()
if(missing_submodules)
    message(FATAL_ERROR "Missing submodules: ${missing_submodules}\n"
        "Run in ${CMAKE_CURRENT_SOURCE_DIR}: git submodule update --init -- ${MFA_SUBMODULES}")
endif()

#################################################################################
# Third-party libraries
#################################################################################

# glm (header-only). The engine's conventions travel with the target.
add_subdirectory(engine/libs/glm/glm EXCLUDE_FROM_ALL)
target_compile_definitions(glm INTERFACE
    GLM_FORCE_SILENT_WARNINGS GLM_FORCE_DEPTH_ZERO_TO_ONE GLM_FORCE_SWIZZLE GLM_FORCE_LEFT_HANDED)
target_include_directories(glm INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/engine/libs/glm/glm")

if(MFA_ENGINE_WITH_RENDER)
    if(MSVC)
        add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    endif()
    if(WIN32)
        # SDL pulls in <windows.h>; keep std::min/std::max usable.
        add_compile_definitions(NOMINMAX)
    endif()

    ### Vulkan
    add_subdirectory(submodules/Vulkan-Headers EXCLUDE_FROM_ALL)
    set(BUILD_TESTS OFF CACHE BOOL "Build Vulkan-Loader tests")
    set(ENABLE_WERROR OFF CACHE BOOL "Vulkan-Loader: warnings as errors (MinGW printf %zu warnings)")
    if(MINGW)
        # No MASM under MinGW: use the loader's C fallback for unknown-extension trampolines.
        set(USE_MASM OFF CACHE BOOL "Vulkan-Loader: use MASM")
        set(JWASM_FOUND OFF CACHE FILEPATH "Vulkan-Loader: hide Strawberry's jwasm so the C fallback is used" FORCE)
    endif()
    add_subdirectory(submodules/Vulkan-Loader EXCLUDE_FROM_ALL)

    ### SDL2
    set(SDL_SHARED OFF CACHE BOOL "Build SDL2 as a shared library")
    set(SDL_STATIC ON CACHE BOOL "Build SDL2 as a static library")
    set(SDL_TEST OFF CACHE BOOL "Build SDL2 tests")
    add_subdirectory(submodules/SDL2 EXCLUDE_FROM_ALL)

    ### SDL2_mixer (WAV, OGG and MP3; the other formats are off to keep the build small)
    if(MFA_ENGINE_WITH_SOUND)
        set(SDL2MIXER_INSTALL OFF CACHE BOOL "SDL2_mixer: install")
        set(SDL2MIXER_SAMPLES OFF CACHE BOOL "SDL2_mixer: samples")
        set(SDL2MIXER_WAVPACK OFF CACHE BOOL "SDL2_mixer: WavPack")
        set(SDL2MIXER_OPUS OFF CACHE BOOL "SDL2_mixer: Opus")
        set(SDL2MIXER_MOD OFF CACHE BOOL "SDL2_mixer: MOD")
        set(SDL2MIXER_MIDI OFF CACHE BOOL "SDL2_mixer: MIDI")
        set(SDL2MIXER_FLAC OFF CACHE BOOL "SDL2_mixer: FLAC")
        set(SDL2MIXER_BUILD_SHARED_LIBS OFF CACHE BOOL "SDL2_mixer: shared library")
        set(BUILD_SHARED_LIBS_SAVED_ ${BUILD_SHARED_LIBS})
        set(BUILD_SHARED_LIBS OFF)
        add_subdirectory(submodules/SDL2_mixer EXCLUDE_FROM_ALL)
        set(BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS_SAVED_})
    endif()

    ### stb, nlohmann json, tinygltf, tinyobj; ImGui; ImPlot
    add_subdirectory(engine/libs/libconfig EXCLUDE_FROM_ALL)
    add_subdirectory(engine/libs/imgui EXCLUDE_FROM_ALL)
    add_subdirectory(engine/libs/implot EXCLUDE_FROM_ALL)

    include(MfaShaders)
endif()

if(MFA_ENGINE_WITH_WEBVIEW)
    add_subdirectory(engine/webview/litehtml EXCLUDE_FROM_ALL)
endif()

#################################################################################
# Engine modules (each one is an mfa::<name> target)
#################################################################################

add_subdirectory(engine/bedrock)       # mfa::bedrock   (glm only)
add_subdirectory(engine/job_system)    # mfa::jobs

if(MFA_ENGINE_WITH_RENDER)
    add_subdirectory(engine/time_system)    # mfa::time
    add_subdirectory(engine/entity_system)  # mfa::entity
    add_subdirectory(engine/asset_system)   # mfa::assets
    add_subdirectory(engine/importer)       # mfa::importer
    add_subdirectory(engine/render_system)  # mfa::render
endif()
if(MFA_ENGINE_WITH_SHARED)
    add_subdirectory(engine/shared)         # mfa::shared
endif()
if(MFA_ENGINE_WITH_WEBVIEW)
    add_subdirectory(engine/webview)        # mfa::webview
endif()
if(MFA_ENGINE_WITH_GIZMOS)
    add_subdirectory(engine/gizmos)         # mfa::gizmos
endif()
if(MFA_ENGINE_WITH_PHYSICS2D)
    add_subdirectory(engine/physics_2d)     # mfa::physics2d
endif()
if(MFA_ENGINE_WITH_SOUND)
    add_subdirectory(engine/sound_system)   # mfa::sound
endif()

#################################################################################
# Examples and tests (only when the engine is built on its own, by default)
#################################################################################

if(MFA_ENGINE_BUILD_EXAMPLES)
    add_subdirectory(executables/empty_app)
endif()

if(MFA_ENGINE_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory(tests)
endif()
