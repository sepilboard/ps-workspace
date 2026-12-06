import sys
from pathlib import Path
from typing import Final
import json
import argparse
from datetime import date

CONFIG_PATH: Final[Path] = Path(__file__).resolve().parent/"config.json"
ROOT: Final[Path] = Path(__file__).resolve().parents[2]
ARCHIVE_PATH: Final[Path] = ROOT/"archive"

with CONFIG_PATH.open("r", encoding="utf-8") as f:
    config = json.load(f)

platforms = tuple(config["platforms"])
target_extensions = set(config["target extensions"])
protected_folders = set(config["protected"]["folders"])
protected_files = set(config["protected"]["files"])

today = date.today()

parser = argparse.ArgumentParser()

parser.add_argument("platform", type=str)
parser.add_argument("-d", "--date", type=str, default=today.strftime("%Y%m%d"))
parser.add_argument("-c", "--contest", type=str, default=None)

args = parser.parse_args()
print(args.platform)
print(args.date)

if(not args.platform in platforms):
    print("No found platform")
    sys.exit()

save_fd_name = args.date + ("-" + args.contest if not args.contest is None else "")
save_folder = ARCHIVE_PATH / args.platform / save_fd_name
save_folder.mkdir(parents=True, exist_ok=True)

if(args.platform == "boj"):
    target_prfx = ("boj",)
elif(args.platform == "doj"):
    target_prfx = ("doj",)
elif(args.platform == "jungol"):
    target_prfx = ("jungol",)
elif(args.platform == "atcoder"):
    target_prfx = tuple("")
elif(args.platform == "codeforces"):
    target_prfx = tuple(chr(c) + "_" for c in range(ord('A'), ord('Z')+1))

for p in ROOT.iterdir():
    if p.is_dir() and p.name in protected_folders:
        continue
    if p.is_file() and p.name in protected_files:
        continue

    dst = save_folder / p.name
    if dst.exists():
        print(f"Skipped: {dst} already exists")
        continue
    
    if p.name.startswith(target_prfx) and p.suffix in target_extensions:
        res = p.replace(dst)
        print(f"replace: {p.name} to {res}")



