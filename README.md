# Using CMake Presets (Example)

Example CMake project demonstrating how to use **CMake Presets** across **different compilers and operating systems**, and how to build an application that depends on a **shared (dynamic) library**.

This repo contains:
- `calculator` shared library (DLL/.so)
- `UsingCmakePresetsApp` executable that links to `calculator`
- A post-build step that copies the built shared library next to the executable

## Project layout

- `CMakeLists.txt` — top-level project
- `CMakePresets.json` — configure/build presets
- `app/` — application target
- `libs/calculator/` — shared library target
- `build/` — out-of-source build output (ignored by git)

## Requirements

- CMake (presets file declares 3.23+; project itself requires 3.16+)
- A C++20-capable compiler

### Windows

Pick one:
- Visual Studio 2022 (MSVC toolset)
- MSVC Build Tools + Ninja
- LLVM (for `clang-cl`) + MSVC toolchain

### Linux

Pick one:
- GCC
- Clang

## Targets

- `calculator` (shared library)
- `UsingCmakePresetsApp` (executable)

The application adds a **post-build** command that:
- prints generator expression values
- copies the built `calculator` shared library into the app’s output directory

That means after a successful build you should find the executable and the shared library in the same folder (e.g. `.exe` + `.dll` on Windows, or ELF + `.so` on Linux).

## Presets

Presets are defined in `CMakePresets.json`.

### Configure presets

- `vs2022-x64` — Visual Studio 2022 solution generator (x64)
- `msvc-debug`, `msvc-release` — Ninja generator using `cl`
- `clangcl-debug`, `clangcl-release` — Ninja generator using `clang-cl`
- `gcc-debug`, `gcc-release` — Linux Ninja + GCC
- `clang-debug` — Linux Ninja + Clang

Notes:
- The base preset enables `CMAKE_EXPORT_COMPILE_COMMANDS=ON` (useful for tooling like clangd).
- Windows presets are guarded by host OS conditions; Linux presets only show up on Linux.

### Build presets

- `vs-debug`, `vs-release` — build the Visual Studio generator preset (`vs2022-x64`) in Debug/Release
- `msvc-debug`, `msvc-release`
- `clangcl-debug`, `clangcl-release`

## How to build

### Windows (Visual Studio solution)

Configure:

```powershell
cmake --preset vs2022-x64
```

Build:

```powershell
cmake --build --preset vs-debug
# or
cmake --build --preset vs-release
```

### Windows (Ninja + MSVC)

```powershell
cmake --preset msvc-debug
cmake --build --preset msvc-debug
```

### Windows (Ninja + clang-cl)

```powershell
cmake --preset clangcl-debug
cmake --build --preset clangcl-debug
```

### Linux (Ninja + GCC / Clang)

Configure:

```bash
cmake --preset gcc-debug
# or
cmake --preset clang-debug
```

Build (no build presets are defined for Linux in this repo, so build the generated build directory):

```bash
cmake --build build/gcc-debug
# or
cmake --build build/clang-debug
```

## Where the outputs go

Each configure preset writes to:

- `build/<presetName>/`

Examples:
- `build/vs2022-x64/`
- `build/msvc-debug/`
- `build/gcc-debug/`

Within those, the app binary output directory depends on the generator and configuration.

## Why the DLL gets copied

On Windows (and often on Linux too), an executable that links to a shared library typically needs that library to be discoverable at runtime.

This example uses a post-build copy step so that:
- the executable and shared library end up together
- running the app from the build output directory “just works”


