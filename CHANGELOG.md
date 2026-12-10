# Changelog

Changes are recorded by source commit until the independently named project adopts a release policy. This file does not announce a release or claim game playability.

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

Additional implementation and validation changes should be recorded here after review; historical upstream releases remain in Git history.
