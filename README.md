# keybinds

Unified cross-platform keyboard and terminal input configuration across ZSA Moonlander firmware, Karabiner-Elements, iTerm2, and macOS system shortcuts.

The design goal is **one consistent muscle memory** across Linux, Windows, and macOS for clipboard and word-level text editing without taking over window-manager modifier spaces (`Opt`/`Alt`, `Cmd`/`Super`, `MEH`, `Hyper`):

- `Caps Lock` behaves as `Ctrl` everywhere (Moonlander firmware + MacBook built-in keyboard via Karabiner).
- `Ctrl-C`, `Ctrl-X`, `Ctrl-V` (`Ctrl-Shift-V` preserves Shift) map to `Cmd-C/X/V` globally on macOS—including iTerm2—with `Ctrl-Shift-C` sending raw `Ctrl-C` (`SIGINT`).
- `Ctrl + Left/Right` (plus `Shift` for selection), `Ctrl + Backspace`, and `Ctrl + Delete` jump/delete by word in both macOS GUI apps (mapped to `Option + ...` via Karabiner) and iTerm2 (mapped to `Esc+b`, `Esc+f`, `0x1b 0x7f`, `Esc+d` via the `Keybinds` Dynamic Profile, with Mission Control / Spaces shortcuts moved to `Ctrl+Cmd+Up/Down/Left/Right`).
- `Cmd-P` maps to `Cmd-Space` (Spotlight / launcher, matching `Mod4+p` in i3; `Ctrl-P` stays untouched for shell/Vim/Cocoa history and completion).
- Other macOS `Cmd-*` shortcuts (`Cmd-T`, `Cmd-W`, `Cmd-L`, `Cmd-Q`, etc.) and window-manager modifiers (`Opt`, `Cmd`, `MEH`) remain untouched.

## Design Constraints & Open Options

- **One word-editing muscle memory:** `Ctrl + Left/Right/Backspace/Delete` (plus `Ctrl+Shift+Left/Right` for selection) must behave identically across macOS GUI apps, iTerm2, and Moonlander Layer 2 (`LCTL(...)`)—do not fall back to `Option + Arrow` in Mac apps.
- **No global `Ctrl → Cmd` modifier swap:** Keep selective `Ctrl-*` rules rather than remapping `left_control → left_command`. A blanket swap breaks `Ctrl-C/V` inside iTerm2, turns Moonlander Layer 2's `LCTL(Left/Right/Bspc/Del)` into whole-line `Cmd` jumps/deletes, hijacks `Ctrl+Tab` (App Switcher) and `Ctrl+Cmd+Q` (Quit), and collides with `caps_lock → left_control` in Karabiner Simple Modifications.
- **Keep window-manager modifiers untouched & scope narrow:** Never add `"optional": ["any"]` to Karabiner `control` rules (it would swallow `MEH` / `Ctrl+Shift+Alt` chords on Moonlander Layer 2). `Opt`/`Alt`, `Cmd`/`Super`, `MEH`, and `Hyper` remain free, and window-manager/shell/app dotfiles (AeroSpace, `i3`, `xmonad`, `.zshrc`, `alacritty.toml`) stay in the separate dotfiles repo.
- **Deferred (open later, not worth the complexity today):**
  - *Mac-specific Moonlander firmware layer:* Keeping one OS-agnostic layout (`Caps Lock` = `left_control`, Layer 2 = `LCTL(...)`) avoids per-host layer switching for little current gain.
  - *Extra browser/GUI `Ctrl-*` mappings (`Ctrl-W/F/Q/T/A/Z`, etc.):* Outside iTerm2, stick to native macOS `Cmd-*` bindings to keep Karabiner minimal.

## Layout

- `moonlander/` — ZSA Moonlander QMK source (`zsa_moonlander_bcsf-linux_source/`), Linux Rev A/B build script (`build_moonlander.sh`), Layer 2 SVG cheat sheet (`cheat_sheet.svg`), Windows Layer 2 HUD (`moonlander_hud.ps1`), and audio spectrum visualizer (`moonlander_audio_viz.py`).
- `mac/karabiner/` — Karabiner-Elements `karabiner.json` and `assets/complex_modifications/ctrl_shortcuts.json`.
- `mac/iterm2/keybinds.json` — iTerm2 Dynamic Profile (`Keybinds`).
- `setup-mac.sh` — Idempotent macOS setup script.

## macOS Setup

```bash
./setup-mac.sh
```

Then in iTerm2 → **Settings → Profiles**, select **`Keybinds`** and set it as your Default profile (`Other Actions → Set as Default`).

> **Note:** `~/.config/karabiner` is symlinked as a directory because Karabiner-Elements replaces a file-symlinked `karabiner.json` on GUI edits.

## Zsh / Bash Word Navigation Note (Optional)

In iTerm2 on macOS, the `Keybinds` profile translates `Ctrl+Left/Right` into `Esc+b` / `Esc+f`, which Zsh's default `emacs` keymap already handles with no `.zshrc` changes. In terminals that pass raw xterm sequences (`\e[1;5D` / `\e[1;5C`) such as Linux Alacritty or Windows Terminal, `bash` typically picks them up from `/etc/inputrc`, while `zsh` needs them in `~/.zshrc`:

```zsh
bindkey '^[[1;5D' backward-word
bindkey '^[[1;5C' forward-word
```
