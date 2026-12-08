# Build workflow — verified checkpoint DXVK050

This is a checkpoint continuation guide, not a clean-room build from an empty checkout. The local source tree, generated translation units, original owned game files, runtime and earlier build helpers are required. The initial public repository intentionally does not distribute those game-derived inputs.

## Environment

- Windows host with WSL; Android ARM64 API 24 target.
- Original recompilation compiler: Clang 21.0.0, revision `9f872551d3c681d06fd303b36f16ed5c274735eb`.
- Windows linking: Android NDK 27.0.12077973; Android build-tools 35.0.0; JDK 17.
- Python 3, Pillow (icon packaging), local Android SDK, ADB; apktool may be required for existing resource tables.
- Original GOG offline installation; no Steam client initialization required.

## Local layout (maintainer's E: drive)

```text
OutlastAndroid/
  GameFilesGOG/Outlast/       # private original PC files
  Engine/Generated/          # private generated guest sources
  Tools/Impulse-FONV/recomp/ # runtime header
  Build/Stage7/objects/      # original object baseline
  Build/DevAPK/              # prior build inputs, private signing key
  DXVK037/                   # native codecs
  DXVK043-HUD/               # mobile launcher / controls checkpoint
  DXVK047/                   # FAudio PCM queue checkpoint
  DXVK048/                   # verified explicit NEON groups
  DXVK049/                   # four optimized units
  DXVK050/                   # 23 more optimized units
  DXVK051/                   # icon packaging experiment
OutlastNativeVulkan/
  Build/DXVK/arm64/          # native DXVK library
  Build/NativeAudio/         # SDL3 build
  Outlast-DXVK017-MassRecovery.py # earlier build helpers
```

## Recompilation and verification

1. Identify expensive guest PC ranges from physical device `PC329` samples and map them to the active object owner in the link response file. Do not assume address ranges alone establish exact source ownership.
2. Use the original compiler and source/header combination to reproduce the old object with `-O1`.
3. Strip debug sections from both objects and require byte-identical baselines.
4. Compile the candidate with `-O2` (`--target=aarch64-linux-android24 -std=gnu11 -fPIC -fno-strict-aliasing -fwrapv`). Do not enable unsafe fast-math globally. Preserve explicit verified NEON sites.
5. Require identical external symbol inventories; skip candidates that fail. Record hashes and the compiler revision.
6. Substitute only approved active objects in the parent link response file. Link with the existing runtime, DXVK, SDL3, FAudio and codec inputs. Preserve the full 145,246 guest-entry inventory, dispatch table and dynamic exports.
7. Replace only `lib/arm64-v8a/liboutlast.so` in the parent APK for an engine-only build. Align and sign using the maintainer's local key. Verify certificate identity and unchanged payload hashes. Never publish the signing key.
8. Install an update on the physical test phone and compare the same save, scene, resolution and settings. Preserve previous checkpoints for rollback.

## Stage records

- DXVK048: explicit double-precision NEON operations in 54 groups, preserving fallback semantics; tested on the phone.
- DXVK049: four targeted units rebuilt at `-O2`, with 108 packed NEON arithmetic instructions retained in `tu_00222`; installed and logged on the phone.
- DXVK050: 24 additional candidates, 23 passed; `tu_000e2` skipped due to baseline mismatch. Signed APK installed successfully; post-install gameplay metrics not supplied yet.
- DXVK051: separate icon-only update, intended to preserve native libraries byte-for-byte. First attempt found no manifest-resolved icon; repaired script adds explicit resource and manifest references. Final packaging unverified.

Reference scripts in `../reference` are historical continuation recipes and still require the existing local tree, earlier scripts, exact toolchains and checkpoint receipts. They are not a standalone build system. The public copies replace embedded signing-password arguments with environment-variable references; those edited copies have not been run through the full native build.

## Signing configuration (reference scripts)

Set `OUTLAST_KS_PASS` and `OUTLAST_KEY_PASS` in the Windows environment privately before invoking the reference packaging scripts. They refer to the existing local signing key and alias, which must match the parent APK for updates. Do not add environment files, passwords, private keys or raw signing command logs to the repository. New independent builds may need their own signing lineage and cannot update the maintainer's existing APK with a different key.
