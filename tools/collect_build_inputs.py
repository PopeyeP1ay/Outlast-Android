#!/usr/bin/env python3
"""Collect missing native build inputs for review, not a standalone build.
Run on the maintainer's WSL PC. Never publishes or copies original game data,
guest translation units, binary libraries, signing keys or build objects.
"""
import hashlib
import json
import re
from pathlib import Path
from collections import Counter

E = Path("/mnt/e")
ROOT = E / "New folder (2)/OutlastAndroid"
VK = E / "OutlastNativeVulkan"
REPO = E / "Downloads/Outlast-Android-workflow"
OUT = E / "Downloads/Outlast-FullBuild-review"
STAGE = ROOT / "DXVK050"
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
SECRET = re.compile(r"-----BEGIN [A-Z ]*PRIVATE KEY-----|(?:ghp_|gho_|ghu_|ghs_|ghr_|github_pat_)[A-Za-z0-9_]{20,}|https?://[^\s/:]+:[^\s/@]+@|(?:--ks-pass|--key-pass|storePassword|keyPassword|pass:android)", re.I)
ALLOWED = {".h", ".hpp", ".hh", ".inl", ".c", ".cc", ".cpp", ".java", ".kt", ".gradle", ".cmake", ".py"}
EXCLUDE = re.compile(r"(?:^|/)(?:GameFilesGOG|GameFiles|Engine/Generated|generated|vendor|\.git|\.gradle|\.venv|node_modules|assets|res|objects)(?:/|$)|(?:^|/)tu_[0-9a-f]+\.(?:c|h)$", re.I)

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def read_source(p):
    if p.is_symlink() or not p.is_file() or p.stat().st_size > 2_000_000:
        return None
    try:
        text = p.read_text(encoding="utf-8-sig")
    except (OSError, UnicodeError):
        return None
    if "\x00" in text or SECRET.search(text):
        return None
    return text

def location(p):
    for base, label in ((ROOT, "OutlastAndroid"), (VK, "OutlastNativeVulkan")):
        try:
            return label + "/" + p.resolve().relative_to(base.resolve()).as_posix()
        except ValueError:
            pass
    return None

