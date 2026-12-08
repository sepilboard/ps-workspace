import json
import argparse
from pathlib import Path
from typing import Final
from datetime import date

CONFIG_PATH: Final[Path] = Path(__file__).resolve().parent / "config.json"
ROOT: Final[Path] = Path(__file__).resolve().parents[2]
ARCHIVE_PATH: Final[Path] = ROOT / "archive"


def main():
    with CONFIG_PATH.open("r", encoding="utf-8") as f:
        config = json.load(f)

    platforms = {
        name: tuple(prefixes)
        for name, prefixes in config["platforms"].items()
    }

    target_extensions = set(config["target extensions"])
    protected_files = set(config["protected"]["files"])

    parser = argparse.ArgumentParser()

    parser.add_argument("platform", choices=platforms)
    parser.add_argument("-d", "--date", default=date.today().strftime("%Y%m%d"))
    parser.add_argument("-c", "--contest")

    args = parser.parse_args()

    target_prfx = platforms[args.platform]

    save_fd_name = args.date
    if args.contest:
        save_fd_name += f"-{args.contest}"

    save_folder = ARCHIVE_PATH / args.platform / save_fd_name

    for p in ROOT.iterdir():
        if not p.is_file():
            continue

        if p.name in protected_files:
            continue

        if not p.name.startswith(target_prfx):
            continue

        if p.suffix not in target_extensions:
            continue

        dst = save_folder / p.name

        if dst.exists():
            print(f"Skipped: {dst} already exists")
            continue

        try:
            save_folder.mkdir(parents=True, exist_ok=True)
            p.rename(dst)
            print(f"Moved: {p.name} -> {dst.relative_to(ROOT)}")
        except OSError as e:
            print(f"Failed: {p.name}: {e}")


if __name__ == "__main__":
    main()