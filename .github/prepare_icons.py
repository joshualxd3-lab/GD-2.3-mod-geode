#!/usr/bin/env python3
"""Restore Neon Orbit's More Icons PNG files from the compact asset archive."""
from __future__ import annotations

import base64
import io
import zipfile
from pathlib import Path

ARCHIVE_B64 = Path(__file__).with_name("neonorbit-assets.zip.b64")
DEST = Path("resources/icons/icon")
ICON_NAMES = ("astra", "circuit", "crystal", "volt", "orbit", "mecha")


def main() -> None:
    encoded = ARCHIVE_B64.read_text(encoding="ascii").strip()
    raw = base64.b64decode(encoded, validate=True)

    with zipfile.ZipFile(io.BytesIO(raw)) as archive:
        for name in ICON_NAMES:
            icon_dir = DEST / name
            icon_dir.mkdir(parents=True, exist_ok=True)
            pieces = {
                f"{name}_001.png": "shared/primary.png",
                f"{name}_glow_001.png": "shared/glow.png",
                f"{name}_2_001.png": f"icons/{name}/2_001.png",
                f"{name}_extra_001.png": f"icons/{name}/extra_001.png",
            }
            for filename, member in pieces.items():
                try:
                    data = archive.read(member)
                except KeyError:
                    if filename.endswith("_extra_001.png"):
                        continue
                    raise RuntimeError(f"Missing required icon part: {member}")
                (icon_dir / filename).write_bytes(data)

    pngs = list(DEST.glob("*/*.png"))
    if len(pngs) < 18:
        raise RuntimeError(f"Expected at least 18 icon PNGs, restored {len(pngs)}")
    print(f"Restored {len(pngs)} PNG files for {len(ICON_NAMES)} custom cubes.")


if __name__ == "__main__":
    main()