def main():
    if not (STAGE / "objects.rsp").is_file():
        raise SystemExit("STOP: DXVK050 objects.rsp not found")
    if not (REPO / "native-source/README.md").is_file():
        raise SystemExit("STOP: native-source checkout not found")
    if OUT.exists():
        raise SystemExit("STOP: review folder exists; rename it before running again")
    OUT.mkdir(parents=True)
    copied, unresolved, ambiguous, blocked = {}, {}, {}, []
    queue = []
    def add(p):
        loc = location(p)
        if not loc or EXCLUDE.search(loc) or p.suffix.lower() not in ALLOWED and p.name != "CMakeLists.txt":
            return
        if loc in copied:
            return
        txt = read_source(p)
        if txt is None:
            blocked.append(loc)
            return
        target = OUT / "sources" / loc
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(p.read_bytes())
        copied[loc] = {"sha256": sha(p), "bytes": p.stat().st_size}
        queue.append((p, txt))
        print("[REVIEW]", loc)
    # Search only known source directories. No full-drive traversal.
    names = ["File350", "Profile329", "Capture328", "Work327Input", "Mouse325",
             "Input324", "MessageWait319", "CRT318", "CRT317", "FirstLevel316",
             "XInput312", "WindowMapping311", "LocalMemory308"]
    dirs = [ROOT / "DXVK045", ROOT / "DXVK044", VK / "Build/DXVK024",
            VK / "Build/DXVK023", VK / "Build/DXVK014"]
    dirs += [ROOT / "Build/DevAPK" / ("Stage299-" + n) for n in names]
    dirs += [ROOT / "Tools", ROOT / "Tools/Impulse-FONV/recomp"]
    dirs += [ROOT / "Build" / ("Stage" + str(i)) for i in range(7, 18)]
    # Additional stage directories are candidates, not proof of active ownership.
    dirs += sorted((ROOT / "Build/DevAPK").glob("Stage299-*"))
    dirs = list(dict.fromkeys(d for d in dirs if d.is_dir()))
    inventory = json.loads((REPO / "native-source/source-inventory.json").read_text())
    for entry in inventory["files"]:
        origin = entry["origin"]
        for prefix, base in (("OutlastAndroid/", ROOT), ("OutlastNativeVulkan/", VK)):
            if origin.startswith(prefix):
                add(base / origin[len(prefix):])
    # Export the actual runtime header and generic recompilation helper, for review.
    for name in ("rt.h", "emit.py"):
        add(ROOT / "Tools/Impulse-FONV/recomp" / name)
    # Build configuration: only explicitly named files from the launcher and bridge trees.
    for d in (ROOT / "DXVK043-HUD", VK, VK / "Build/DXVK023"):
        for name in ("CMakeLists.txt", "build.gradle", "settings.gradle", "build.gradle.kts", "settings.gradle.kts"):
            add(d / name) if (d / name).is_file() else None
    # Recursively resolve quoted includes. Prefer the including file's own directory;
    # otherwise require all candidate copies to be byte-identical. Never guess.
    pos = 0
    while pos < len(queue):
        p, txt = queue[pos]
        pos += 1
        for inc in sorted(set(INCLUDE.findall(txt))):
            key = location(p) + ":" + inc
            local = p.parent / inc
            if local.is_file() and location(local):
                add(local)
                if location(local) not in copied:
                    unresolved[key] = "local candidate blocked"
                continue
            candidates = [d / inc for d in dirs if (d / inc).is_file() and location(d / inc)]
            candidates = list(dict.fromkeys(candidates))
            candidates = [c for c in candidates if not EXCLUDE.search(location(c))]
            if not candidates:
                unresolved[key] = "not located in known source directories"
                continue
            hashes = {sha(c) for c in candidates if not c.is_symlink()}
            if len(hashes) != 1:
                ambiguous[key] = [location(c) for c in candidates]
                continue
            c = next(c for c in candidates if not c.is_symlink())
            add(c)
            if location(c) not in copied:
                unresolved[key] = "candidate blocked"
    # Record normalized link input paths, not object contents.
    inputs = []
    for line in (STAGE / "objects.rsp").read_text().splitlines():
        s = line.strip().strip('"').replace("\\", "/")
        if not s:
            continue
        for prefix, label in (("E:/New folder (2)/OutlastAndroid/", "OutlastAndroid/"),
                              ("E:/OutlastNativeVulkan/", "OutlastNativeVulkan/")):
            if s.lower().startswith(prefix.lower()):
                inputs.append(label + s[len(prefix):])
                break
        else:
            inputs.append("external/" + Path(s).name)
    report = {"checkpoint": "DXVK050", "review_required": True, "sources": copied,
              "unresolved_includes": unresolved, "ambiguous_includes": ambiguous,
              "blocked": sorted(set(blocked)), "link_inputs": inputs,
              "link_input_groups": dict(Counter(str(Path(x).parent) for x in inputs))}
    (OUT / "build-inventory.json").write_text(json.dumps(report, indent=2) + "\n")
    (OUT / "README.md").write_text(
        "# DXVK050 additional source review\n\n"
        "This is a review collection, not an independently buildable engine. "
        "Verify source ownership, licenses, embedded game-derived material and actual "
        "compiler include order before publishing. Ambiguous headers are intentionally "
        "not selected. Binary objects, original game files and generated guest code "
        "are excluded. Link paths are a reconstruction inventory only.\n")
    print("[RESULT]", len(copied), "review files;", len(unresolved), "unresolved;",
          len(ambiguous), "ambiguous;", len(inputs), "link inputs")
    print("[OUTPUT]", OUT)
    print("No files uploaded. Inspect build-inventory.json and review the sources.")

if __name__ == "__main__":
    main()
