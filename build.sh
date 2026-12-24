#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ "${1:-}" != "--reuse-assets" ]]; then
  node moods.mjs
  node bake.mjs
  python3 raster.py
fi
python3 icon.py
python3 departure_assets.py
python3 vector_assets.py
python3 plush_assets.py
gcc -DTEST -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os desk.c -o test_desk
./test_desk
gcc -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os countdown_check.c -o test_countdown
./test_countdown
gcc -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os departure_placement_check.c -o test_departure_placement
./test_departure_placement
gcc -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os plush_check.c atlas_linux.s -o test_plush
./test_plush
gcc -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os plush_edge_check.c atlas_linux.s -o test_plush_edge
./test_plush_edge
gcc -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -Os menu_check.c -o test_menu
./test_menu
gcc -c desk.c -o desk.o -Os -mabi=ms -mno-red-zone -fshort-wchar -fpie -fvisibility=hidden -fno-stack-protector -fno-asynchronous-unwind-tables -ffreestanding -fno-builtin -fno-ident
python3 link_pet.py
file BloubPet.exe
