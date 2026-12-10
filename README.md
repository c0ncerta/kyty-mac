# Kyty-Mac

**An experimental PlayStation 5 emulator focused on Apple Silicon and Metal.**

Kyty-Mac is an independent macOS-first development project derived from the KytyPlus lineage. It prioritizes Metal and Apple Silicon while retaining the existing `kyty_emulator` CLI and guest ABI for compatibility. See [credits and upstream lineage](CREDITS.md).

Native Metal rendering is the primary graphics direction on macOS. The emulator itself currently executes x86-64 code, using Rosetta 2 on Apple Silicon; it is **not a native ARM64 PS5 emulator**.

## Status

| Component | Current scope |
|---|---|
| CPU execution | Existing x86-64 guest execution and compatibility patches; Rosetta on Apple Silicon |
| GPU | Metal execution path, shared rendering infrastructure, Vulkan reference path |
| Shaders | RDNA2 decode, intermediate representation, SPIR-V emission, Metal translation and ABI |
| Diagnostics | Independent compute interpreter, synthetic differential tests, offline capture replay |
| Compatibility | Experimental; current Metal results require reproducible title-specific reports |
| Distribution | Source builds first; macOS application packaging is a future delivery milestone |

No game is claimed playable on this branch without a verified report. See [compatibility](COMPATIBILITY.md) for the evidence policy and separate upstream history.

## Architecture

```text
Guest executable / game image
          |
Loader, guest memory, kernel and HLE services
          |
x86-64 execution (Rosetta on Apple Silicon)
          |
Guest GPU commands (RDNA2)
          |
Shader decoder -> IR and passes -> SPIR-V
                                     |
              +----------------------+-------------------+
              |                                          |
         Vulkan path                          SPIRV-Cross -> MSL
         reference path                         Metal ABI / runtime

Diagnostic compute interpreter <-> captured dispatch / synthetic fixture
                                     |
                               Metal replay
```

The renderer shares resource tracking, scheduling and caches with inherited infrastructure. Metal is a native host graphics API; this does not imply that every component of the process is ARM64-native or that all Vulkan dependencies have been removed.

- [Architecture and module boundaries](docs/ARCHITECTURE.md)
- [Metal backend and shader ABI](docs/METAL.md)
- [Shader recompiler, RDNA2 interpreter and differential validation](docs/SHADER_DIAGNOSTICS.md)

## Build from source

Use an Apple Silicon Mac with Rosetta 2, Xcode/Command Line Tools (Apple Clang and the macOS SDK), Git, CMake 3.24+, Ninja and `glslangValidator` (Xcode 26 SDK). A Qt 6 installation supporting the target architecture is needed only for the optional launcher.

```sh
git clone --recurse-submodules https://github.com/c0ncerta/kyty-mac.git
cd kyty-mac
git submodule update --init --recursive

cmake -S . -B _Build/macos -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=x86_64 \
  -DKYTY_BUILD_LAUNCHER=OFF

cmake --build _Build/macos --target kyty_emulator
_Build/macos/kyty_emulator --help
```

For full test-enabled builds, use the `macos-rosetta-release` CMake preset; debug, diagnostic and ARM64 host-only test presets are documented below. CMake may fetch additional pinned dependencies on first configuration. See [development and validation](docs/DEVELOPMENT.md) for required tools, diagnostics and build profiles. The Vulkan comparison path may require a compatible Vulkan loader/MoltenVK at runtime; the Metal path is distinct.

## Install and run

Install the executable and accompanying assets into a local prefix:

```sh
cmake --install _Build/macos --prefix _Build/macos/install
```

The emulator requires independently obtained, compatible game input. It includes no game files, proprietary firmware or system modules.

```sh
_Build/macos/install/kyty_emulator --game "/path/to/owned/game"
```

Use `--help` to discover supported CLI options. Run from an isolated working directory outside the checkout when testing a game: saves, caches, diagnostic outputs and logs must not enter the source tree.

## Roadmap

| Priority | Goal |
|---|---|
| **P0** | Functional compatibility and gameplay |
| **P1** | Semantic correctness and stability |
| **P2** | Metal backend consolidation |
| **P3** | Unified memory (UMA) and performance optimization |
| **P4** | Multi-title compatibility |
| **P5** | Native x86-64 to ARM64 dynamic translation |

These are priorities, not claims of completed milestones. See the [technical roadmap](docs/ROADMAP.md) for exit criteria.

## Contributing

Start with [CONTRIBUTING.md](CONTRIBUTING.md), [development](docs/DEVELOPMENT.md), [changelog](CHANGELOG.md), and the issue templates. Prefer small correctness fixes with synthetic regression tests over title-specific workarounds and unverified performance claims.

**Never submit** games, commercial binaries, keys, firmware, private saves, memory captures, extracted shaders, or assets from proprietary titles. Use authored synthetic reproductions or sanitized textual diagnostics.

## License and attribution

The project remains licensed under [GPL-2.0](LICENSE), preserving the original license and [upstream credits](CREDITS.md). Third-party libraries carry their respective notices.

This is an independent interoperability and research project. It is not affiliated with or endorsed by Sony Interactive Entertainment. PlayStation and PS5 are trademarks of their respective owners. See [DISCLAIMER.md](DISCLAIMER.md).
