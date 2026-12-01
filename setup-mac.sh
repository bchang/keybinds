#!/bin/bash
set -euo pipefail

# Idempotent macOS setup for keybinds:
# - Symlinks ~/.config/karabiner as a directory (Karabiner overwrites file symlinks).
# - Symlinks the iTerm2 Dynamic Profile (mac/iterm2/keybinds.json).
# - Disables Mission Control Ctrl+Left/Right Spaces hotkeys (79-82) so iTerm2 receives them.

if [[ "$(uname -s)" != "Darwin" ]]; then
  echo "setup-mac.sh is only intended for macOS (Darwin)." >&2
  exit 1
fi

REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

link_path() {
  local src="$1"
  local dst="$2"
  mkdir -p "$(dirname "$dst")"
  if [[ -L "$dst" ]] && [[ "$(readlink "$dst")" == "$src" ]]; then
    echo "OK: $dst -> $src"
    return 0
  fi
  if [[ -e "$dst" || -L "$dst" ]]; then
    local backup="${dst}.bak.$(date +%Y%m%d%H%M%S)"
    echo "Backing up existing $dst -> $backup"
    mv "$dst" "$backup"
  fi
  ln -s "$src" "$dst"
  echo "Linked: $dst -> $src"
}

link_path "$REPO_DIR/mac/karabiner" "$HOME/.config/karabiner"
link_path "$REPO_DIR/mac/iterm2/keybinds.json" "$HOME/Library/Application Support/iTerm2/DynamicProfiles/keybinds.json"

PLIST="$HOME/Library/Preferences/com.apple.symbolichotkeys.plist"
PB="/usr/libexec/PlistBuddy"

if [[ ! -f "$PLIST" ]]; then
  defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict
fi
"$PB" -c "Print :AppleSymbolicHotKeys" "$PLIST" >/dev/null 2>&1 || \
  "$PB" -c "Add :AppleSymbolicHotKeys dict" "$PLIST"

disable_symbolic_hotkey() {
  local id="$1"
  local keycode="$2"
  if "$PB" -c "Set :AppleSymbolicHotKeys:${id}:enabled false" "$PLIST" >/dev/null 2>&1; then
    echo "Disabled AppleSymbolicHotKeys:$id"
    return 0
  fi
  "$PB" -c "Add :AppleSymbolicHotKeys:${id} dict" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:enabled bool false" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value dict" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value:type string standard" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value:parameters array" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value:parameters: integer 65535" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value:parameters: integer ${keycode}" "$PLIST"
  "$PB" -c "Add :AppleSymbolicHotKeys:${id}:value:parameters: integer 262144" "$PLIST"
  echo "Added disabled AppleSymbolicHotKeys:$id"
}

# 79/80: Move left a space; 81/82: Move right a space
disable_symbolic_hotkey 79 123
disable_symbolic_hotkey 80 123
disable_symbolic_hotkey 81 124
disable_symbolic_hotkey 82 124

killall -u "$USER" cfprefsd >/dev/null 2>&1 || true
/System/Library/PrivateFrameworks/SystemAdministration.framework/Resources/activateSettings -u
echo "Done. In iTerm2 -> Settings -> Profiles, set 'Keybinds' as Default if not already active."
