#!/usr/bin/env bash
# Build (and optionally flash) the Moonlander layout on native Linux.
#
# Usage: ./build_moonlander.sh [--rev reva|revb] [--flash]
#
# Hardware revisions (they need different firmware; the wrong one gives a dark,
# unresponsive board). The running firmware reports these USB IDs:
#   Rev A (older board)  3297:1969
#   Rev B (newer board)  3297:1972
# If --rev is not given, the revision is detected from lsusb with the keyboard
# plugged in and running ZSA firmware. In bootloader mode (0483:df11) or when
# the board is dark, detection is impossible, so pass --rev explicitly.
set -euo pipefail
export PATH="$HOME/.local/bin:$PATH"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$SCRIPT_DIR/zsa_moonlander_bcsf-linux_source"
QMK_HOME="${QMK_HOME:-$HOME/qmk_firmware}"
KM="7qYNw"

REV=""
FLASH=0
while [[ $# -gt 0 ]]; do
  case "$1" in
    --rev) REV="${2:?--rev needs reva or revb}"; shift 2 ;;
    --flash) FLASH=1; shift ;;
    *) echo "Unknown argument: $1" >&2; exit 1 ;;
  esac
done

if [[ -z "$REV" ]]; then
  if lsusb -d 3297:1969 >/dev/null 2>&1 && lsusb -d 3297:1969 | grep -q .; then
    REV=reva
  elif lsusb -d 3297:1972 >/dev/null 2>&1 && lsusb -d 3297:1972 | grep -q .; then
    REV=revb
  else
    echo "Could not detect the revision (no 3297:1969 / 3297:1972 on USB)." >&2
    echo "Re-run with --rev reva or --rev revb." >&2
    exit 1
  fi
  echo "Detected $REV from USB ID"
fi
[[ "$REV" == "reva" || "$REV" == "revb" ]] || { echo "--rev must be reva or revb" >&2; exit 1; }

KB="zsa/moonlander/$REV"
KEYMAP_DIR="$QMK_HOME/keyboards/zsa/moonlander/keymaps/$KM"

if [[ ! -d "$QMK_HOME" ]]; then
  echo "qmk_firmware not found at $QMK_HOME. Set it up with:" >&2
  echo "  qmk setup zsa/qmk_firmware -b firmware25 -H $QMK_HOME -y" >&2
  exit 1
fi

mkdir -p "$KEYMAP_DIR"
cp "$SRC_DIR"/{config.h,keymap.c,rules.mk,keymap.json} "$KEYMAP_DIR/"

cd "$QMK_HOME"

echo "=== Compiling Moonlander $REV keymap $KM ==="
qmk compile -kb "$KB" -km "$KM"

cp -v ".build/zsa_moonlander_${REV}_$KM.bin" "$SCRIPT_DIR/zsa_moonlander_${REV}_$KM.bin"
echo "=== Build Complete ==="

if [[ $FLASH -eq 1 ]]; then
  echo "=== Put the keyboard in bootloader mode (reset pin on the back), then flashing $REV ==="
  qmk flash -kb "$KB" -km "$KM"
fi
