# Development and validation

## Requirements

- Apple Silicon macOS with Rosetta 2 for x86-64 runtime builds.
- Xcode 26 SDK / Command Line Tools, CMake 3.24 or newer, Ninja, Git and `glslangValidator`.
- All recursive submodules initialized; first configure may fetch additional dependencies.
- Optional Qt 6 matching the selected process architecture for launcher builds.
- MoltenVK/Vulkan loader only when exercising applicable Vulkan workflows.

Use separate build trees for each architecture and build profile. An ARM64 test target does not validate guest x86-64 execution.

## Source build and test

```sh
git submodule update --init --recursive
cmake --preset macos-rosetta-release
cmake --build --preset macos-rosetta-release --parallel 4
ctest --preset macos-rosetta-release --output-on-failure
```

Use `macos-rosetta-debug` for debug builds, `macos-rosetta-diagnostics` for diagnostic builds and `macos-arm64-metal-tests` for the intentionally restricted, native ARM64 host-side Metal test configuration. Substitute the same preset name in configure, build and test commands.

Hosted CI uses `ctest --preset macos-rosetta-release -L host-cpu` for device-independent tests. Full CTest remains separate and may require physical Metal hardware, an active display session, guest address-space reservation support, and a Vulkan reference loader for inherited Vulkan tests.

Use `cmake --list-presets` to inspect available configurations. To run an individual test, select its exact registered CTest name with `ctest --preset macos-rosetta-release -R <name> --output-on-failure`.

The manual headless configuration shown in the [README](../README.md) can also be used when debugging CMake directly. The optional Qt launcher requires a matching Qt installation and `KYTY_BUILD_LAUNCHER=ON`; set `CMAKE_PREFIX_PATH` accordingly.

## Validation checklist

1. Record `git rev-parse HEAD`, `git status --short`, SDK/toolchain versions, host and build architectures, build type and backend.
2. Configure from a clean checkout; build applicable targets.
3. Run registered CTest suites and explicit standalone diagnostic targets when not registered.
4. Run synthetic Metal and differential tests on a Metal-capable host; GUI/window tests require a suitable interactive session.
5. Compare results with the baseline using the same setup and distinguish unsupported environments from regressions.
6. Where lawful game input is independently available, record runtime behavior separately using the compatibility report format. Never treat synthetic success as title-level validation.

Typical targeted test areas include resource materialization/provenance, shader control flow/compute, memory tracking/page management, synchronization, Metal API behavior and guest instruction handling.

## Local data and distribution

Build and install outputs are disposable. Use distinct cache and working directories per build/backend, and run private games outside the repository. Existing executable, environment variable and configuration names remain stable pending project naming and migration decisions.

Treat pipeline caches, shader artifacts, diagnostic captures, saves and title files as sensitive local data. Do not check them into source control.

Experimental local application/disk-image staging is available through `scripts/package_macos.sh <build-directory> <output.dmg>` after configuring a Qt-enabled x86-64 build. It is not a notarized or validated release. Before publishing either, validate loader paths, embedded dependencies, signatures, entitlement requirements and startup on a clean target machine. Include required notices and corresponding source for the exact build.

## Existing technical notes

These inherited notes remain useful as background and may describe earlier code or different hosts; do not treat their compatibility claims as current Metal results.

- [Asynchronous pipeline](../ASYNC_PIPELINE.md)
- [Patch mechanism](PATCHES.md)
- [Upstream AMD/iGPU resolution work](IGPU_RESOLUTION_SCALE.md)
- [FSR 3.1 integration notes](FSR31.md)
- [Inherited compatibility notes](HISTORICAL_COMPATIBILITY.md)
