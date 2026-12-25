#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
OUT="$ROOT/build"
REUSE=0
BANNER=0
for arg in "$@"; do
  case "$arg" in
    --reuse-assets) REUSE=1 ;;
    --banner) BANNER=1 ;;
    *) echo "Unknown option: $arg" >&2; exit 2 ;;
  esac
done
mkdir -p "$OUT"
cd "$OUT"
if [[ "$REUSE" == 0 || ! -s frames.ndjson || ! -s offsets.h || ! -s moods.h || ! -s meta.json ]]; then
  node "$ROOT/tools/moods.mjs"
  node "$ROOT/tools/bake.mjs"
  python3 "$ROOT/tools/raster.py"
fi
python3 "$ROOT/tools/icon.py"
python3 "$ROOT/tools/departure_assets.py"
python3 "$ROOT/tools/vector_assets.py"
python3 "$ROOT/tools/plush_assets.py"
COMMON=(-I"$ROOT/src" -I"$OUT" -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os)
gcc -DTEST "${COMMON[@]}" "$ROOT/src/desk.c" -o test_desk
./test_desk
for name in countdown departure_placement menu lunch instance quiet stretch tray about mood; do
  gcc "${COMMON[@]}" "$ROOT/tests/${name}_check.c" -o "test_${name}"
  "./test_${name}"
done
for name in plush plush_edge plush_source eye_white elastic life perf; do
  gcc "${COMMON[@]}" "$ROOT/tests/${name}_check.c" "$ROOT/tests/atlas_linux.s" -o "test_${name}"
  if [[ "$name" == plush_edge ]]; then "./test_${name}" plush-edge.raw; else "./test_${name}"; fi
done
gcc -I"$OUT" -c "$ROOT/src/desk.c" -o desk.o -Os -mabi=ms -mno-red-zone -fshort-wchar -fpie -fvisibility=hidden -fno-stack-protector -fno-asynchronous-unwind-tables -ffreestanding -fno-builtin -fno-ident
python3 "$ROOT/tools/link_pet.py"
cp BloubPet.exe "$ROOT/BloubPet.exe"
file "$ROOT/BloubPet.exe"
if [[ "$BANNER" == 1 ]]; then
  gcc "${COMMON[@]}" "$ROOT/tests/banner_preview.c" "$ROOT/tests/atlas_linux.s" -o banner_preview
  ./banner_preview
  python3 "$ROOT/tools/banner.py"
fi
