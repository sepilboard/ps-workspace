from pathlib import Path
from typing import Final
import json

CONFIG_PATH: Final[Path] = Path(__file__).resolve().parent / "config.json"
ROOT: Final[Path] = Path(__file__).resolve().parents[2]

with CONFIG_PATH.open("r", encoding="utf-8") as f:
    config = json.load(f)

target_prefixes = tuple(config["target prefixes"])
target_extensions = set(config["target extensions"])
protected_folders = set(config["protected"]["folders"])
protected_files = set(config["protected"]["files"])

for p in ROOT.iterdir():
    if p.is_dir() and p.name in protected_folders:
        continue
    if p.is_file() and p.name in protected_files:
        continue

    if p.name.startswith(target_prefixes) and p.suffix in target_extensions:
        p.unlink()
        print(f"Removed: {p.name}")