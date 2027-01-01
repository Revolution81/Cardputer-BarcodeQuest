#!/bin/bash
# Rebuild the ADV firmware and its zip. Needs arduino-cli with esp32 3.3.5 and the M5Stack
# libraries listed in BarcodeQuest-ADV/README.md. Usage: tests/firmware.sh CONFIG LIBRARIES
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
python3 art/sdcard.py
arduino-cli --config-file "$1" compile --libraries "$2" --output-dir "$out" \
  ${CTAGS:+--build-property runtime.tools.ctags.path=$CTAGS} -b esp32:esp32:m5stack_cardputer:PartitionScheme=huge_app BarcodeQuest-ADV/BarcodeQuestADV
cp "$out/BarcodeQuestADV.ino.bin" BarcodeQuest-ADV/ADV-U173-app.bin
head -c 4194304 "$out/BarcodeQuestADV.ino.merged.bin" > BarcodeQuest-ADV/ADV-U173-merged.bin
rm -f downloads/BarcodeQuest-ADV-U173.zip
zip -qr -X downloads/BarcodeQuest-ADV-U173.zip BarcodeQuest-ADV
for f in downloads/BarcodeQuest-ADV-U173.zip BarcodeQuest-ADV/ADV-U173-app.bin BarcodeQuest-ADV/ADV-U173-merged.bin; do
  h=$(sha256sum "$f" | cut -c1-64); sed -i "s#^[0-9a-f]*  $f#$h  $f#" SHA256SUMS
done
