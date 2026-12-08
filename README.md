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


## Complete launcher settings reference

**POPEYEPLAY — 130 graphics and display controls**, including all 125 advanced UE3 INI options. This inventory describes the published Java launcher source; it is not a claim that every option has a verified effect on the original Windows renderer under DXVK.

### Main graphics and display settings

| Control | Available choices |
|---|---|
| Textures | Very Low, Low, Medium, High, Very High, Custom (keep current) |
| Shadows | Very Low, Low, Medium, High, Very High, Custom (keep current) |
| Effects | Very Low, Low, Medium, High, Very High, Custom (keep current) |
| Render resolution (13 modes) | 800 × 600, 1068 × 600, 1280 × 720, 1336 × 600, 1604 × 720, 960 × 540, 854 × 480, 640 × 360, 600 × 300, 400 × 300, 320 × 180, 300 × 200, 640 × 480 |
| Screen scaling | Fit aspect ratio; Fill display (stretch) |

The three quality selectors are independent. Advanced overrides take precedence when explicitly selected. Each advanced control also offers **Use preset / keep**. Screen scaling changes display presentation, not necessarily the internal rendering resolution. Restart the game to change render resolution. Listed modes are exposed in the source, not all physically validated.

### All 125 advanced settings (exact names)

- 92 True/False options.
- 22 texture-group controls.
- 11 other advanced controls with selectable values.

The first column is the original UE3 configuration key; the second is the label displayed by the launcher. Values below exclude the universal **Use preset / keep** choice. Texture-group tuples are summarized as minimum LOD size / maximum LOD size / LOD bias, in source order; see the linked source for the complete filter, mip and streaming parameters.

