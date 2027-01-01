#!/usr/bin/env bash
# One command from a fresh clone to a checked build. Linux x86_64 or WSL.
#   bash start.sh <Crazy Taxi 1 US>      a 1ST_READ.BIN or a disc .gdi
set -euo pipefail
cd "$(dirname "$0")"
[ $# -eq 1 ] || { echo "usage: bash start.sh <Crazy Taxi 1 US>   (1ST_READ.BIN or disc .gdi)"; exit 1; }
W="${SHCWORK:-$HOME/shcmatch-work}"
T="$(mktemp)"
case "$1" in
  *.gdi|*.GDI) python3 ct1-us/tools/gdi_read.py "$1" 1ST_READ.BIN "$T";;
  *) cp "$1" "$T";;
esac
if [ "$(sha256sum "$T" | cut -d' ' -f1)" != 67daaabc743ad6da0515cc25363eaf5e6624fba9353cda4dabfe2ee5c610c044 ]; then
  rm "$T"; echo "[ERROR] $1 is not the US release of Crazy Taxi 1 (v1.004)"; exit 1
fi
mv "$T" ct1-us/1ST_READ.BIN; echo "$1 is the right file"
echo "== compiler (public decomp.me archive) and wibo"
bash tools/check/fetch.sh
cat > ct1-us/.env <<EOF
SDK_PATH="$W/hyb/shc-v5.1r03"
SDK_R13_PATH="$W/sdk/shc-v5.1r13"
SDK_R11_PATH="$W/sdk/shc-v5.1r11"
SDK_R08_PATH="$W/sdk/shc-v5.1r08"
SDK_R01_PATH="$W/hyb/shc-v5.1r01"
SDK_R32_PATH="$W/sdk/shc-v5.0r32"
SDK_R28_PATH="$W/sdk/shc-v5.0r28"
DC_NATIVE=1
DC_WIBO="$W"
EOF
echo "== split Sega's code into asm/ on your machine, then build"
( cd ct1-us && python3 tools/1-2-baseline/split_asm.py 1ST_READ.BIN "$(cat BASE)" functions.txt . && bash build.sh )
python3 tools/check/exact_count.py ct1-us
