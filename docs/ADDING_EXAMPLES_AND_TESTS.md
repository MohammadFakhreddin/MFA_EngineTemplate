# Adding examples and tests

The engine uses example applications for interactive rendering demos and manual visual tests. Automated, non-interactive checks are registered with CTest instead.

Adapted from MFA_Engine_V.2.0.0's guide for this repository's CMake layout.

## Choose the right type

| Need | Location | How it runs |
| --- | --- | --- |
| Rendering demo, GPU experiment or visual regression check | `executables/<example_name>/` | Launch the example and look at the result |
| Deterministic unit or integration check | `tests/<component>/` | Run it through CTest |

Don't turn an interactive Vulkan application into an automated unit test. Keep the rendering example, and where practical move the deterministic logic into engine code that can be tested without a window.

## Add an example application

Use this naming scheme. For an example named "shell texturing":

| Item | Name |
| --- | --- |
| Directory | `executables/shell_texturing/` |
| Target and application class | `ShellTexturingApp` |
| Implementation | `ShellTexturingApp.cpp` |
| Header | `ShellTexturingApp.hpp` |
| Entry point | `ShellTexturingAppMain.cpp` |
| README | `executables/shell_texturing/README.md` |

### 1. Copy the template

Copy `executables/empty_app` to `executables/<example_name>`, using a snake_case directory name. Leave the template unchanged.

Rename the copied source files to the new `PascalCaseApp` name. Also rename the class, constructors, method definitions, includes, include guard, the logical device's application name and the README content.

This search must find no leftover template names:

```bash
grep -rnE "EmptyApp|Empty project|Empty application" executables/<example_name>
```

### 2. Define the target

Update the copied `CMakeLists.txt`:

```cmake
add_executable(ExampleNameApp
    ExampleNameAppMain.cpp
    ExampleNameApp.cpp
    ExampleNameApp.hpp
)
set_target_properties(ExampleNameApp PROPERTIES FOLDER "examples")
target_link_libraries(ExampleNameApp PRIVATE mfa::render mfa::shared mfa::webview)
```

Link only the engine modules the example uses. If it needs an optional module that examples don't require today (gizmos, physics2d, sound), it is already on when the engine is built on its own.

Register the directory in the root `CMakeLists.txt`, next to the other examples:

```cmake
if(MFA_ENGINE_BUILD_EXAMPLES)
    add_subdirectory(executables/empty_app)
    add_subdirectory(executables/example_name)
endif()
```

Add this line only after the directory and its `CMakeLists.txt` exist.

### 3. Add assets and documentation

Put example-specific models, textures and configuration under `assets/<example_name>/`, and load them with `mfa::Path::Get("<example_name>/...")`.

Put the example's shader sources under `assets/<example_name>/shaders/`, and compile them at build time like the engine's own shaders:

```cmake
mfa_add_shaders(ExampleNameApp
    SOURCE_DIR "${MFA_ENGINE_DIR}/assets"
    OUTPUT_DIR "${MFA_ENGINE_ASSET_OUTPUT_DIR}"
    SHADERS
        example_name/shaders/Example.vert.hlsl
        example_name/shaders/Example.frag.hlsl)
```

Then load them with `mfa::Path::GetEngine("example_name/shaders/Example.vert.spv")`. Never commit `.spv` files.

The example's README must state:

- what the example demonstrates;
- how to run it;
- its controls and reload shortcuts;
- the assets or hardware features it needs;
- what a successful render looks like.

### 4. Build and verify

Build only the new target for a quick check:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target ExampleNameApp
./build/executables/example_name/ExampleNameApp
```

Check that it opens, resizes, renders the expected content and closes cleanly, with no validation-layer errors in the log. If something in the environment stops a check, report it instead of skipping it silently.

## Add an automated test

CTest is already set up: the root `CMakeLists.txt` calls `enable_testing()` and adds `tests/` when `MFA_ENGINE_BUILD_TESTS` is on. `tests/bedrock` is the existing example.

### 1. Create a test executable

Create `tests/<component>/CMakeLists.txt` with a target named `<Component>Tests`:

```cmake
add_executable(ComponentTests ComponentTests.cpp)
set_target_properties(ComponentTests PROPERTIES FOLDER "tests")
target_link_libraries(ComponentTests PRIVATE mfa::bedrock)
add_test(NAME ComponentTests COMMAND ComponentTests)
```

Register it in `tests/CMakeLists.txt` with `add_subdirectory(<component>)`.

Use the standard library and a small check helper, as `tests/bedrock/BedrockTests.cpp` does, until a test framework is adopted on purpose. The executable must return `0` on success and a nonzero value on failure.

### 2. Keep tests reliable

- Give each check one clear behavior and failure message.
- Avoid network access, user-specific absolute paths, interactive windows, timing-sensitive sleeps and shared mutable state.
- Use small checked-in fixtures, and find them through CMake or `Path::Get`, not the current shell directory.
- Keep GPU or hardware-dependent checks apart from ordinary unit tests, and label them:

```cmake
set_tests_properties(ComponentGpuTests PROPERTIES LABELS "integration;gpu")
```

### 3. Run tests

```bash
cmake --build build --target ComponentTests
ctest --test-dir build --output-on-failure
```

To run one test or one label:

```bash
ctest --test-dir build -R ComponentTests --output-on-failure
ctest --test-dir build -L integration --output-on-failure
```

## Review checklist

- Names match across the directory, source files, target, class and README.
- CMake references only directories and files that exist.
- The new example or test has focused documentation.
- The new target builds, or the exact blocker is written down.
- Existing examples, user changes and submodules are untouched.
