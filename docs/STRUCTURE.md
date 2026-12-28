# Engine structure

How the MFA engine is organized: its modules and their CMake targets, the build options, how assets are found, and the code conventions. For a quick start, see the [README](../README.md).

## Modules

Each folder under `engine/` is one static library. Its real name is `mfa_<name>` and projects link it through the alias `mfa::<name>`. Every target exports its own folder as a public include directory, so headers are included by file name: `#include "BedrockLog.hpp"`.

| Folder | Target | Built when | Links (public) |
|---|---|---|---|
| `bedrock/` | `mfa::bedrock` | always | glm |
| `job_system/` | `mfa::jobs` | always | bedrock, Threads |
| `time_system/` | `mfa::time` | `MFA_ENGINE_WITH_RENDER` | bedrock, jobs, SDL2 |
| `entity_system/` | `mfa::entity` | `MFA_ENGINE_WITH_RENDER` | bedrock, imgui |
| `asset_system/` | `mfa::assets` | `MFA_ENGINE_WITH_RENDER` | bedrock, entity, Vulkan headers |
| `importer/` | `mfa::importer` | `MFA_ENGINE_WITH_RENDER` | assets, libconfig, Vulkan |
| `render_system/` | `mfa::render` | `MFA_ENGINE_WITH_RENDER` | importer, assets, entity, time, jobs, imgui, implot, SDL2, Vulkan |
| `shared/` | `mfa::shared` | `MFA_ENGINE_WITH_SHARED` | render |
| `webview/` | `mfa::webview` | `MFA_ENGINE_WITH_WEBVIEW` | render, litehtml |
| `gizmos/` | `mfa::gizmos` | `MFA_ENGINE_WITH_GIZMOS` | render |
| `physics_2d/` | `mfa::physics2d` | `MFA_ENGINE_WITH_PHYSICS2D` | gizmos, entity |
| `sound_system/` | `mfa::sound` | `MFA_ENGINE_WITH_SOUND` | bedrock, SDL2_mixer, SDL2 |

Dependencies are public, so linking `mfa::render` also brings in everything below it.

### What each module contains

