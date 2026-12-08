#!/usr/bin/env python3
"""Produce aggregate metrics from Outlast engine logs; no raw paths or device IDs."""
import argparse, collections, json, re, statistics
from pathlib import Path

def analyze(text):
    frames = [tuple(map(float, m)) for m in re.findall(r'PRESENT PASS frame=\d+ draws=\d+ frame_ms=([\d.]+) present_ms=([\d.]+) render_thread_cpu_ms=([\d.]+)', text)]
    frames = [f for f in frames if f[0] > 0]
    audio = re.findall(r'AUDIO047 .*?queue_ms=([\d.]+).*?shortages=(\d+) missing_frames=(\d+)', text)
    pcs = collections.Counter()
    for line in text.splitlines():
        if line.startswith('PC329 ') and ' pcs=' in line:
            pcs.update(x.lower() for x in line.split(' pcs=',1)[1].split() if re.fullmatch(r'[0-9a-fA-F]{8}',x))
    return {'frame_samples': len(frames),
            'median_sampled_fps': round(1000/statistics.median(f[0] for f in frames),2) if frames else None,
            'highest_sampled_fps': round(1000/min(f[0] for f in frames),2) if frames else None,
            'median_render_thread_cpu_ms': round(statistics.median(f[2] for f in frames),2) if frames else None,
            'median_present_ms': round(statistics.median(f[1] for f in frames),2) if frames else None,
            'texture_fallbacks': text.count('DXVK012 BC fallback'),
            'audio_reports': len(audio),
            'audio_reported_shortages': sum(int(a[1]) for a in audio),
            'audio_missing_frames': sum(int(a[2]) for a in audio),
            'median_audio_queue_ms': round(statistics.median(float(a[0]) for a in audio),2) if audio else None,
            'top_sampled_guest_pcs': pcs.most_common(20)}

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('log', type=Path)
    print(json.dumps(analyze(p.parse_args().log.read_text(errors='replace')),indent=2))
