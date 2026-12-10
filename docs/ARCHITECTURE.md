# Architecture

The project retains its upstream C++20 codebase while reducing platform coupling incrementally. The current CPU execution model is x86-64; Metal is the native host GPU API, not a native ARM64 CPU implementation.

## Module map

| Path | Responsibility |
|---|---|
| `src/main.cpp`, `src/emulator.cpp` | CLI, initialization and emulator orchestration |
| `src/package`, `src/loader` | Package/image access, ELF loading, runtime linking, guest instruction patches |
| `src/kernel`, `src/libs` | Guest kernel and HLE APIs |
| `src/common`, `src/common/platform` | Shared utilities, memory, threads, platform implementation |
| `src/core` | Existing CPU-related and optimization interfaces; not a complete dynamic translator |
| `src/graphics/guest_gpu` | Guest GPU register state, packet decoding and submission |
| `src/graphics/host_gpu` | Shared/inherited renderer, resource management, scheduling and Vulkan infrastructure |
| `src/graphics/metal` | Metal device/context, resource wrappers, shader translation, ABI and pipeline runtime |
| `src/graphics/presentation` | Windows, frame presentation and post-processing |
| `src/graphics/shader/recompiler` | RDNA2 decode, CFG, frontend translation, IR, transformations and SPIR-V emission |
| `src/graphics/shader/diag` | Capture format, independent RDNA2 compute interpreter |
| `tests` | Authored regression, synthetic GPU and host API tests |
| `src/launcher` | Optional UI |

## Platform boundaries

Keep shared guest semantics independent of API implementation where practical:

- Guest GPU commands and canonical shader IR must not embed host resource handles.
- Renderer components coordinate resources and scheduling; native Metal object ownership belongs to the Metal runtime.
- Vulkan remains a reference path for supported workflows. Existing Vulkan types inside shared code signal a boundary to improve rather than a reason to remove the code wholesale.
- macOS Objective-C++ code belongs in platform adapters; common C++ APIs should not require Cocoa or Metal headers where opaque handles suffice.
- Guest compatibility workarounds should be isolated in the loader, patches or clearly scoped library adapters. Avoid hardcoded title behavior in shared shader or scheduling algorithms.

## CPU execution roadmap

The existing x86-64 execution path and guest-address-space setup are deliberately retained. Rosetta enables the x86-64 process to run on Apple Silicon; it does not make the emulator's guest execution ARM64-native.

A future dynamic recompiler should introduce a tested boundary for guest CPU state, guest memory accesses, exceptions and host calls, instruction decoding/lowering, translated blocks and invalidation. Preserve guest ABI, address-space semantics and self-modifying code behavior. Define cross-architecture correctness fixtures before implementing an ARM64 code generator.

Do not replace the current CPU path until the future path can meet equivalent correctness and regression criteria.

## Stability principles

Treat semantic correctness, synchronization and resources as coupled invariants. A shader compiler fix that depends on stale host cache entries is incomplete; a performance optimization that removes a necessary barrier is a regression.

Use the [diagnostic workflow](SHADER_DIAGNOSTICS.md) and [Metal backend notes](METAL.md) when changing those boundaries.
