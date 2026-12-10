# Shader recompiler and differential diagnostics

The shader diagnostic subsystem is a permanent development component, not a game-specific debug patch. It helps isolate semantic bugs without having to relaunch an entire title.

## Recompiler

`src/graphics/shader/recompiler/` contains the RDNA2 instruction decoder, control-flow construction, guest-to-IR translation, transformation passes and SPIR-V emitter. Metal translation uses SPIRV-Cross and the explicit Metal shader ABI.

The IR is the shared semantic representation; resource materialization and addressing are part of its correctness. Verify scalar/vector provenance, lane masks and subgroup behavior, LDS barriers, signedness, floating-point conversions, descriptor indirection and buffer bounds whenever changing IR or backend lowering.

## Independent CPU reference

`src/graphics/shader/diag/rdna2ComputeInterpreter.*` independently evaluates supported RDNA2 compute operations against a memory view recording mapped ranges and writes. It can detect a discrepancy that existing GPU code alone would otherwise conceal.

The interpreter is not a complete GPU implementation or absolute hardware oracle. Report unsupported instructions, invalid memory and execution-step limits explicitly rather than treating them as matching output. CPU reference fixes and GPU translation fixes should be tested separately.

## Synthetic differential tests

Build and run the synthetic suite on macOS:

```sh
cmake --build _Build/macos --target shader_differential_tests
_Build/macos/shader_differential_tests
```

The suite compares modeled guest semantics with Metal execution, including cases for wave masks, LDS atomics/barriers, buffer offsets, loop-carried vector values, unused argument-buffer bindings, SDWA, safe floating-point math and comparison operations. Consult `tests/shaderDifferentialTests.cpp` for the precise current cases.

## Offline capture and replay

Capture format: `src/graphics/shader/diag/computeCapture.*`. A versioned record can include guest instructions, shader IDs, dispatch dimensions, user data, SPIR-V, MSL/ABI information, descriptors and pre/post memory regions. Capture files may contain proprietary shader code and game memory: they are strictly private diagnostic artifacts.

Runtime capture is opt-in:

| Environment variable | Role |
|---|---|
| `KYTY_CS_CAPTURE_DIR` | External private output directory; enables capture |
| `KYTY_CS_CAPTURE_HASHES` | Optional shader-hash filter |
| `KYTY_CS_CAPTURE_MIN_TICK`, `KYTY_CS_CAPTURE_MAX_TICK` | Optional capture tick range |
| `KYTY_CS_CAPTURE_MAX_COUNT` | Optional capture count limit |

Keep capture scope minimal. Replay privately without starting the original title:

```sh
_Build/macos/shader_differential_tests --capture-file "/external/private/dispatch.kcsd"
_Build/macos/shader_differential_tests --capture-dir "/external/private/captures"
_Build/macos/shader_differential_tests --capture-dir "/external/private/captures" --chain --stop-on-first-diff
```

Isolated replay checks each recorded dispatch independently. Chain mode propagates intermediate state so errors in earlier writers are not hidden by later captured input. Use `--bvh-invariants` only when explicitly investigating BVH-specific invariants. A fast-math-dependent result does not prove an error is ULP-only. The standalone CPU-only `shader_capture_tests` validates the KCSD serialization and rejection of malformed/empty captures. Capture coverage is compute-oriented; do not assume arbitrary graphics pipeline restoration.

## Triage

| Observation | Investigate |
|---|---|
| Isolated interpreter and Metal disagree with identical valid input | Translation, ABI, resource mapping, interpreter semantics |
| Isolated replay passes; chained replay diverges | First incorrect producer, ordering, propagation, synchronization |
| Integer, bitfield, descriptor, address or memory-boundary differences | Structural semantic error; never hide behind float tolerance |
| Only small floating-point differences | Operation precision, NaN/denormal policy, allowed rounding and safe-math comparison |
| Unmapped range, invalid capture or inconsistent resource bytes | Missing/incorrect capture, guest-memory or resource-tracking problem |
| GPU execution/compilation failure or timeout | Translation validation, resource availability, pipeline/synchronization failure |
| Interpreter rejects operation | Reference coverage gap, not proof of a GPU regression |

These categories guide diagnosis and are not a claim that every root cause can be inferred automatically. Reproduce using a newly authored minimal fixture; pin the semantic expectation, resource layout and edge cases; add it to the regression suite.

## Data policy

Never commit captured dispatch records, extracted shaders, commercial game binaries, private logs containing raw game bytes, memory dumps or derived game caches.

Commit only synthetic fixtures and independently authored reproductions, with provenance. Reports may contain sanitized textual error summaries, commit IDs, capability data and non-sensitive counters.
