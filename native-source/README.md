# Native source snapshots — POPEYEPLAY Outlast Android

This review export is intended to give contributors real editable C, C++ and Java code. It does **not** constitute a standalone APK build or a complete engine source release. The original PC game and generated guest translation units are excluded. The snapshots must be reviewed for ownership, dependency licenses, game-derived content and secrets before publication. Do not relicense upstream files or original game content.

| Folder | Checkpoint and purpose |
|---|---|
| `runtime/dxvk045` | Windows compatibility, audio callbacks, source-voice lifetime, input and D3D9 state bridge |
| `graphics/dxvk023` | Earlier renderer bridge snapshot; check actual active link provenance before applying a fix |
| `android/src` | Honor launcher and touch controls inherited from DXVK043-HUD |
| `third_party/faudio` | Selected DXVK047 modified FAudio files, if the upstream license was available |

`source-inventory.json` records source hashes, missing files and detected upstream commit IDs. `missing-local-includes.json` is a preliminary list of absent quoted includes, not a compiler dependency analysis. Upstream commit IDs do not capture uncommitted modifications. Local upstream modifications need their own reviewed patches and notices.

## How contributors can make progress

1. Audio: inspect `audio029.h`, `dispatch038.h`, `audio036_callbacks.h` and `effect038.h`. Measure guest source-buffer starvation separately from device PCM underruns. Keep callback ordering and voice lifetime valid. Use the FAudio changes as a starting point for an isolated audio test harness built against the matching upstream source.
2. FPS: inspect `d3d9.c` and `dxvk_render.cpp`. Investigate repeated DXT1/DXT5 creation failures, CPU decompression and unnecessary state changes. Use format capability checks; do not cache transient allocation failures as permanent format failures.
3. Launcher: inspect `LauncherConfig.java` and `MainActivity.java`. Verify graphics settings reach engine configuration and touch coordinate scaling matches the chosen resolution.
4. Submit a small pull request with a description, test case, before/after timing, and device/driver information. See the repository's `docs/TESTING.md` and `docs/BUILD-WORKFLOW.md`.

Maintainer integration still requires the private local link inputs and legally obtained game files. No native compilation or physical test is implied by this export. The long-term goal is a reproducible build that generates game-derived inputs locally from the user's own copy, plus independently runnable bridge tests. Until that exists, the maintainer must build and test integrated patches.
