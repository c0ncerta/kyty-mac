# Changelog

Changes are recorded by source commit until the independently named project adopts a release policy. This file does not announce a release or claim game playability.

## Unreleased — Kyty-Mac identity

- Adopt the independent Kyty-Mac identity, GitHub repository destination and macOS application bundle.
- Keep the existing CLI, guest ABI, namespaces and environment variables to avoid compatibility regressions.

## Unreleased — macOS Metal consolidation

### Existing implementation checkpoint

- `1c2f177f`: preserved in-progress resource materialization changes and shader regression tests.
- `32584fc9`: added a Metal safe-math reference, persistent MSL/ABI caching, parallel SPIRV-Cross translation and expanded VOPC support.
- `4d5e18ab`: corrected Metal argument-buffer slot clobbering, SDWA semantics and buffer-device-address capture.
- `81951208`: retained pre-differential-diagnostics checkpoint.

### Reorganization

- Defined macOS/Apple Silicon focus, Metal graphics direction and Rosetta CPU constraints.
- Separated historical reports and current compatibility evidence.
- Added architecture, Metal, shader diagnostic, development, roadmap and attribution documentation.
- Reworked contribution and reporting templates; removed inherited promotional artwork from the branch tip.

### Software and tests

- Separate Metal startup from the Vulkan window implementation and avoid MoltenVK device discovery in the macOS launcher.
- Report the actual host execution mode (including Rosetta); keep existing guest CPU execution unchanged.
- Restore the existing `--user-name` CLI contract and correct non-copyable pipeline ownership in the Vulkan regression suite.
- Validate capture record bounds, reject malformed/incomplete input, prevent truncated differential matches, and use oracle PRE rather than POST state for chain replay.
- Add synthetic capture serialization/classification regressions and device-independent SPIR-V-to-MSL translation checks.
- Add macOS Rosetta Release/Debug/diagnostic presets and a separately constrained ARM64 host-test preset. Register and build `kyty_tests` explicitly.
- Separate hosted CPU checks from opt-in hardware CTest; make legacy packaging manual and read-only. Add experimental local app/disk-image staging.
- Ignore private captures, shader caches, saves, packages, and signing credentials.

Historical upstream releases remain in Git history. See the validation report for tested capabilities and environment constraints.
