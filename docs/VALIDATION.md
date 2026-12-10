# Validation — macOS reorganization

Validation performed on December 10, 2026, using the local Apple Silicon host and the source revision `d9f4c2d3` before this report.

- x86-64 Release emulator and all maintained CTest targets compiled successfully.
- A clean local checkout with pinned submodules and cached dependencies compiled the checkpoint from scratch, then rebuilt the reorganized revision successfully. Network dependency resolution from a fresh remote clone was not verified.
- Native ARM64 Metal host-only binaries compiled. Translation of 19 synthetic embedded SPIR-V shaders to MSL passed. GPU-dependent ARM64 tests could not create a Metal device or display in the execution environment.
- Device-independent x86-64 CTest selection: **18/18 passed**. Full CTest: **34/64 passed**, 30 failed. The CLI regression, event queue lifetime and AVPlayer stream tests passed in the final run.

## Outstanding failures

| Count | Failure / evidence |
|---:|---|
| 23 | Guest direct-memory reservation fails (12,800 MiB), preventing the renderer, VM, scheduler, tiler and resource-cache tests from reaching their assertions. |
| 4 | Metal device unavailable (shader CFG, differential, Metal smoke and Hito2); SDL also reported no display. |
| 1 | Kernel filesystem suite tries to initialize Vulkan video in a display-less session. |
| 1 | SSE4a signal emulator reports unexpected refusal, also seen on the baseline binaries; exact cause needs hardware reproduction. |
| 1 | AVPlayer read-ahead test expects five ready video frames with six output buffers; current retirement policy retains in-flight frames. Stream-level regression passes, but the read-ahead/lifetime contract requires independent testing. |

The above is not a gameplay or performance claim. Baseline CTest was incomplete because test executables were excluded from the default build. Full behavioral equivalence to the checkpoint has not been established. Remaining compiler warnings include inherited `codecvt` deprecation and legacy macOS guest address-space linker flags. Qt launcher packaging, .NET SDK suites, and live game execution were not verified.
