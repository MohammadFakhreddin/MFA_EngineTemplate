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
| First consumers | MFA-3D-Splitter, VolumetricCloud, CrazyTankGame, Watermill. |
| Order | Unify the core first. Watermill was first planned last, after its game wrap-up; on 2026-12-28 the user asked to move every project onto the latest engine, so Watermill was migrated (WP11) and its wrap-up and tool harvesting (WP9, WP10) now happen on the unified engine. |
| Optional modules | `physics2d`, `gizmos`, `webview`, `shared` and `sound` are optional: a project turns on only what it uses. |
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

The engine's CMake stops with an error on GCC older than 13. GCC 13 has `std::format` but not `std::print`, so `BedrockLog.cpp` falls back to `fwrite` when `__cpp_lib_print` is missing. That keeps Splitter's MinGW (GCC 13) Windows build working.

A build directory that was configured with g++-12 keeps that compiler: configure it again with `cmake --fresh ... -DCMAKE_CXX_COMPILER=g++-14 -DCMAKE_C_COMPILER=gcc-14`.

## Inventory (surveyed 2026-12-28; don't redo it)

### Copies and how they relate

| Copy (local path under ~/Desktop/Projects) | Remote | Branch @ commit | Engine last changed | Notes |
|---|---|---|---|---|
| MFA-3D-Splitter | MFA-3D-Splitter (public) | main @ 4795d13 | 2026-12-10 | **Base.** `bedrock/` is at the top level; has `webview/` and `shared/`; namespace `mfa`. |
| MFA_Engine_V.2.0.0 | MFA_Engine_V.2.0.0 (public; formerly named **VolumetricCloud**, and GitHub still redirects the old name) | main @ 06430b5 on GitHub; the local folder's main is at 5a9a672, 7 commits behind | 2026-10-24 | One repo, not two. Splitter's parent: 18/20 bedrock files and 30/31 render files are identical. Has the boids, empty_app and shell_texturing samples, and the `AGENTS.md` rules. The local folder has 4 uncommitted files of the user's. |
| Watermill | Watermill (public) | physics @ 007f056 | 2025-09-28 | The only modern `physics_2d` (10 files) and `gizmos`; also the TimeShift game. Docs live in `docs/`. |
| LettierVulkan | Watermill (public) | main @ 2025-06-18 | 2025-06-18 | An older clone of Watermill `main`, not a separate project. |
| CrazyTankGame | CrazyTankGame (public) | main @ dfde89a | 2024-09-11 | An old 4-file `physics_2d` (game-specific API), plus `sound_system` (SDL2_mixer). Its bugs are in `BUGS.md`. |
| WebView, SSRT_InvKinematics, Animation-Assignment5 | same names | — | 2024–2025 | Older copies with the same layout. Not being migrated. |
| MachineLearningCPP, shape_analysis_official_repo, MDX_PBD_Extension, MDX_COLLISION_EXTENSION, udp_template | same names | — | — | Use only `Bedrock` (+ JobSystem), in a different folder layout. Optional WP12. |
| *(GitHub only)* InverseKinematics, SurfaceDeformation, cinpact, vulkan-engine | public | — | 2023–2025 | Not cloned locally. SurfaceDeformation and cinpact have an `engine/physics/Collision` (3D) module; vulkan-engine is the 2023 engine with 3D colliders. |

Lineage: Template (2024) → WebView / CrazyTankGame → Watermill `main` → {Watermill `physics`, MFA_Engine_V.2.0.0 (VolumetricCloud) → Splitter}.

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

- ~~`MFA_STRING_VA` stack over-read for log messages over 1,023 characters, and `sprintf` overflow risk in `MFA_STRING`/`MFA_APPEND`.~~ Fixed by the `std::format` logging switch (cda1381); `tests/bedrock` covers long messages.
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
- `ObserverCamera::Update` warps the mouse only when the window *doesn't* have focus (`windwHasFocus == false`, ObserverCamera.cpp:149); the 2024 code did it when the UI didn't have focus, so the check is inverted.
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
    asset_system/        -> mfa::assets
    importer/            -> mfa::importer
    render_system/       -> mfa::render      (Vulkan, SDL2, ImGui, ImPlot)
    shared/              -> mfa::shared      (optional)
    gizmos/              -> mfa::gizmos      (optional; WP4)
    physics_2d/          -> mfa::physics2d   (optional; WP4; turns gizmos on)
    webview/             -> mfa::webview     (optional; litehtml)
    sound_system/        -> mfa::sound       (optional; WP5; SDL2_mixer)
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

