#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cmp BarcodeQuest-ADV/BarcodeQuestADV/engine.h BarcodeQuest-Zero/engine/engine.h
cmp BarcodeQuest-ADV/BarcodeQuestADV/combat.h BarcodeQuest-Zero/engine/combat.h
cmp BarcodeQuest-ADV/BarcodeQuestADV/foodfx.h BarcodeQuest-Zero/engine/foodfx.h
cmp BarcodeQuest-ADV/BarcodeQuestADV/worldfx.h BarcodeQuest-Zero/engine/worldfx.h
for target in adv zero; do
  flags=(-IBarcodeQuest-ADV/BarcodeQuestADV)
  if [ "$target" = zero ]; then flags=(-DZERO -IBarcodeQuest-Zero/engine); fi
  for suite in tests compare duel combat themes worlds progression league extras; do
    g++ -std=c++17 -O2 "${flags[@]}" tests/$suite.cpp -o "$work/test"
    (cd "$work" && ./test)
  done
done
gzip -dc BarcodeQuest-Zero/fusions.gz > "$work/extra.raw"
for mode in zero flash card; do
 flags=(-IBarcodeQuest-ADV/BarcodeQuestADV)
 data="$work/extra.raw"
 if [ "$mode" = zero ]; then flags=(-DZERO -IBarcodeQuest-Zero/engine); fi
 if [ "$mode" = card ]; then flags+=(-DBQ_SD); data="$PWD/BarcodeQuest-ADV/sdcard/bq/art.bin"; fi
 g++ -std=c++17 -O2 "${flags[@]}" tests/artwork.cpp -o "$work/visual"
 (cd "$work" && ./visual "$data")
done
g++ -std=c++17 -O2 -IBarcodeQuest-ADV/BarcodeQuestADV tests/sdtest.cpp -o "$work/flash"
g++ -std=c++17 -O2 -DBQ_SD -IBarcodeQuest-ADV/BarcodeQuestADV tests/sdtest.cpp -o "$work/card"
[ "$("$work/flash" "$work/extra.raw")" = "$("$work/card" BarcodeQuest-ADV/sdcard/bq/art.bin)" ]
"$work/card" >/dev/null
echo "ADV microSD art matches, and the game runs without a card"
python3 BarcodeQuest-Zero/game.py --test
python3 tests/qrtest.py
python3 tests/linear.py
python3 tests/zerotest.py
python3 tests/wiretest.py
sha256sum -c SHA256SUMS
python3 tests/foodtest.py
