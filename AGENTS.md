# Repository contribution rules

These rules apply to the whole repository. They are adapted from MFA_Engine_V.2.0.0.

## This engine is shared

Several projects use this repository as a git submodule; see `docs/UNIFICATION_PLAN.md`.

- A change to a public API breaks every project that uses it. Make such changes on purpose and mention them in the commit message.
- Add new engine features as an option-gated module when only some projects need them, following the existing `MFA_ENGINE_WITH_*` options.
- Keep `mfa::bedrock` free of Vulkan and SDL: tools that don't render link only bedrock.
- Read `docs/STRUCTURE.md` before adding a module, an option or an asset path.

## Preserve the working tree

- Treat existing modifications and untracked files as user-owned work.
- Don't edit generated build output, or third-party code in `submodules/`, `engine/libs/` or `engine/webview/litehtml/`, unless the task explicitly requires it.
- Don't commit generated shader binaries (`*.spv`), build output, `imgui.ini` or IDE folders. Shaders are compiled at build time.

## Stay within the requested scope

- Change only the files and behavior the request needs.
- Don't modify adjacent shader stages or rendering behavior without explicit approval from the user. If such a change seems necessary, explain why and ask first.

## Code

- Everything lives in the `mfa` namespace.
- New singletons are created with `Init()`, and their helpers behind a static API are named `Internal_...`.
- Logging uses `std::format` strings: `MFA_LOG_INFO("{} items", count)`. Don't add printf-style formatting.
- Format with the repository's `.clang-format`.

## Examples and visual tests

- Rendering demos and manual visual tests belong in `executables/<example_name>/`.
- Use `snake_case` for the directory and `PascalCaseApp` for the CMake target, class and source-file prefix.
- Start from `executables/empty_app` unless another example is a closer template. Copy the template; don't modify it while creating the new example.
- Rename all copied files, classes, constructors, includes, header guards, window titles and CMake source entries. Leave no template names in the new directory.
- Give every example its own README describing its purpose, controls, assets and expected result.
- Register every example in the root `CMakeLists.txt`, inside `if(MFA_ENGINE_BUILD_EXAMPLES)`.
- Keep example-specific assets under `assets/<example_name>/`. Engine-owned shaders stay in `assets/engine/`.
- Search the new directory for stale template names, and build and run the new target when the environment permits it.

## Automated tests

- First decide whether a requested test is automated or visual. A GPU- or window-driven visual test is normally an example under `executables/`; a deterministic, non-interactive check is an automated test.
- Put automated tests under `tests/<component>/` and name the targets `<Component>Tests`.
- Register them with CTest using `add_test`, and add the folder to `tests/CMakeLists.txt`.
- Tests must return a nonzero exit code on failure, take no interactive input and not depend on execution order.
- Keep unit tests small and deterministic. Label hardware-dependent or long-running tests as integration tests and document their prerequisites.
- Run `ctest --test-dir <build> --output-on-failure` when the environment permits it.

For the full workflow and templates, see `docs/ADDING_EXAMPLES_AND_TESTS.md`.
