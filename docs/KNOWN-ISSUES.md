# Known issues / help wanted

## 1. Gameplay audio stutters

Original audio plays, but the gameplay mix is not consistently clean. DXVK047 introduced a dedicated PCM producer and queue rather than mixing synchronously in the device callback. DXVK049 had a median output queue of 74.63 ms and ten reported playback shortages across 181 one-second reports. Guest source voice queue observations can still be empty frequently. Empty-source observations are not necessarily hardware underruns.

Investigate the producer workload, guest mixing/decoding, lock contention and source buffer ownership. Hot PCs include `010FA616`, `010FB04E`, `010FDAD1`, `01116B13`, `0111718C`, `01117924`, `01103754`. `tu_0021f` was the highest sampled range targeted in DXVK050. Profile after DXVK050 before further compiler changes. Do not substitute DSP algorithms without equivalence tests; CMSIS-DSP is not integrated. Preserve six-channel effects and original sound behavior.

## 2. FPS and CPU cost

Target 30 FPS (33.33 ms/frame). DXVK049 median sampled render CPU time was 48.43 ms; substantial work remains even before other frame costs. Profile main/render/audio threads separately; avoid assuming all CPU time is GPU wait. Keep scene, quality, resolution and audio settings fixed for comparison. Reduce repetitive debug logging without removing fatal traps and performance counters. Avoid changes to original gameplay or unsafe global compiler flags.

## 3. DXT1/DXT5 texture fallback

Repeated `D3D9: Cannot create texture` for compressed textures, then `DXVK012 BC fallback ... -> A8R8G8B8` on the Mali device. DXVK049 capture recorded 559 fallbacks. Inspect format capabilities, pool, dimensions, mip counts and creation HRESULT. Cache only proven permanently unsupported descriptors/capabilities, not transient memory failures. Verify texture decoding, alpha, sRGB, cubemaps, mip levels, memory and visuals. Do not claim that fallback avoidance alone will achieve 30 FPS.

## 4. Startup logo audio / slow menu loading

Only the logo BEFORE the main menu is in scope. Do not skip the car-driving sequence or story scenes. Command line already contains `-nostartupmovies`. Bink open returns unavailable, but startup logs show successful opens of `WwiseDefaultBank_Intro_Logo.bnk`. The logo sound may be driven by a separate Wwise event. Identify and bypass that precise startup event and its wait/transition condition; avoid muting all audio or deleting banks. `LoadingScreen.bik` is a distinct asset. Profile startup asset loading and file probes separately.

## 5. Launcher settings and resolutions

Some quality settings appeared not to apply in-game; low resolutions have had crashes. Verify the actual runtime configuration and render dimensions, not just launcher widgets. Keep touch coordinates aligned. 640x480 appeared in the startup command line capture collected before the DXVK050 build; broader resolution and device coverage remains incomplete.

## 6. Compatibility / regression testing

Only physical Honor testing is the current target. Additional Android devices and GPU families are welcome for contributor testing, but performance on other devices must not be advertised without evidence. Keep DXVK050 available for rollback. Icon packaging DXVK051 is separate and unverified in the supplied record.
