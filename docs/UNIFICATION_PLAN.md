# MFA engine unification plan

Goal: one shared MFA engine in this repository (`MFA_EngineTemplate`), used as a git submodule by every active project. Today, fixing a bug means repeating the fix in ~14 diverged copies.

This file is the single source of truth for the work. It is written so that you, or another session or agent, can pick it up cold.

## How to resume

1. Read **Decisions** and **Toolchain prerequisite** below.
2. In the **Work packages** table, pick the first package whose status is `todo` and whose dependencies are all `done`. Packages marked *parallel-safe* can run at the same time in separate sessions.
3. Work on the package's branch, inside a git worktree, so nobody's checkout or uncommitted work is touched (see **Rules**).
4. When it's finished, set its status to `done`, add a line to the **Log**, then commit and push this file together with the work.

## Rules for every work package

- **Never touch a user's working tree.** Do project changes in a worktree, for example `git -C <project> worktree add ../<project>-unified -b unified-engine <base>`. Treat existing uncommitted changes as the user's own work.
- **Work on `unified-engine` branches.** Use them in this repo and in each project. Merge to the default branch only in WP13, after every consumer builds.
- **Builds are part of "done".** A package is done only when its targets configure and build in Debug on Linux. The engine must also build in Release.
- **Keep commits focused:** one topic per commit, and each message names the source it came from (`Port physics_2d from Watermill@007f056`).
- **Don't commit generated output** (`*.spv`, `build*/`, `cmake-build-*/`, `imgui.ini`) unless it is already tracked on purpose.
- **Follow the engine conventions** from MFA_Engine_V.2.0.0's `AGENTS.md`, which is ported in WP2:
  - examples live in `executables/<snake_case>/`, with a `PascalCaseApp` target and their own README;
  - automated tests live in `tests/<component>/`, as `<Component>Tests`, registered with CTest.

## Decisions (made 2026-12-28)

| Topic | Decision |
|---|---|
| Engine repo | This repo, `MohammadFakhreddin/MFA_EngineTemplate` (public). |
| Base code | MFA-3D-Splitter's engine @ `4795d13`, the newest copy (Dec 2026). |
| Repo layout | One repo. Modules are separate CMake targets, and a project links only the ones it needs. |
| How projects consume it | A git submodule plus `add_subdirectory`. Examples and tests build only when the engine is the top-level project. |
| First consumers | MFA-3D-Splitter, VolumetricCloud, CrazyTankGame, Watermill. Watermill comes last, after its game is wrapped up. |
| Order | Unify the core first. Watermill's game wrap-up and tool harvesting come after it (WP9–WP11). |
| Permissions | Claude may build, commit and push on `unified-engine` branches. |
| Namespace | `mfa`, as in the base. Each project renames `MFA::` → `mfa::` when it's migrated. There is no `MFA` alias. |
| Language standard | **C++23.** Logging and string formatting move to `std::format` / `std::print` with `"{}"` syntax. The printf-style `MFA_LOG_*("%d")` macros and `MFA_STRING*` go away. |
| `shared/` | Becomes the `mfa::shared` engine module. |
| Submodule path in projects | `engine/`. |

## Toolchain prerequisite (needed before WP3) — met

C++23 `std::format` needs GCC 13+, and `std::print` needs GCC 14+ (or clang 18+ with libc++ 18, or MSVC 2022 17.7+). The Linux machine (Linux Mint 21.3, based on Ubuntu 22.04) shipped only g++ 11 and 12 and clang 14. **GCC 14.3 is now installed** at `/usr/bin/g++-14`; `std::format` and `std::print` were checked with it. For another machine, the install is:

```bash
sudo add-apt-repository ppa:ubuntu-toolchain-r/test
sudo apt update && sudo apt install g++-14
# then configure with:  -DCMAKE_CXX_COMPILER=g++-14 -DCMAKE_C_COMPILER=gcc-14
```

WP1 doesn't need it: CMake builds C++23 (`-std=c++2b`) with g++-12 as long as no code uses `<format>` or `<print>`. WP3 introduces those, so it needs g++-14.

