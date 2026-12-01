# keybinds

Unified cross-platform keyboard and terminal input configuration across ZSA Moonlander firmware, Karabiner-Elements, iTerm2, and macOS system shortcuts.

The design goal is **one consistent muscle memory** across Linux, Windows, and macOS for clipboard and word-level text editing without taking over window-manager modifier spaces (`Opt`/`Alt`, `Cmd`/`Super`, `MEH`, `Hyper`):

- `Caps Lock` behaves as `Ctrl` everywhere (Moonlander firmware + MacBook built-in keyboard via Karabiner).
- `Ctrl-C`, `Ctrl-X`, `Ctrl-V` (`Ctrl-Shift-V` preserves Shift) map to `Cmd-C/X/V` globally on macOS—including iTerm2—with `Ctrl-Shift-C` sending raw `Ctrl-C` (`SIGINT`).
- `Ctrl + Left/Right` (plus `Shift` for selection), `Ctrl + Backspace`, and `Ctrl + Delete` jump/delete by word in both macOS GUI apps (mapped to `Option + ...` via Karabiner) and iTerm2 (mapped to `Esc+b`, `Esc+f`, `0x1b 0x7f`, `Esc+d` via the `Keybinds` Dynamic Profile, with Mission Control Spaces `^←`/`^→` disabled).
- Other macOS `Cmd-*` shortcuts (`Cmd-T`, `Cmd-W`, `Cmd-L`, `Cmd-Q`, etc.) and window-manager modifiers (`Opt`, `Cmd`, `MEH`) remain untouched.

## Layout

- `moonlander/` — ZSA Moonlander QMK source (`zsa_moonlander_bcsf-linux_source/`), Linux Rev A/B build script (`build_moonlander.sh`), Layer 2 SVG cheat sheet (`cheat_sheet.svg`), Windows Layer 2 HUD (`moonlander_hud.ps1`), and audio spectrum visualizer (`moonlander_audio_viz.py`).
- `mac/karabiner/` — Karabiner-Elements `karabiner.json` and `assets/complex_modifications/ctrl_shortcuts.json`.
- `mac/iterm2/keybinds.json` — iTerm2 Dynamic Profile (`Keybinds`, inheriting from `Default`).
- `setup-mac.sh` — Idempotent macOS setup script.

## macOS Setup

```bash
./setup-mac.sh
```

Then in iTerm2 → **Settings → Profiles**, select **`Keybinds`** and set it as your Default profile (`Other Actions → Set as Default`).

> **Note:** `~/.config/karabiner` is symlinked as a directory because Karabiner-Elements replaces a file-symlinked `karabiner.json` on GUI edits.

## Zsh / Bash Word Navigation Note (Optional)

If your remote or Linux shell does not bind `Ctrl+Left/Right` (`\e[1;5D` / `\e[1;5C`) by default, add to `~/.zshrc`:

```zsh
bindkey '^[[1;5D' backward-word
bindkey '^[[1;5C' forward-word
```
