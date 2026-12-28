# MFA Engine

A C++23 engine built on Vulkan and SDL2. My projects use it as a git submodule, so a fix made here reaches all of them.

It is split into modules. A project links only the ones it needs: a command-line tool can use `mfa::bedrock` alone, and a game can add rendering, 2D physics, debug gizmos, an HTML/CSS user interface and sound.

| Module | Target | What it gives you |
|---|---|---|
| `bedrock` | `mfa::bedrock` | Logging, asserts, math, paths, files, signals, memory blobs. Depends only on glm. |
| `job_system` | `mfa::jobs` | Thread pool and job system. |
| `time_system` | `mfa::time` | Frame timing. |
| `entity_system` | `mfa::entity` | `Transform` hierarchy. |
| `asset_system`, `importer` | `mfa::assets`, `mfa::importer` | glTF, OBJ, texture and shader assets, and their importers. |
| `render_system` | `mfa::render` | Vulkan device, render passes and resources, cameras, ImGui and ImPlot. |
| `shared` | `mfa::shared` | Scene render pass, grid and Blinn-Phong pipelines, shape generators. Optional. |
| `webview` | `mfa::webview` | HTML/CSS user interface rendered with litehtml. Optional. |
| `gizmos` | `mfa::gizmos` | Debug lines and points. Optional. |
| `physics_2d` | `mfa::physics2d` | 2D bodies and AABB colliders. Optional; turns on gizmos. |
| `sound_system` | `mfa::sound` | Sound effects and music with SDL2_mixer. Optional. |

[docs/STRUCTURE.md](docs/STRUCTURE.md) describes every module, its dependencies, the build options and how assets are found.

## Requirements

- CMake 3.21 or newer.
- A C++23 compiler with `std::format`: GCC 13 or newer (tested with GCC 14), or a recent MSVC or Clang.
- The Vulkan SDK, or at least `glslc` (on Ubuntu: `sudo apt install glslc`). Engine shaders are compiled at build time.
- Git. SDL2, Vulkan-Headers, Vulkan-Loader and SDL2_mixer are submodules, and CMake fetches the ones it needs.

On Ubuntu 22.04 or Linux Mint 21, GCC 14 comes from the toolchain PPA:

```bash
sudo add-apt-repository ppa:ubuntu-toolchain-r/test
sudo apt update && sudo apt install g++-14
```

## Use it in a project

Add the engine as a submodule at `engine/`:

```bash
git submodule add -b unified-engine https://github.com/MohammadFakhreddin/MFA_EngineTemplate.git engine
```

Then, in the project's `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.21)
project(MyGame C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional modules are off when the engine is a submodule: turn on the ones you use.
set(MFA_ENGINE_WITH_GIZMOS ON)
set(MFA_ENGINE_WITH_PHYSICS2D ON)
add_subdirectory(engine)

add_executable(MyGame main.cpp)
target_link_libraries(MyGame PRIVATE mfa::render mfa::gizmos mfa::physics2d)
```

The project's own assets go in its `assets/` folder and are loaded with `mfa::Path::Get("textures/player.png")`. The engine's shaders are compiled into the build folder and found with `mfa::Path::GetEngine(...)`, so a project doesn't copy them.

For a project that doesn't render, turn rendering off. SDL2 and Vulkan are then neither fetched nor built:

```cmake
set(MFA_ENGINE_WITH_RENDER OFF)
add_subdirectory(engine)
target_link_libraries(MyTool PRIVATE mfa::bedrock mfa::jobs)
```

## Build the engine on its own

Built on its own, every module, the `empty_app` example and the unit tests are on. The first configure fetches the submodules it needs.

```bash
git clone -b unified-engine https://github.com/MohammadFakhreddin/MFA_EngineTemplate.git
cd MFA_EngineTemplate
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++-14 -DCMAKE_C_COMPILER=gcc-14
cmake --build build
ctest --test-dir build --output-on-failure
./build/executables/empty_app/EmptyApp
```

## Logging

Logging uses `std::format` syntax, and format strings are checked at compile time:

```cpp
MFA_LOG_INFO("Loaded {} meshes in {:.2f} ms", meshCount, elapsedMs);
MFA_LOG_DEBUG("Removed in Release builds");
MFA_CRASH("Unknown shader stage {}", stage);  // logs, then throws std::runtime_error
```

To move a project from the older printf-style macros (`MFA_LOG_INFO("%d", x)`, `MFA_STRING`), run [tools/printf_to_format.py](tools/printf_to_format.py) over its sources.

## Repository layout

```
engine/        engine modules, one CMake target each, and vendored libraries (engine/libs)
assets/engine/ shaders owned by engine modules, compiled at build time
assets/fonts/  fonts used by the examples
cmake/         CMake helpers (mfa_add_shaders)
executables/   examples; empty_app is the template for new ones
tests/         unit tests, run with CTest
tools/         helper scripts
submodules/    SDL2, Vulkan-Headers, Vulkan-Loader, SDL2_mixer
docs/          STRUCTURE.md, ADDING_EXAMPLES_AND_TESTS.md, UNIFICATION_PLAN.md
```

[docs/UNIFICATION_PLAN.md](docs/UNIFICATION_PLAN.md) records how the separate engine copies in my projects were merged into this repository, and which projects use it.

## License

See [LICENSE](LICENSE).