A build directory that was configured with g++-12 keeps that compiler: configure it again with `cmake --fresh ... -DCMAKE_CXX_COMPILER=g++-14 -DCMAKE_C_COMPILER=gcc-14`.

Starting point for WP3's logging: CrazyTankGame's working tree (uncommitted, 2026-12-28) has a `std::format` logger in `engine/bedrock/BedrockLog.hpp` and `BedrockString.hpp`. It captures the caller with `std::source_location`, checks format strings at compile time, and removes `MFA_STRING_VA` and its 1024-byte buffer. It builds with g++-14 in Debug and passed a test under ASan and UBSan. `BedrockLog.cpp` still writes with `fwrite`; its TODO to switch to `std::print` can now be done.

## Inventory (surveyed 2026-12-28; don't redo it)

### Copies and how they relate

| Copy (local path under ~/Desktop/Projects) | Remote | Branch @ commit | Engine last changed | Notes |
|---|---|---|---|---|
| MFA-3D-Splitter | MFA-3D-Splitter (public) | main @ 4795d13 | 2026-12-10 | **Base.** `bedrock/` is at the top level; has `webview/` and `shared/`; namespace `mfa`. |
| *(GitHub only)* | MFA_Engine_V.2.0.0 (public) | main @ 06430b5 | 2026-10-24 | Splitter's parent: 18/20 bedrock files and 30/31 render files are identical. Has the boids, empty_app and shell_texturing samples, and the `AGENTS.md` rules. |
| MFA_Engine_V.2.0.0 *(folder name)* | **VolumetricCloud** (private) | main @ 5a9a672 | 2026-03-29 | Despite the folder name, this is VolumetricCloud. Namespace `MFA`. |
| Watermill | Watermill (public) | physics @ 007f056 | 2025-09-28 | The only modern `physics_2d` (10 files) and `gizmos`; also the TimeShift game. Docs live in `docs/`. |
| LettierVulkan | Watermill (public) | main @ 2025-06-18 | 2025-06-18 | An older clone of Watermill `main`, not a separate project. |
| CrazyTankGame | CrazyTankGame (public) | main @ dfde89a | 2024-09-11 | An old 4-file `physics_2d` (game-specific API), plus `sound_system` (SDL2_mixer). Its bugs are in `BUGS.md`. |
| WebView, SSRT_InvKinematics, Animation-Assignment5 | same names | — | 2024–2025 | Older copies with the same layout. Not being migrated. |
| MachineLearningCPP, shape_analysis_official_repo, MDX_PBD_Extension, MDX_COLLISION_EXTENSION, udp_template | same names | — | — | Use only `Bedrock` (+ JobSystem), in a different folder layout. Optional WP12. |
| *(GitHub only)* InverseKinematics, SurfaceDeformation, cinpact, vulkan-engine | public | — | 2023–2025 | Not cloned locally. SurfaceDeformation and cinpact have an `engine/physics/Collision` (3D) module; vulkan-engine is the 2023 engine with 3D colliders. |

Lineage: Template (2024) → WebView / CrazyTankGame → Watermill `main` → {Watermill `physics`, VolumetricCloud → MFA_Engine_V.2.0.0 → Splitter}.

### What only Watermill has (to port in WP4)

- `physics_2d/`: Physics2D, PhysicsBody, Collider2d, AABB_Collider, AABB2D.
- `gizmos/`: Gizmos, LinePipeline, LineRenderer, PointPipeline, PointRenderer, plus its own docs.
- `LogicalDevice::ScheduleForDestruction` and `CleanRenderTasks` (deferred GPU-resource destruction; this fixed the level-switch crashes in Aug 2025).
- `Transform::SetGlobalPosition`, and the `onGet`/`onSet` property callbacks in `BedrockCommon.hpp`.
- Game-level tools in `executables/time_shift/` that are worth turning into engine modules later (WP10): SpriteRenderer and SpritePipeline, the scene system (IScene, Menu/Game/Scoreboard scenes), ResourceManager, LevelParser (JSON levels), and dual keyboard/gamepad input. Watermill's `TODOS.md` and `docs/DEVELOPMENT_TODOS.md` list their known problems: no instanced sprite batching, no sprite depth order, and one view-projection buffer per webview pipeline.

