# Reorganization audit

This audit describes the local checkpoint and architecture decisions, not game compatibility or a release announcement.

## Source and provenance

- Working branch before reorganization: `macos-metal-work`, at `32584fc9`, matching the locally cached origin ref.
- Baseline checkpoint including all pending tracked changes: `1c2f177f` (12 files, 984 insertions, 116 deletions). The original diff, Git refs/bundle and submodule pins are stored locally outside the source tree.
- The configured destination is `c0ncerta/KytyPlus`; immediate upstream is `Coder787-source/KytyPlus`. The available checkout is shallow. Comparison against local `v5.9` (`e8bb0998`) shows 137 files changed at the baseline checkpoint. Full upstream history and live remote equality require a successful fetch.
- The reorganization branch is a descendant of the baseline; it does not rewrite upstream history. Original license files and gitlinks are unchanged.

## Architectural decisions

| Area | Current state and rationale | Next validation / improvement |
|---|---|---|
| Metal ownership | Native Metal window initialization lives outside Vulkan-specific startup; common graphics context and renderer still use Vulkan-shaped types. | Extract backend-neutral capability and resource interfaces only with equivalent tests. |
| UMA | Private textures with staging and tracked Shared/Private buffers are intentional; physical unified memory does not eliminate synchronization or format constraints. | Measure working-set usage, residency, transfer traffic and coherence on hardware; never blindly convert all resources to shared. |
| Synchronization | `MasterSemaphore::Wait` and Metal events coordinate deferred retirement. Failed command buffers can leave waiters pending; asynchronous failure reporting needs a distinct failure path. | Add failure-injection/timeout tests before changing event completion. Do not signal successful completion for failed GPU writes. |
| Argument buffers | Existing binding code skips unused bindings, records resource usage and actual buffer byte sizes. | Preserve slot-collision, alignment, read/write and size regressions. |
| Shader cache | MSL/ABI disk format is versioned and hashed; cache paths currently use `_PipelineCache` and title IDs. Process-local temporary file sequences and startup cleanup may collide across simultaneous instances. | Process-safe atomic publication, no deleting live temporary files, cache-key version/migration tests. |
| Game patches | Existing narrowly gated loader/game-specific fixes remain in place to avoid losing functional boot progress. | Move to validated patch interfaces as independent reproductions land. |
| CPU execution | x86-64 guest execution remains the supported path; Rosetta on Apple Silicon is explicit. | Define guest state, memory, exception, host-call and block invalidation contracts before any ARM64 dynamic translation. |
| Distribution | Existing internal namespaces, executable/bundle names, configuration keys and user paths retain ABI and on-disk continuity. | Choose a name and define migration/versioning before changing these identifiers. Qt and notarized distribution require independent validation. |

## Publication hygiene

The branch removes inherited promotional game screenshots from the tip, adds ignore rules for proprietary outputs and generated files, and does not add captured shader dumps, retail packages, firmware, saves or personal signing material. Historical commits remain intact. Reduced opcode/descriptor regression cases are source-level tests, not complete extracted shader files; inherited public FPKG crypto material remains in the package implementation to preserve existing behavior. No new game keys were added. Review artifacts before any new release.

## Legacy test inventory

The root CMake/CTest suite is the maintained validation entry point. The independent `tests/CMakeLists.txt` is an inherited experimental harness with a machine-specific include path and an old hardware prototype that allocates 16 GiB and does not establish runtime compatibility; it is not part of the maintained build. Other unregistered test sources require separate integration and validation. Do not present those experiments as passing tests or delete them without equivalent coverage.
