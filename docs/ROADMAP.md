# Technical roadmap

Priorities are ordered to protect functional progress. They are not release promises.

| Priority | Focus | Exit criteria |
|---|---|---|
| P0 | Functional compatibility and gameplay | Reproducible progress beyond startup and menus, with stable gameplay sessions and documented blockers |
| P1 | Semantic correctness and stability | Structural shader divergences reproduced synthetically, resource/synchronization invariants covered, crashes triaged rather than suppressed |
| P2 | Metal backend consolidation | Explicit ownership and backend boundaries, reliable pipeline/cache validation, no unnecessary MoltenVK runtime requirement for native Metal |
| P3 | UMA and performance optimization | Correct aliasing/coherency, measured memory and performance improvements on versioned workloads, no regression in P1/P2 suites |
| P4 | Multi-title compatibility | Repeatable results across multiple engines/titles, documented independently of upstream and other backends |
| P5 | Native x86-64 → ARM64 dynamic translation | Defined guest CPU interfaces and correctness corpus, then an independently validated translation backend |

## Operating rules

1. A passing game startup or single rendered frame is not gameplay evidence.
2. Reduce title-specific failures into reusable regression tests.
3. Keep Vulkan as a reference for shared semantics while useful.
4. Prefer correctness fixes over heuristics and broad speculative refactors.
5. Treat ARM64 host tests and ARM64 guest execution as distinct milestones.
6. Stage application bundling and disk-image distribution only after reproducible build and smoke-test procedures. A future signed and notarized distribution needs independent verification and an exact corresponding-source reference.