Watermill uses `Instantiate` + `Private_…` where Splitter uses `Init` + `Internal_…`. The `UI` texture, window and focus functions exist in both; only the names of the internal helpers differ.

### What only the Splitter line has

- Compute-queue support in `LogicalDevice`, and the `Init`/`Internal_` restructure with an SDL event watcher.
- `RenderBackend::SetCullMode` and `SetFrontFace`.
- The fix for the `Blob` new[]/free mismatch.
- About 450 more lines of webview code.
- A submodule-friendly CMake: `MFA_IS_TOP_LEVEL`, and fetching only the submodules a configuration needs.

### Known bugs to fix once (WP3)

From the CrazyTankGame review (`CrazyTankGame/BUGS.md`), present in almost every copy. Re-verify each one against the unified code before fixing it.

- `MFA_STRING_VA` stack over-read for log messages over 1,023 characters, and `sprintf` overflow risk in `MFA_STRING`/`MFA_APPEND`. Present in every copy; confirmed with ASan.
- `ThreadPool`:
  - lost wake-ups (the worker waits using a mutex local to its own loop);
  - `AllThreadsAreIdle` reports idle before queued tasks have run;
  - `mIsAlive` isn't atomic.
  - A tested fix is in `BUGS.md` #23: a pending-task counter, plus a member mutex locked in `Notify()`.
- `Time::DeltaTimeMs()` always returns 0.
- `Transform::SetParent` doesn't invalidate cached global values.
- `HostVisibleBufferTracker`'s constructor never copies the initial data into `mData`.
- `LogicalDevice`:
  - the acquire result is ignored and the fence is reset before the acquire, so a resize can hang;
  - present waits on a semaphore that is signaled only when there is compute work;
  - the debug callback asserts on every message and returns `VK_TRUE`.
- The glTF importer ignores `byteStride`.
- Text rendering, if ConsolasFontRenderer is kept: `TRIANGLE_STRIP` joins neighbouring glyphs with stray triangles, and out-of-range characters read outside the glyph table.

## Target structure

```
MFA_EngineTemplate/
  CMakeLists.txt         # top level: engine targets; examples and tests only when MFA_IS_TOP_LEVEL
  cmake/                 # helpers: mfa_add_shaders(), asset copying, submodule fetch
  engine/
    bedrock/             -> mfa::bedrock      (glm only; no Vulkan/SDL, so the ML/MDX projects can use it)
    job_system/          -> mfa::jobs
    time_system/         -> mfa::time
    entity_system/       -> mfa::entity
    asset_system/ importer/ render_system/ -> mfa::render  (Vulkan, SDL2, ImGui)
    shared/              -> mfa::shared
    gizmos/              -> mfa::gizmos      (WP4)
    physics_2d/          -> mfa::physics2d   (WP4)
    webview/             -> mfa::webview     (litehtml)
    sound_system/        -> mfa::sound       (WP5; SDL2_mixer, off by default)
    libs/                # vendored header libs: glm, imgui, implot, stb, json, tinygltf …
  assets/engine/         # shaders and fonts owned by engine modules, compiled or copied at build time
  submodules/            # SDL2, Vulkan-Headers, Vulkan-Loader (+ SDL2_mixer), fetched on demand
  executables/           # examples: empty_app, mesh_viewer, …
  tests/                 # CTest unit tests
  docs/                  # STRUCTURE.md, this plan, module docs
```

A project consumes it like this:

```cmake
add_subdirectory(engine)                      # the submodule
target_link_libraries(MyGame PRIVATE mfa::render mfa::physics2d mfa::gizmos)
```

**Assets.** Each module's pipelines load shaders through `Path::Get`. Today every project carries its own copy of the engine's shaders under `assets/shaders`. In WP1, engine shaders move to `assets/engine/` and are compiled at build time (`glslc` is in `/usr/bin`). Engine code resolves them through a second asset root, so a project's own `ASSET_DIR` stays for its own assets.

## Work packages

