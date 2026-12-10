# Metal backend

Metal is the strategic graphics path for macOS. The emulator uses Metal through native Objective-C++ wrappers while the overall process currently remains x86-64 under Rosetta on Apple Silicon. The common renderer still contains inherited Vulkan infrastructure; Metal is not a MoltenVK translation layer.

## Source areas

- `graphics/metal/metalContext.*`: device discovery and capabilities.
- `graphics/metal/metalRuntime.*`: resource allocation, pipeline compilation, command encoding, timeline events and binary archives.
- `graphics/metal/metalFormat.*`: host texture/data format mapping.
- `graphics/metal/metalShaderTranslator.*`, `metalShaderAbi.*`: SPIR-V-to-MSL translation, bindings and layout metadata.
- `graphics/host_gpu/renderer`: inherited pipeline and resource caches, backend routing.
- `graphics/presentation`: native window and frame presentation.

Paths above are relative to `src/`.

## Resource and argument-buffer invariants

The shader translator and runtime must agree on every binding's semantic source, Metal index, resource class, offsets, size and use state. An unused reflected binding must not overwrite a live argument-buffer slot. Validate stage-specific bindings and buffer-size metadata with synthetic fixtures before changing layouts.

Use explicit lifetimes for dispatch resources. Shared memory on Apple Silicon is a physical-memory property, not a guarantee that every guest address is directly usable by Metal or that CPU/GPU accesses are automatically synchronized. Preserve range/alignment validation, alias handling, dirty tracking and visibility transitions. Ensure every resource referenced indirectly by an argument buffer is retained and declared resident where Metal requires it.

## Synchronization

CPU writes, GPU reads, GPU writes, CPU readback and resource reuse must occur in a well-defined order. Timeline events and command-buffer completion are distinct from barriers between GPU operations. Prefer the narrowest correct synchronization; do not globally disable waits or readbacks to hide stalls.

When adjusting synchronization, test overlapping ranges, repeated dispatches, command order and resource lifetime. A passing isolated dispatch does not validate dependent dispatch chains.

## Shader and pipeline caches

Pipeline reuse must match shader identity, specialization constants, resource layout/ABI and host capabilities. The current implementation has persistent MSL/ABI artifacts and Metal binary archive support.

When debugging, compare fresh-cache and warm-cache results. Never assume equality of textual MSL proves equivalent binding semantics. Keep caches local and disposable; never publish cached artifacts from proprietary titles.

## Vulkan comparison

Vulkan remains part of the reference and inherited rendering infrastructure. MoltenVK is only relevant to the Vulkan-on-Metal route and must not be required for native Metal execution unless a concrete shared dependency still needs it.

The differential tooling compares the RDNA2 interpreter with the Metal path; Vulkan is an additional reference where an equivalent test exists, not automatically a third execution in every differential test.

## Validation

Use `macos_metal_tests`, `macos_metal_hito2_tests` and `shader_differential_tests` where supported. For native window/compositor validation, use the emulator's `--metal-window-smoke` option in an interactive macOS session. GPU availability and test process architecture must be recorded.