| # | UE3 INI key | Launcher label | Explicit choices |
|---:|---|---|---|
| 1 | `AllowImageReflections` | AllowImageReflections | False; True |
| 2 | `AllowImageReflectionShadowing` | AllowImageReflectionShadowing | False; True |
| 3 | `AllowOpenGL` | AllowOpenGL | False; True |
| 4 | `AllowPerFrameSleep` | AllowPerFrameSleep | False; True |
| 5 | `AllowPerFrameYield` | AllowPerFrameYield | False; True |
| 6 | `AllowSecondaryDisplays` | AllowSecondaryDisplays | False; True |
| 7 | `AllowSkin` | AllowSkin | False; True |
| 8 | `AllowSubsurfaceScattering` | AllowSubsurfaceScattering | False; True |
| 9 | `AmbientOcclusion` | Ambient occlusion | False; True |
| 10 | `MaxAnisotropy` | Anisotropic filtering | 4; 1; 2; 8; 16 |
| 11 | `ApexClothingAllowApexWorkBetweenSubsteps` | ApexClothingAllowApexWorkBetweenSubsteps | False; True |
| 12 | `ApexClothingAllowAsyncCooking` | ApexClothingAllowAsyncCooking | False; True |
| 13 | `ApexDestructionSortByBenefit` | ApexDestructionSortByBenefit | False; True |
| 14 | `ApexGRBEnable` | ApexGRBEnable | False; True |
| 15 | `bAllowDownsampledTranslucency` | bAllowDownsampledTranslucency | False; True |
| 16 | `bAllowFracturedDamage` | bAllowFracturedDamage | False; True |
| 17 | `bAllowHardwareShadowFiltering` | bAllowHardwareShadowFiltering | False; True |
| 18 | `bAllowSeparateTranslucency` | bAllowSeparateTranslucency | False; True |
| 19 | `bAllowWholeSceneDominantShadows` | bAllowWholeSceneDominantShadows | False; True |
| 20 | `bApexClothingAsyncFetchResults` | bApexClothingAsyncFetchResults | False; True |
| 21 | `bDisableSkeletalInstanceWeights` | bDisableSkeletalInstanceWeights | False; True |
| 22 | `bEnableBranchingPCFShadows` | bEnableBranchingPCFShadows | False; True |
| 23 | `bEnableForegroundSelfShadowing` | bEnableForegroundSelfShadowing | False; True |
| 24 | `bEnableForegroundShadowsOnWorld` | bEnableForegroundShadowsOnWorld | False; True |
| 25 | `bEnableParallelAPEXClothingFetch` | bEnableParallelAPEXClothingFetch | False; True |
| 26 | `bForceCPUAccessToGPUSkinVerts` | bForceCPUAccessToGPUSkinVerts | False; True |
| 27 | `Bloom` | Bloom | False; True |
| 28 | `bMobileUsingHighResolutionTiming` | bMobileUsingHighResolutionTiming | False; True |
| 29 | `bUseConservativeShadowBounds` | bUseConservativeShadowBounds | False; True |
| 30 | `CompositeDynamicLights` | CompositeDynamicLights | False; True |
| 31 | `bAllowD3D9MSAA` | D3D9 MSAA (engine option) | False; True |
| 32 | `DecalCullDistanceScale` | DecalCullDistanceScale | 1.0; 0.500000; 1.000000; 0.250000 |
| 33 | `DepthOfField` | Depth of field | False; True |
| 34 | `DirectionalLightmaps` | Directional lightmaps | False; True |
| 35 | `Distortion` | Distortion | False; True |
| 36 | `DropParticleDistortion` | DropParticleDistortion | False; True |
| 37 | `DynamicLights` | Dynamic lights | False; True |
| 38 | `DynamicShadows` | Dynamic shadows | False; True |
| 39 | `DynamicDecals` | DynamicDecals | False; True |
| 40 | `FilteredDistortion` | Filtered distortion | False; True |
| 41 | `FloatingPointRenderTargets` | Floating point render targets | False; True |
| 42 | `FogVolumes` | FogVolumes | False; True |
| 43 | `bAllowPostprocessFXAA` | FXAA | False; True |
| 44 | `bAllowHighQualityMaterials` | High quality materials | False; True |
| 45 | `HighPrecisionGBuffers` | HighPrecisionGBuffers | False; True |
| 46 | `ScreenPercentage` | Internal render scale (%) | 100.000000; 25.000000; 50.000000; 67.000000; 75.000000; 85.000000 |
| 47 | `LensFlares` | Lens flares | False; True |
| 48 | `LightEnvironmentShadows` | Light environment shadows | False; True |
| 49 | `bAllowLightShafts` | Light shafts | False; True |
| 50 | `MaxShadowResolution` | Maximum shadow resolution | 1120; 256; 512; 768; 1024; 2048; 128 |
| 51 | `MaxWholeSceneDominantShadowResolution` | MaxWholeSceneDominantShadowResolution | 1344; 256; 512; 1024; 2048; 128 |
| 52 | `MinShadowResolution` | Minimum shadow resolution | 64; 32; 16; 128; 256 |
| 53 | `bAllowPostprocessMLAA` | MLAA | False; True |
| 54 | `MobileAllowDepthPrePass` | MobileAllowDepthPrePass | False; True |
| 55 | `MobileAllowGammaCorrectionWorldOverride` | MobileAllowGammaCorrectionWorldOverride | False; True |
| 56 | `MobileBumpOffset` | MobileBumpOffset | False; True |
| 57 | `MobileCachePreprocessedShaders` | MobileCachePreprocessedShaders | False; True |
| 58 | `MobileClearDepthBetweenDPG` | MobileClearDepthBetweenDPG | False; True |
| 59 | `MobileColorBlending` | MobileColorBlending | False; True |
| 60 | `MobileColorGrading` | MobileColorGrading | False; True |
| 61 | `MobileEnableMSAA` | MobileEnableMSAA | False; True |
| 62 | `MobileEnvMapping` | MobileEnvMapping | False; True |
| 63 | `MobileFlashRedForUncachedShaders` | MobileFlashRedForUncachedShaders | False; True |
| 64 | `MobileFog` | MobileFog | False; True |
| 65 | `MobileGfxGammaCorrection` | MobileGfxGammaCorrection | False; True |
| 66 | `MobileGlobalGammaCorrection` | MobileGlobalGammaCorrection | False; True |
| 67 | `MobileHeightFog` | MobileHeightFog | False; True |
| 68 | `MobileLoadCPreprocessedShaders` | MobileLoadCPreprocessedShaders | False; True |
| 69 | `MobileMinimizeFogShaders` | MobileMinimizeFogShaders | False; True |
| 70 | `MobileModShadows` | MobileModShadows | False; True |
| 71 | `MobileNormalMapping` | MobileNormalMapping | False; True |
| 72 | `MobileOcclusionQueries` | MobileOcclusionQueries | False; True |
| 73 | `MobileProfilePreprocessedShaders` | MobileProfilePreprocessedShaders | False; True |
| 74 | `MobileRimLighting` | MobileRimLighting | False; True |
| 75 | `MobileSceneDepthResolveForShadows` | MobileSceneDepthResolveForShadows | False; True |
| 76 | `MobileSharePixelShaders` | MobileSharePixelShaders | False; True |
| 77 | `MobileShareShaderPrograms` | MobileShareShaderPrograms | False; True |
| 78 | `MobileShareVertexShaders` | MobileShareVertexShaders | False; True |
| 79 | `MobileSpecular` | MobileSpecular | False; True |
| 80 | `MobileTiltShift` | MobileTiltShift | False; True |
| 81 | `MobileUseCPreprocessorOnShaders` | MobileUseCPreprocessorOnShaders | False; True |
| 82 | `MobileUsePreprocessedShaders` | MobileUsePreprocessedShaders | False; True |
| 83 | `MobileUseShaderGroupForStartupObjects` | MobileUseShaderGroupForStartupObjects | False; True |
| 84 | `MobileVertexMovement` | MobileVertexMovement | False; True |
| 85 | `MobileWarmUpPreprocessedShaders` | MobileWarmUpPreprocessedShaders | False; True |
| 86 | `MotionBlur` | Motion blur | False; True |
| 87 | `MotionBlurPause` | MotionBlurPause | False; True |
| 88 | `DetailMode` | Object detail | 2; 0; 1 |
| 89 | `OneFrameThreadLag` | OneFrameThreadLag | False; True |
| 90 | `OnlyStreamInTextures` | OnlyStreamInTextures | False; True |
| 91 | `AllowRadialBlur` | Radial blur | False; True |
| 92 | `ShadowFadeExponent` | ShadowFadeExponent | .25; 2.200000; 0.250000 |
| 93 | `ShadowFadeResolution` | ShadowFadeResolution | 128; 50; 80 |
| 94 | `ShadowFilterQualityBias` | ShadowFilterQualityBias | 0; -1; 1 |
| 95 | `ShadowTexelsPerPixel` | ShadowTexelsPerPixel | 1.27324; 1.0; 1.273240; 2.000000; 4.000000 |
| 96 | `SHSecondaryLighting` | SHSecondaryLighting | False; True |
| 97 | `SpeedTreeFronds` | SpeedTreeFronds | False; True |
| 98 | `SpeedTreeLeaves` | SpeedTreeLeaves | False; True |
| 99 | `StaticDecals` | StaticDecals | False; True |
| 100 | `bAllowTemporalAA` | Temporal AA | False; True |
| 101 | `UnbatchedDecals` | UnbatchedDecals | False; True |
| 102 | `UpscaleScreenPercentage` | Upscale internal render scale | False; True |
| 103 | `UseVsync` | VSync | False; True |
| 104 | `TEXTUREGROUP_Character` | TEXTUREGROUP_Character | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 256/4096/0; 128/4096/0 |
| 105 | `TEXTUREGROUP_CharacterNormalMap` | TEXTUREGROUP_CharacterNormalMap | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 512/4096/0; 256/4096/0 |
| 106 | `TEXTUREGROUP_CharacterSpecular` | TEXTUREGROUP_CharacterSpecular | 1/4096/0; 256/512/2; 256/512/2; 256/1024/2; 256/4096/0; 128/4096/0 |
| 107 | `TEXTUREGROUP_Cinematic` | TEXTUREGROUP_Cinematic | 1/4096/0; 1024/1024/0; 1024/1024/0; 2048/2048/0; 4096/4096/1; 4096/4096/0 |
| 108 | `TEXTUREGROUP_Effects` | TEXTUREGROUP_Effects | 1/4096/0; 128/256/1; 128/512/1; 256/1024/1; 256/1024/0 |
| 109 | `TEXTUREGROUP_EffectsNotFiltered` | TEXTUREGROUP_EffectsNotFiltered | 1/4096/0; 128/256/1; 128/256/1; 128/512/1; 256/1024/1; 256/1024/0 |
| 110 | `TEXTUREGROUP_Lightmap` | TEXTUREGROUP_Lightmap | 1/4096/0; 256/1024/0; 256/1024/1; 256/2048/0; 256/4096/1; 256/4096/0 |
| 111 | `TEXTUREGROUP_MobileFlattened` | TEXTUREGROUP_MobileFlattened | 1/4096/0; 1/256/0; 1/4096/0; 1/4096/0 |
| 112 | `TEXTUREGROUP_ProcBuilding_Face` | TEXTUREGROUP_ProcBuilding_Face | 1/1024/0; 1/256/0; 1/1024/0; 1/1024/0 |
| 113 | `TEXTUREGROUP_ProcBuilding_LightMap` | TEXTUREGROUP_ProcBuilding_LightMap | 1/256/0; 1/256/0; 1/256/0; 1/256/0 |
| 114 | `TEXTUREGROUP_Shadowmap` | TEXTUREGROUP_Shadowmap | 1/4096/0; 256/1024/0; 256/1024/1; 256/2048/0; 256/4096/1; 256/4096/0 |
| 115 | `TEXTUREGROUP_Skybox` | TEXTUREGROUP_Skybox | 1/4096/0; 256/1024/0; 256/1024/0; 512/2048/0; 256/2048/0; 256/4096/0 |
| 116 | `TEXTUREGROUP_Terrain_Heightmap` | TEXTUREGROUP_Terrain_Heightmap | 1/4096/0; 1/256/0; 1/4096/0; 1/4096/0 |
| 117 | `TEXTUREGROUP_Vehicle` | TEXTUREGROUP_Vehicle | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 256/2048/1 |
| 118 | `TEXTUREGROUP_VehicleNormalMap` | TEXTUREGROUP_VehicleNormalMap | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 256/2048/1; 256/2048/0 |
| 119 | `TEXTUREGROUP_VehicleSpecular` | TEXTUREGROUP_VehicleSpecular | 1/4096/0; 256/512/2; 256/512/2; 256/1024/2; 256/1024/1; 256/1024/0 |
| 120 | `TEXTUREGROUP_Weapon` | TEXTUREGROUP_Weapon | 1/4096/0; 256/512/2; 256/512/2; 256/1024/2; 256/1024/1; 256/1024/0 |
| 121 | `TEXTUREGROUP_WeaponNormalMap` | TEXTUREGROUP_WeaponNormalMap | 1/4096/0; 128/512/3; 128/512/3; 128/1024/3; 256/1024/1; 256/1024/0 |
| 122 | `TEXTUREGROUP_WeaponSpecular` | TEXTUREGROUP_WeaponSpecular | 1/4096/0; 128/512/3; 128/512/3; 128/1024/3; 256/1024/1; 256/1024/0 |
| 123 | `TEXTUREGROUP_World` | TEXTUREGROUP_World | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 64/2048/0; 64/4096/0 |
| 124 | `TEXTUREGROUP_WorldNormalMap` | TEXTUREGROUP_WorldNormalMap | 1/4096/0; 256/512/1; 256/512/1; 256/1024/1; 64/2048/0; 64/4096/0 |
| 125 | `TEXTUREGROUP_WorldSpecular` | TEXTUREGROUP_WorldSpecular | 1/4096/0; 256/512/2; 256/512/2; 256/1024/2; 64/1024/0; 64/2048/0 |

