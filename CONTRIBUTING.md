# Contributing

Prioritize correctness, regression prevention and functional progress over cosmetic changes.

## Before opening a change

- Build the current branch using [development instructions](docs/DEVELOPMENT.md).
- Record the exact commit, build profile, host architecture, process architecture and graphics backend.
- Reduce a failure to an independently authored synthetic fixture whenever possible.
- Preserve existing behavior unless a correctness regression is demonstrated. Explain risks and tradeoffs for changed synchronization, resource lifetime or guest semantics.

## Scope and review

Keep each pull request focused. Separate diagnostics, semantic fixes and structural changes. Avoid unrelated formatting or renaming, especially externally visible CLI options, configuration keys and caches. A title-specific workaround belongs in an explicit isolate with applicability conditions and a removal criterion.

Use existing C++20 conventions; follow neighboring code and the repository's configured checks. Keep Objective-C++ Metal implementation details behind platform-facing interfaces. Do not make common code depend on Metal headers unnecessarily.

## Regression and compatibility

Include exact test commands and outcomes. A build result, synthetic GPU result, game startup and gameplay are distinct levels of evidence.

For graphics work, use [shader diagnostics](docs/SHADER_DIAGNOSTICS.md), compare independent references where applicable, and report unsupported interpreter operations separately from numeric and structural mismatches. Do not simply silence an error to make a test pass.

For compatibility reports, use [COMPATIBILITY.md](COMPATIBILITY.md) definitions and the issue template. Include sanitized excerpts rather than entire logs. Never report a title as playable without evidence.

## Repository hygiene

- Never submit game images, commercial binaries, proprietary firmware, keys, private saves, captures of game memory, extracted shaders or generated caches.
- Synthetic fixtures must be authored or appropriately licensed; document provenance.
- Keep build outputs, diagnostic data and local configurations outside the checkout or in ignored directories.
- Preserve copyright and license notices; see [CREDITS.md](CREDITS.md).
- AI-assisted contributions must still be reviewed, understood and tested by the submitting contributor.

## Pull requests

Target the active development branch. Describe the problem, fix, boundary conditions, verification and untested paths. Use the PR template and link relevant issues. No force pushes to shared development branches, and no unrelated history rewrites.
