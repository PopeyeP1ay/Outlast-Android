# Testing and evidence

Use a consistent save and route, same resolution, quality, audio and recording settings. Capture at least two minutes after warm-up; note device, Android version, GPU, build SHA-256, thermal conditions, menu/startup timing and gameplay symptoms. Report regressions as well as improvements.

## Collect a private engine log

Run on a computer with ADB. Replace the serial with your own device serial; do not publish it. The package is a debuggable development build.

```bash
adb devices
DEVICE='YOUR_DEVICE_SERIAL'
LOG=$(adb -s "$DEVICE" shell 'run-as local.outlast.dev sh -c "ls -t files/run-*.log | head -n 1"' | tr -d '\r')
adb -s "$DEVICE" shell "run-as local.outlast.dev cat '$LOG'" > private-run.txt
python3 tools/analyze_log.py private-run.txt > metrics.json
```

Start the game first. To collect from another APK, adjust the package ID. If `run-as` is unavailable, use the project's supported log collection method. Do not publish raw logs with usernames, paths, device IDs, credentials or account identifiers. Share the aggregate JSON and carefully reviewed relevant excerpts.

## Interpret metrics correctly

- FPS here is derived from individual sampled frame intervals, not the number of frames divided by the entire run duration.
- Render-thread CPU time is not GPU time. Present duration is not GPU execution time.
- Audio shortages are counters in reported intervals, not necessarily measured hardware xruns.
- PC sample counts indicate sampled execution frequency, not exclusive CPU duration or exact function ownership.
- Compare equal-duration scenes for texture fallback counts; raw counts from unequal runs are not directly comparable.

## Regression checklist

Main menu; continue/new game; movement and camera; camera zoom both directions; interaction; crouch/run/jump; lean Q/E; documents TAB; pause/resume; original audio effects; no missing textures; no fatal trap; save persistence; background/resume; shutdown. For startup tests record the launcher-to-menu duration and confirm the pre-menu logo only is skipped. For icon changes verify native library hashes are identical to the parent.