### Touch control customization

The separate Controls page supports 14 HUD elements: `MOVE`, `RUN`, `CROUCH`, `CAMERA`, `USE`, `JUMP`, `NIGHT`, `BATTERY`, `PAUSE`, `ZOOM IN`, `ZOOM OUT`, `LEAN LEFT`, `LEAN RIGHT`, `DOCUMENTS / NOTES`.

Each element can be dragged to a new position, resized (10–55% of the shorter preview dimension, subject to bounds and minimum pixel size), adjusted for opacity (15–100%), or shown/hidden. The launcher saves each element's layout and provides a separate reset-layout action. These HUD controls are not included in the 130 graphics/display count.

### Other launcher functions and configuration behavior

- Browse Game Folder, game-file readiness indicator, Play, Settings, Controls and the POPEYEPLAY YouTube shortcut.
- Save settings, discard unsaved changes, and return to the launcher.
- Settings are applied to the game's base, default, generated and player system-settings INI files, including desktop graphics buckets, with original INI backups and readback checks.
- INI readback is not proof that the running engine honors every setting. Runtime overrides, unsupported mobile-only keys, incompatible resolution modes and rendering-path limitations remain possible.
- For performance testing, start with a supported low resolution, low texture/shadow/effects presets and selective post-processing reductions. Avoid indiscriminately disabling lighting or render-target functionality; it can affect gameplay and visual correctness.
- Audio tuning is not counted as a launcher graphics option. Audio stuttering and FPS remain engineering priorities.

**Source reference:** [LauncherConfig.java](native-source/android/src/local/outlast/dev/LauncherConfig.java) (exact advanced names, values and presets), [MainActivity.java](native-source/android/src/local/outlast/dev/MainActivity.java) (settings UI, screen scaling and HUD editor).