- **bedrock:**
  - `BedrockLog` and `BedrockAssert`: logging and assertion macros (see [Logging](#logging)).
  - `BedrockString`: `mfa::String::Format` and `Append`.
  - `BedrockMath` and `BedrockRotation`: math helpers, direction constants, `MoveTowards`.
  - `BedrockPath`: asset paths (see [Assets](#assets)).
  - `BedrockFile`, `BedrockMemory` (`Blob`), `BedrockSignal` (callbacks), `BedrockDeffer` (scope exit).
  - `BedrockCommon`: the `MFA_VARIABLE*` property macros.
  - It must stay free of Vulkan and SDL, so non-graphics tools can use it.
- **job_system:**
  - `ThreadPool`, `JobSystem`, `ThreadSafeQueue`.
  - `ScopeLock` (`MFA_SCOPE_LOCK`) and `ScopeProfiler`.
- **time_system:** `Time`, which handles frame timing and the frame-rate limit.
- **entity_system:** `Transform`, a parent/child hierarchy with cached global values and a `DirtyListener` signal.
- **asset_system:** in-memory glTF meshes and models, textures and shaders.
- **importer:** loaders for glTF, OBJ, textures and shaders, plus `JsonUtils` for reading JSON.
- **render_system:**
  - `LogicalDevice`: the Vulkan device, swap chain, frame loop, and deferred destruction of command buffers.
  - `RenderBackend`: thin Vulkan helpers. `RenderTypes`: shared GPU resource types.
  - `BufferTracker`, `DescriptorSetSchema`, `UI` (ImGui).
  - Cameras: arcball, observer, perspective.
  - Render passes and render resources: depth, MSAA, swap chain.
- **shared:**
  - `SceneRenderPass` and `SceneRenderResource`: an offscreen scene target.
  - `GridPipeline` and `GridRenderer`; `BlinnPhongPipeline`.
  - `ShapeGenerator`, `MeshUtils`, `Buffers`.
- **webview:**
  - `WebViewContainer` lays out HTML/CSS with litehtml.
  - Border, image, solid-fill and text pipelines in `renderer/` draw it.
- **gizmos:** immediate-mode debug drawing (`Gizmos::DrawLine`, `Gizmos::DrawPoint`) with its own line and point pipelines. Its own notes are in `gizmos/Gizmos.md`.
- **physics_2d:** `Physics2D`, `PhysicsBody`, `Collider2d`, `AABB_Collider` and `AABB2D`. Colliders can be drawn with gizmos. See `physics_2d/README.md`.
- **sound_system:** `SoundSystem`, which plays sound effects and music through SDL2_mixer.

### Vendored libraries (`engine/libs/`)

- `glm`, with the defines `GLM_FORCE_SWIZZLE`, `GLM_FORCE_DEPTH_ZERO_TO_ONE`, `GLM_FORCE_LEFT_HANDED` and `GLM_FORCE_SILENT_WARNINGS`. Every target that links glm gets them.
- `imgui`, `implot`.
- `libconfig`: nlohmann json, stb_image, tinygltf and tinyobjloader.

litehtml lives in `engine/webview/litehtml` and is built only for the webview module.

### Submodules (`submodules/`)

SDL2, Vulkan-Headers, Vulkan-Loader and SDL2_mixer. CMake fetches only the ones the enabled modules need (`git submodule update --init`, not recursive), and only when they are missing. SDL2_mixer is fetched only when `MFA_ENGINE_WITH_SOUND` is on, and it is built without FLAC, Opus, MOD, MIDI and WavPack.

## Build options

| Option | Default | Effect |
|---|---|---|
| `MFA_ENGINE_WITH_RENDER` | ON | Builds time, entity, assets, importer and render, and fetches SDL2 and Vulkan. Off leaves `mfa::bedrock` and `mfa::jobs`. |
| `MFA_ENGINE_WITH_SHARED` | top level only | `mfa::shared` |
| `MFA_ENGINE_WITH_WEBVIEW` | top level only | `mfa::webview` |
| `MFA_ENGINE_WITH_GIZMOS` | top level only | `mfa::gizmos` |
| `MFA_ENGINE_WITH_PHYSICS2D` | top level only | `mfa::physics2d`; turns gizmos on |
| `MFA_ENGINE_WITH_SOUND` | top level only | `mfa::sound` |
| `MFA_ENGINE_BUILD_EXAMPLES` | top level only | The examples in `executables/`. They need shared and webview. |
| `MFA_ENGINE_BUILD_TESTS` | top level only | The unit tests in `tests/`, registered with CTest. |
| `MFA_UPDATE_SUBMODULES` | ON | Fetch missing submodules during configure. |
| `MFA_ASSET_DIR` | `${CMAKE_SOURCE_DIR}/assets` | The project's asset folder, used by `Path::Get`. |
| `MFA_ENGINE_ASSET_OUTPUT_DIR` | `<engine build folder>/assets` | Where engine shaders are compiled to, used by `Path::GetEngine`. |

"Top level only" means the option is on when the engine is built on its own and off when it is a submodule. A project turns on a module by setting a normal variable before `add_subdirectory(engine)`, such as `set(MFA_ENGINE_WITH_WEBVIEW ON)`. Because of CMake policy CMP0077, that variable takes precedence over the option.

Every optional module needs `MFA_ENGINE_WITH_RENDER`; configuring one without it is an error. The engine requires C++23 and passes it to every target that links it. GCC older than 13 is rejected at configure time. In Debug builds, `_DEBUG` is defined, which turns on `MFA_DEBUG`.

## Assets

There are two asset roots.

| Root | Function | Where it points | Override |
|---|---|---|---|
| Project assets | `Path::Get("textures/a.png")` | `MFA_ASSET_DIR`, the project's `assets/` folder | an `asset_dir.txt` in the working directory |
| Engine assets | `Path::GetEngine("shaders/...")` | `MFA_ENGINE_ASSET_OUTPUT_DIR` in the build folder | an `engine_asset_dir.txt` in the working directory |

Engine shader sources are HLSL files under `assets/engine/shaders/<pipeline>/`. Each module compiles the shaders it uses with `glslc` at build time, through `mfa_add_shaders` from `cmake/MfaShaders.cmake`:

```cmake
mfa_add_shaders(mfa_gizmos
    SOURCE_DIR "${MFA_ENGINE_DIR}/assets/engine"
    OUTPUT_DIR "${MFA_ENGINE_ASSET_OUTPUT_DIR}"
    SHADERS
        shaders/line_pipeline/LinePipeline.vert.hlsl
        shaders/line_pipeline/LinePipeline.frag.hlsl)
```

`X.vert.hlsl` becomes `X.vert.spv`. Shaders are rebuilt when a source or an `#include`d file changes. Compiled `.spv` files are build output and are never committed. A project can compile its own shaders the same way after `include(engine/cmake/MfaShaders.cmake)`.

`UI` stores ImGui's settings at `Path::Get("imgui.ini")`, inside the project's asset folder. Projects should ignore that file in git.

## Logging

`BedrockLog.hpp` defines `MFA_LOG_DEBUG`, `MFA_LOG_INFO`, `MFA_LOG_WARN` and `MFA_LOG_ERROR`. They take a `std::format` string, which is checked at compile time, and they record the caller's file, line and function through `std::source_location`.

- `MFA_LOG_DEBUG` compiles to nothing in Release builds.
- In Debug builds, `MFA_LOG_ERROR` also asserts.
- `MFA_CRASH(fmt, ...)` logs an error and throws `std::runtime_error`.
- `mfa::String::Format(fmt, ...)` returns a `std::string`; `mfa::String::Append(text, fmt, ...)` appends to one.

Output goes through `std::print` when the standard library has it (GCC 14+), and through `fwrite` otherwise (GCC 13).

[tools/printf_to_format.py](../tools/printf_to_format.py) converts code written for the older printf-style macros.

## Conventions

- **Namespace:** everything is in `mfa`. Some modules use a nested namespace (`mfa::RenderBackend`, `mfa::RT` for render types, `mfa::JsonUtils`, alias `JU`).
- **Singletons:**
  - Engine-wide systems are created by a static function that returns a smart pointer, and the caller keeps it alive. Their static functions use that instance:

    ```cpp
    auto path = mfa::Path::Init();
    auto device = mfa::LogicalDevice::Init(params);
    // ... mfa::LogicalDevice::GetMaxFramePerFlight() ...
    ```
  - Newer code names that function `Init`. `Time::Instantiate` and `JobSystem::Instantiate` still use the older name.
  - Helpers behind a static API are named `Internal_...`.
- **Members:** private members usually start with an underscore (`_pendingCommandBuffers`). Some older code uses `mName`.
- **Properties:** `MFA_VARIABLE1` to `MFA_VARIABLE4` in `BedrockCommon.hpp` generate a member with a getter and a setter. `MFA_VARIABLE2` and `MFA_VARIABLE3` add an on-change callback; `MFA_VARIABLE4` has separate on-set and on-get callbacks.
- **glm swizzles:** use the function form, `v.xy()`. GCC builds without SIMD only support that form, and it also works where operator swizzles are enabled.
- **Formatting:** `.clang-format` at the repository root.

## Examples and tests

- Examples live in `executables/<snake_case>/`, with a `PascalCaseApp` target. Copy `executables/empty_app` to start a new one.
- Unit tests live in `tests/<component>/`, with a `<Component>Tests` target registered with CTest.

[ADDING_EXAMPLES_AND_TESTS.md](ADDING_EXAMPLES_AND_TESTS.md) has the step-by-step workflow.