| WP | Title | Depends on | Status | Parallel-safe with |
|---|---|---|---|---|
| WP0 | Inventory and this plan | — | **done** | — |
| WP1 | Engine skeleton in this repo, from Splitter | — | todo | — |
| WP2 | Structure docs (README, `docs/STRUCTURE.md`, `AGENTS.md`) | WP1 | todo | WP3–WP6 |
| WP3 | Fix the known bugs once, with tests; switch logging to C++23 `std::format`/`std::print` | WP1 (g++-14: installed) | todo | WP2, WP5, WP6 |
| WP4 | Port Watermill engine features | WP1 | todo | WP2, WP5, WP6 (not WP3: both touch `LogicalDevice`) |
| WP5 | Port `sound_system` from CrazyTankGame | WP1 | todo | WP2–WP4, WP6 |
| WP6 | Migrate MFA-3D-Splitter | WP1 | todo | WP2–WP5 |
| WP7 | Migrate VolumetricCloud | WP6 | todo | WP8 |
| WP8 | Migrate CrazyTankGame | WP4, WP5, WP6 | todo | WP7 |
| WP9 | Wrap up the Watermill TimeShift game (on its own engine copy) | — | todo | anything |
| WP10 | Harvest Watermill tools into the engine | WP4, WP9 | todo | — |
| WP11 | Migrate Watermill | WP10 | todo | — |
| WP12 | Bedrock-only consumers (optional) | WP3 | todo | anything after WP3 |
| WP13 | Merge `unified-engine` → default branches, tag the engine `v3.0.0` | WP6–WP8, WP11 | todo | — |
| WP14 | Blog posts on mohammadfakhreddin.github.io (deferred by the user) | WP13 | later | — |

### WP1 — Engine skeleton

- **Branch:** `unified-engine` in this repo.
- **Source:** Splitter @ `4795d13`: `bedrock/`, `engine/*`, `webview/`, `shared/`, `engine/libs/`, and the submodule logic in the top-level `CMakeLists.txt`.

Steps:
1. Replace the 2024 engine with Splitter's. Keep this repo's git history, and record the source commit in the commit message. Set `CMAKE_CXX_STANDARD 23`.
2. Move `bedrock/`, `webview/` and `shared/` under `engine/`.
3. Give each module a namespaced target (`mfa::…`) with `target_include_directories(... PUBLIC ...)`, replacing global `include_directories`.
4. Add options `MFA_ENGINE_WITH_RENDER`, `_WEBVIEW`, `_SHARED` and so on. Fetch only the submodules the enabled modules need, using Splitter's `mfa_missing_submodules` approach.
5. Move engine-owned shaders and fonts to `assets/engine/`, compile shaders at build time, and add the engine asset root to `Path`.
6. Bring over `executables/empty_app` from MFA_Engine_V.2.0.0 as the smoke-test example. Remove the 2024 examples, or port them if they still build.

**Done when:** a fresh clone builds the engine and `empty_app` in Debug and Release on Linux, `empty_app` opens a window, and `add_subdirectory` from a dummy parent project builds with only `mfa::bedrock` enabled.

### WP2 — Structure docs

Write:
- `README.md`: what the engine is, how to add it to a project, how to build;
- `docs/STRUCTURE.md`: each module's purpose, target, dependencies, options, asset handling, naming conventions (`Init`/`Internal_`) and namespace;
- `AGENTS.md`: ported from MFA_Engine_V.2.0.0.

**Done when:** a new project can be set up from the README alone.

### WP3 — Fix known bugs once

Switch `BedrockLog`/`BedrockString` to C++23 `std::format`/`std::print`. CrazyTankGame's uncommitted `std::format` rewrite of `BedrockLog`/`BedrockString` is a starting point; ask the user for it. Re-verify each bug in the list above against the unified code. Fix it, and add a CTest unit test where the bug is deterministic: string formatting, ThreadPool, Time, Transform, BufferTracker data. Vulkan synchronization fixes are checked with validation layers in `empty_app` instead.

**Done when:** `ctest` passes and `empty_app` runs with no validation errors.

### WP4 — Port Watermill engine features

- **Source:** Watermill @ `007f056`.

