# DXVK050 reproducible build status

The maintainer's additional local source collection was inspected on 2026-12-08. It contains 38 source/tool files whose SHA-256 hashes match the collection inventory. The inventory lists 1,301 link response entries across 79 directory groups. It reports 86 unresolved quoted includes and five ambiguous include selections. These are preliminary source-discovery results, not a successful compilation.

The collection includes the P-code-to-C emitter (`emit.py`) and shared generated-code runtime header (`rt.h`), as well as additional native compatibility headers. Several files duplicate the previously published native snapshots. The emitter requires a P-code JSONL input generated from the original executable; the matching extraction script and complete recovery inputs have not yet been supplied.

## Remaining work

- Recover the actual include search order from the DXVK045 runtime compiler invocation, rather than selecting headers by newest timestamp.
- Locate the matching `DumpPcode.java` extractor and document the exact Ghidra version and input executable hash.
- Reconstruct all active object owners from DXVK050's link response and earlier recovery checkpoints.
- Document upstream dependencies, pinned revisions, local patches, and licenses.
- Provide a clean build using a contributor's legally obtained original game files and their own APK signing key.
- Verify the resulting native library and physical device gameplay; the existing public Python checks do not establish native build success.

Do not publish original PC assets, proprietary generated guest code, signing keys, credentials, or third-party material without appropriate redistribution rights. The additional source archive is a maintainer-local review collection until its files are committed separately.