Optional modules are on by default only when the engine is the top-level project. A consumer turns on what it needs by setting normal variables before `add_subdirectory(engine)`, for example `set(MFA_ENGINE_WITH_PHYSICS2D ON)`. Each optional module needs `MFA_ENGINE_WITH_RENDER` (on by default).

**Assets (implemented in WP1).** Engine shader sources live in `assets/engine/shaders/` and are compiled with `glslc` at build time (`cmake/MfaShaders.cmake`, `mfa_add_shaders`) into the build folder. Engine pipelines load them with `Path::GetEngine(...)`, which uses the `MFA_ENGINE_ASSET_DIR` define; an `engine_asset_dir.txt` file in the working directory overrides it. A project's own assets stay under its `assets/` and are loaded with `Path::Get(...)` (`MFA_ASSET_DIR`, default `${CMAKE_SOURCE_DIR}/assets`).

## Work packages

| WP | Title | Depends on | Status | Parallel-safe with |
|---|---|---|---|---|
| WP0 | Inventory and this plan | — | **done** | — |
| WP1 | Engine skeleton in this repo, from Splitter | — | **done** | — |
| WP2 | Structure docs (README, `docs/STRUCTURE.md`, `AGENTS.md`) | WP1 | **done** | WP3–WP6 |
| WP3 | Fix the known bugs once, with tests; switch logging to C++23 `std::format`/`std::print` | WP1 (g++-14: installed) | **in progress:** logging done, bug fixes todo | WP2, WP5, WP6 |
| WP4 | Port Watermill engine features | WP1 | **in progress:** ported, example todo | WP2, WP5, WP6 (not WP3: both touch `LogicalDevice`) |
| WP5 | Port `sound_system` from CrazyTankGame | WP1 | **in progress:** ported, example todo | WP2–WP4, WP6 |
| WP6 | Migrate MFA-3D-Splitter | WP1 | **done** | WP2–WP5 |
| WP7 | Migrate VolumetricCloud (MFA_Engine_V.2.0.0) | WP6 | **done** | WP8 |
| WP8 | Migrate CrazyTankGame | WP4, WP5, WP6 | **done** (follow-ups below) | WP7 |
| WP9 | Wrap up the Watermill TimeShift game (now on the unified engine) | WP11 | todo | anything |
| WP10 | Harvest Watermill tools into the engine | WP4, WP9 | todo | — |
| WP11 | Migrate Watermill | WP4 | **done** (moved ahead of WP9/WP10 at the user's request) | — |
| WP12 | Bedrock-only consumers (optional) | WP3 | todo | anything after WP3 |
| WP13 | Merge `unified-engine` → default branches, tag the engine `v3.0.0` | WP6–WP8, WP11 | todo | — |
| WP14 | Blog posts on mohammadfakhreddin.github.io (deferred by the user) | WP13 | later | — |

### Where things are (2026-12-28)

| Repo | Branch | Head | Engine pin | Local worktree |
|---|---|---|---|---|
| MFA_EngineTemplate | `unified-engine` | b55a6da is the last code change; later commits are docs | — | the main checkout |
| MFA-3D-Splitter | `unified-engine` | 58266e4 | b55a6da | `MFA-3D-Splitter-unified` |
| MFA_Engine_V.2.0.0 (VolumetricCloud) | `unified-engine` | 0b6425b | b55a6da | `VolumetricCloud-unified` |
| Watermill | `unified-engine` | 9333717 | b55a6da | `Watermill-unified` |
| CrazyTankGame | `unified-engine` | 0a4cf24 | ed071a5 | `CrazyTankGame-unified` |

All branches are pushed. Worktree folders are next to the originals under `~/Desktop/Projects`.

### Migration checklist for a project

What the migrated projects needed, in the order that worked:

1. Make a worktree on a `unified-engine` branch. Remove the vendored engine folders, the engine shader folders under `assets/shaders/` (and `ColorUtils.hlsl`), and the SDL2/Vulkan submodules (`git rm`, then delete the leftover empty `submodules/` folder).
2. `git submodule add -b unified-engine https://github.com/MohammadFakhreddin/MFA_EngineTemplate.git engine`. To save the download, first run `git clone --reference <local engine checkout> --dissociate -b unified-engine <same url> engine`; `submodule add` then stages the existing clone instead of cloning again.
3. Top-level CMake: C++23, `cmake_minimum_required(VERSION 3.21)`, fetch the `engine` submodule if it's missing, set the `MFA_ENGINE_WITH_*` options the project uses, `add_subdirectory(engine)`, and link `mfa::` targets.
4. Code changes:
   - `MFA::` → `mfa::`, and `Instantiate` → `Init` (`LogicalDevice`, `Path`, `SoundSystem`).
   - `LogicalDevice::Instance->X` and stored device pointers → static `LogicalDevice::X`.
   - Logging: run `tools/printf_to_format.py` over the sources, then fix what it reports. `MFA_STRING(var, fmt, ...)` becomes `var = mfa::String::Format(...)`.
   - With GCC, glm swizzles must use the function form: `.xy()` instead of `.xy`.
   - Watermill-era `MFA_VARIABLE3`/`MFA_VARIABLE2` are the engine's `MFA_VARIABLE4`/`MFA_VARIABLE3`.
   - `UI::Update()` takes no argument; `UI::Render(recordState, deltaTimeInSec)`.
5. Build Debug and Release with g++-14 and run every executable for a few seconds with validation layers. Running an app can rewrite tracked `.spv` files of the project's own shaders: restore them before committing.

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

Same steps as WP6. Done from GitHub's `origin/main` @ `06430b5`, because the local folder's main (5a9a672) is 7 commits behind it. That folder has 4 uncommitted files of the user's, which is why the work happens in a worktree.

### WP8 — Migrate CrazyTankGame

- **Done 2026-12-28** from `main` @ dfde89a. The user asked to migrate now and to apply the needed engine-side edits afterward, so their uncommitted work in the `CrazyTankGame` checkout was left out of the branch. Follow-ups:
  - The user's uncommitted engine-side edits (ThreadPool, LogicalDevice, RenderBackend, importer changes) are to be applied to this repo afterward. Their logging rewrite is already covered by WP3.
  - The game-side fixes in that uncommitted work (the Physics2D `_itemList` fix and the Bullet `Die()` fix) still need to be carried into `executables/crazy-tank-game` on the branch.
  - The 2024 render utilities live in `executables/common` (`CrazyTankCommon`) until they move into the engine's shared module.

Steps (as done):
1. Keep the game-specific `Physics2D` (Register/Raycast/MoveAABB API) inside `executables/crazy-tank-game/physics_2d/`. It isn't Watermill's physics.
2. CrazyTankGame-only render utilities (MeshRenderer, MeshInstance, the FlatShading, Line, Point and TextOverlay pipelines, ConsolasFontRenderer, and the Line/Point renderers) went to `executables/common/`, with their shaders in the game's `assets/shaders/`. The unused 2024 BlinnPhong pipeline was dropped.
3. Followed the migration checklist above. Sound stays off: `main` doesn't use the sound system (it lives on the `doing-sound` branch).
4. Fixed the Release build: `idMap += "\n";` sat outside `#ifdef MFA_DEBUG` (since 4e2a83f).

**Done when:** the game builds and is playable.

### WP9–WP11 — Watermill

- **WP9:** finish the TimeShift game, now on the `unified-engine` branch. Known state: "Physics is missing some collisions" and "Working on the player class" (2025-09-28).
- **WP10:** move the reusable parts into engine modules: sprite rendering (with the instancing and depth-order fixes from Watermill's TODOs), scene system, resource manager, input.
- **WP11 (done):** migrated like WP6. Watermill's docs (`ARCHITECTURE`, `ENGINE_SYSTEMS`, `API_REFERENCE`, `SHARED_UTILITIES`, `WEBVIEW_INTEGRATION`) describe the engine; they carry a note about the move and are good material for WP2.

### WP12 — Bedrock-only consumers (optional)

MachineLearningCPP, shape_analysis_official_repo, MDX_PBD_Extension, MDX_COLLISION_EXTENSION and udp_template link `mfa::bedrock` (+ `mfa::jobs`) only. Their folder layout is CamelCase (`src/Bedrock`), so include paths and names need adapting.

### WP13 — Merge and release

Merge `unified-engine` into the default branch of every repo, without squashing, so that the submodule commits stay reachable. Tag the engine `v3.0.0`, and point each project's submodule at the tag.

## Log

- 2026-12-28 — Verified all five `unified-engine` branches from fresh GitHub clones (engine 8504725, Splitter 58266e4, MFA_Engine_V.2.0.0 0b6425b, Watermill 9333717, CrazyTankGame 0a4cf24). All build in Debug and Release with GCC 14 (no new warnings), the engine tests pass, and every app (EmptyApp, MfaGui, BoidsApp, ShellTexturingApp, TimeShift, CrazyTankGame, MeshViewer) runs without errors. Screenshots were compared with builds of the pre-migration commits: EmptyApp, ShellTexturingApp and the MfaGui mesh view are pixel-identical; the CrazyTankGame and MeshViewer 3D views match (only the timer text and ImGui window state differ); Boids differs only by simulation state; the Splitter CLI split output is identical. One visible change: the TimeShift menu title is 8 px lower than in Watermill@007f056 (everything else on the menu is identical). It comes from the engine's webview, which re-lays out the document after `SetText` (`RebuildDocument` + `media_changed`) where Watermill's copy only rebuilt the document; to check during WP9. The pre-migration CrazyTankGame (dfde89a) aborts at startup in Debug on this machine because its logger asserts on SDL's harmless udev message, and Watermill@007f056 does not compile with GCC (member-style `.xy` swizzles); both are fixed on the branches.
- 2026-12-28 — WP8 done: CrazyTankGame `unified-engine` @ d1da110 (README fix 0a4cf24). CrazyTankGame and MeshViewer build in Debug and Release and render correctly without validation errors; a plain fresh clone configures and fetches only the submodules it needs. The user's uncommitted work was not included (see WP8 follow-ups).
- 2026-12-28 — WP2 done: new `README.md`, `docs/STRUCTURE.md`, `docs/ADDING_EXAMPLES_AND_TESTS.md` and `AGENTS.md` (the last two adapted from MFA_Engine_V.2.0.0). A throwaway project set up from the README alone (gizmos + physics2d) configured, fetched only the submodules it needs, built and found both asset roots.
- 2026-12-28 — Splitter and MFA_Engine_V.2.0.0 moved to engine b55a6da (58266e4, 0b6425b). Both build in Debug and Release; the Splitter CLI output is unchanged and every app runs without validation errors.
- 2026-12-28 — WP11 done: Watermill `unified-engine` @ 9333717 uses the engine submodule. TimeShift builds in Debug and Release and runs without validation errors. The engine gained `Math::RightVec2`/`UpVec2`, a `vec2` `MoveTowards` and `JsonUtils::TryGetArray` for it (b55a6da).
- 2026-12-28 — WP5 ported (0b2a568): `mfa::sound` from CrazyTankGame, with SDL2_mixer as a submodule. Example still to do.
- 2026-12-28 — WP4 ported (3eb2494, fdb5ceb, 595cc19): deferred command buffer destruction, `Transform::SetGlobalPosition`/`DirtyListener`, `MFA_VARIABLE4`, `mfa::gizmos` and `mfa::physics2d`. The physics example is still to do; Watermill exercises both modules.
- 2026-12-28 — WP7 done: MFA_Engine_V.2.0.0 (the renamed VolumetricCloud repo) `unified-engine` @ 2fb9ddb.
- 2026-12-28 — WP6 done: Splitter `unified-engine` @ 68809a0. The CLI split of a two-colour test cube matches the original build.
- 2026-12-28 — WP3 logging done (cda1381, ad82fe1): `std::format` logging with compile-time checked format strings, `tools/printf_to_format.py` to convert projects, and `tests/bedrock`. GCC 13 is accepted through an `fwrite` fallback for `std::print`.
- 2026-12-28 — WP1 done (d834bae, 3cbebf9): engine skeleton from Splitter@4795d13. A fresh clone builds the engine and `empty_app` in Debug and Release, and a parent project builds with only `mfa::bedrock` and `mfa::jobs`.
- 2026-12-28 — GCC 14.3 installed (`/usr/bin/g++-14`); `std::format` and `std::print` checked. WP3 now waits only on WP1. CrazyTankGame's in-progress `std::format` logger builds and passes ASan/UBSan tests with it (see the Toolchain section).
- 2026-12-28 — Decisions recorded: namespace `mfa`, C++23 with `std::format`/`std::print`, `shared/` → `mfa::shared`, submodule at `engine/`. A GCC 14 install is needed before WP3.
- 2026-12-28 — WP0 done. Surveyed 14 local copies and the user's GitHub repos (via `gh`), picked the base, and wrote this plan. Bugs found by reviewing CrazyTankGame are in `CrazyTankGame/BUGS.md`.