Steps:
1. Add `engine/physics_2d` and `engine/gizmos` as modules. Rename `Private_`→`Internal_` and `Instantiate`→`Init`, and apply the namespace decision.
2. Port `ScheduleForDestruction`/`CleanRenderTasks` into the Splitter-style `LogicalDevice`.
3. Port `SetGlobalPosition` and `onGet`/`onSet`.
4. Add a `physics_2d` example under `executables/`.

**Done when:** it builds, and the example shows colliders drawn with gizmos.

### WP5 — Port `sound_system`

- **Source:** CrazyTankGame @ `dfde89a`, `engine/sound_system`.

Steps:
1. Add `SDL2_mixer` as an optional submodule.
2. Add an `MFA_ENGINE_WITH_SOUND` option, off by default.
3. Add a small sound example. The 2024 template's `executables/sound` is the starting point.

### WP6 — Migrate MFA-3D-Splitter (first consumer)

Steps:
1. Create a worktree from `main` on the `unified-engine` branch.
2. Add this repo as a submodule at `engine/`.
3. Delete the vendored `bedrock/`, `engine/`, `webview/` and `shared/`.
4. Point the CMake at the `mfa::` targets.
5. Remove the SDL2/Vulkan submodules from the project; the engine brings them.

**Done when:** the CLI and GUI build in Debug and Release, the GUI opens, and the CLI splits a sample model with the same result as before. Push the branch.

### WP7 — Migrate VolumetricCloud

Same steps as WP6, from local `MFA_Engine_V.2.0.0` @ `5a9a672`. That folder has 4 uncommitted files of the user's, which is why the work happens in a worktree. Apply the `MFA::` → `mfa::` rename.

### WP8 — Migrate CrazyTankGame

- **Precondition:** ask the user to commit their work in progress first: the logging rewrite and the physics and bullet fixes. That WIP changes `engine/bedrock` files, which must move to the engine repo or be dropped.

Steps:
1. Keep the game-specific `Physics2D` (Register/Raycast/MoveAABB API) inside `executables/crazy-tank-game/`. It isn't Watermill's physics.
2. Decide where CrazyTankGame-only render utilities go: MeshRenderer, MeshInstance, FlatShading/BlinnPhong pipelines, ConsolasFontRenderer, and Line/Point renderers (replaced by gizmos).
3. Apply the `MFA::` → `mfa::` rename and the `Instantiate`/`Init` renames.

**Done when:** the game builds and is playable.

### WP9–WP11 — Watermill

- **WP9:** finish the TimeShift game on its current vendored engine. Known state: "Physics is missing some collisions" and "Working on the player class" (2025-09-28).
- **WP10:** move the reusable parts into engine modules: sprite rendering (with the instancing and depth-order fixes from Watermill's TODOs), scene system, resource manager, input.
- **WP11:** migrate Watermill like WP6.

### WP12 — Bedrock-only consumers (optional)

MachineLearningCPP, shape_analysis_official_repo, MDX_PBD_Extension, MDX_COLLISION_EXTENSION and udp_template link `mfa::bedrock` (+ `mfa::jobs`) only. Their folder layout is CamelCase (`src/Bedrock`), so include paths and names need adapting.

### WP13 — Merge and release

Merge `unified-engine` into the default branch of every repo, without squashing, so that the submodule commits stay reachable. Tag the engine `v3.0.0`, and point each project's submodule at the tag.

## Log

- 2026-12-28 — GCC 14.3 installed (`/usr/bin/g++-14`); `std::format` and `std::print` checked. WP3 now waits only on WP1. CrazyTankGame's in-progress `std::format` logger builds and passes ASan/UBSan tests with it (see the Toolchain section).
- 2026-12-28 — Decisions recorded: namespace `mfa`, C++23 with `std::format`/`std::print`, `shared/` → `mfa::shared`, submodule at `engine/`. A GCC 14 install is needed before WP3.
- 2026-12-28 — WP0 done. Surveyed 14 local copies and the user's GitHub repos (via `gh`), picked the base, and wrote this plan. Bugs found by reviewing CrazyTankGame are in `CrazyTankGame/BUGS.md`.
