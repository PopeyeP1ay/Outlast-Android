<p align="center">
  <img src="assets/Outlasticon.png" alt="Outlast Android icon" width="144">
</p>

<h1 align="center">OUTLAST — Android</h1>
<p align="center"><strong>POPEYEPLAY | ARM64 • Vulkan/DXVK • Static recompilation</strong></p>
<p align="center"><em>Unofficial experimental port • Work in progress • Contributors welcome</em></p>

## About

This project explores running the original Windows game Outlast (2013) on Android through ahead-of-time x86-to-ARM64 recompilation and a native compatibility runtime. The goal is to preserve the original gameplay, assets and audio while improving mobile performance. It is not a remake, PC streaming service or Winlator frontend.

The original GOG PC game files are required and are not distributed here. This repository is a developer workflow and technical handover, not a complete independently buildable port or a finished release.

## Current progress

- Original gameplay reached the Mount Massive Asylum gate on a physical HONOR X6c.
- Native ARM64 execution and Vulkan rendering through a D3D9/DXVK bridge.
- Original game audio via XAudio2 compatibility, FAudio, SDL3 and native codec support; gameplay stuttering remains.
- Touch movement, camera look, interaction, night vision/camera zoom, lean and document controls implemented in earlier tested builds.
- Launcher and graphics settings; settings application and resolution compatibility still need work.
- DXVK050: 145,246 recovered guest entries retained; 23 additional engine translation units optimized after exact baseline verification (27 total targeted optimized units including DXVK049).
- DXVK050 compiled, signed and installed on the physical phone. Gameplay/performance regression testing for this build is pending in the supplied evidence.
- DXVK051: icon-only packaging experiment; successful final package not yet verified in the supplied evidence.

## Performance evidence

Device: HONOR X6c (NIC-LX2), Mali-G52 MC2, ARM64. Target: sustained 30 FPS with stable original audio.

| Metric | DXVK048 | DXVK049 |
|---|---:|---:|
| Median sampled FPS (1000 / median frame time) | 11.2 | 14.2 |
| Highest sampled FPS | 23.8 | 24.2 |
| Median sampled render-thread CPU time | 80.53 ms | 48.43 ms |
| Sampled frame records | 48 | 36 |
| Compressed-texture fallbacks | 374 | 559 |
| Audio queue median | 74.26 ms | 74.63 ms |

Different gameplay scenes and capture lengths: these are descriptive samples, not a controlled benchmark or proof of a causal speedup. Present time is not GPU execution time. DXVK050 FPS is not yet established here.

## Architecture

```mermaid
flowchart TD
    A[Legally owned GOG game files] --> B[Local asset loader]
    C[Original x86 executable] --> D[Local static recompilation]
    D --> E[ARM64 guest functions + dispatch]
    B --> E
    F[Android launcher + touch input] --> G[Compatibility runtime]
    E <--> G
    G --> H[D3D9 bridge / DXVK]
    H --> I[Vulkan / Android GPU]
    G --> J[XAudio2 / FAudio / SDL3]
    J --> K[Android audio output]
```

## Developer workflow

- [Build and checkpoint workflow](docs/BUILD-WORKFLOW.md)
- [Known issues and engineering priorities](docs/KNOWN-ISSUES.md)
- [Evidence and reproducible testing](docs/TESTING.md)
- [How to contribute](CONTRIBUTING.md)
- [Checkpoint scripts (reference only)](reference/README.md)

## Help wanted

Contributions are particularly welcome for audio scheduling and guest source-buffer starvation, ARM64 engine performance, compressed-texture handling on Mali, startup logo/audio skipping and graphics settings. Please submit measurable, narrowly scoped fixes with before/after logs and device information.

## Credits

- Original Outlast game: Red Barrels.
- Unofficial Android port development and integration: **POPEYEPLAY**.
- Third-party projects: [DXVK](https://github.com/doitsujin/dxvk), [FAudio](https://github.com/FNA-XNA/FAudio), [SDL](https://github.com/libsdl-org/SDL), [LLVM](https://github.com/llvm/llvm-project), Ogg/Vorbis and other dependencies under their respective licenses.
- Development assistance: ChatGPT.

## Legal and distribution

Unofficial fan/research project, not affiliated with or endorsed by Red Barrels. Outlast and related assets belong to their respective owners. Purchase the original game separately. No game executables, cooked assets, extracted game code, proprietary libraries, private keys or prebuilt APKs are included in this initial workflow package. Only publish code and artwork you have permission to redistribute. Third-party components retain their own licenses and notices. No blanket license is asserted over the original game or third-party code; project-owned code licensing must be decided by the maintainer.
