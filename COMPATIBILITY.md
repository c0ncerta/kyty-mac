# Compatibility

This branch focuses on native Metal graphics under a Rosetta-hosted x86-64 emulator process on Apple Silicon. Compatibility on previous KytyPlus releases, Vulkan on other platforms or delegated shadPS4 titles is not evidence for this implementation.

**No current gameplay-level result is asserted here yet.** The historical upstream reports are preserved separately in [docs/HISTORICAL_COMPATIBILITY.md](docs/HISTORICAL_COMPATIBILITY.md). They are leads for retesting, not a compatibility count.

## Report levels

| Status | Required observation |
|---|---|
| Does not boot | Crash or hang before visual output |
| Boots / logos only | Visual startup output; no menu |
| Reaches menu | Interactive main menu; no confirmed gameplay |
| Ingame (broken) | Gameplay reached; critical rendering, logic, audio, input or stability issues |
| Ingame (playable-ish) | Gameplay roughly functions in a bounded test; major limitations remain |
| Playable | Meaningful gameplay tested across multiple sessions and major progress checkpoints; no known blocking faults in tested scope |
| Other | Evidence does not fit the above levels |

Do not mark a title playable based on a splash screen, a single frame, shader compilation or a synthetic test.

## Native (PS5)

Current branch reports only, reviewed with exact commit, macOS version, Apple GPU model, process architecture, backend, test duration and remaining limitations.

| Title | Title ID | Status | Last tested (version) | Reports |
|---|---|---|---|---|
| No verified current-branch reports | | | | |

## Report requirements

Use the compatibility issue template with exact source commit, game version, operating system / hardware, backend and build mode. Include reproduction steps, duration, how far gameplay progressed, and sanitized error excerpts. Performance results need the test method and settings.

Keep contrary results side by side by backend, operating system, architecture and version; they must not overwrite one another automatically.

Do not attach extracted shaders, proprietary game data, screenshots containing confidential content, firmware or memory dumps. PS4 execution through a delegated backend is reported separately and never counted as PS5 compatibility.
