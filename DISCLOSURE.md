# Disclosure: what Blotter FX does on your machine

**What it is and what runs it.** Three parts. A shell plugin (`Service.qml`) that runs inside Omarchy's shell; a setup script (`bin/blotter-fx`) it runs; and a Hyprland plugin (`src/`, C++) that the script compiles and loads **into Hyprland itself**. Omarchy plugins are not sandboxed, and a Hyprland plugin runs inside the compositor with full access to it: a bug in it can crash Hyprland and close every window. That is the uncomfortable line. The C++ is about 250 lines; read it before you enable this if that matters to you.

**What it needs.** Omarchy on Hyprland 0.57 or later with Lua config; `g++`, `make`, `pkg-config` and Hyprland's headers to build the grid (`jq` to read its settings).

**What it writes.**

| Path | When |
|---|---|
| `~/.config/hypr/blotter-fx.lua` | on enable, and when its settings change; on disable it is rewritten with everything off |
| `~/.config/hypr/hyprland.lua` | on first enable: two lines appended (a comment and `pcall(require, "hypr.blotter-fx")`); a copy of the original is kept once as `hyprland.lua.blotter-fx.bak` |
| `~/.cache/tiedeyez-blotterfx/` | the compiled `blotter-fx.so`, its build log, and a build key |

`blotter-fx uninstall` disables the Omarchy plugin and waits until shell.json confirms it, then removes all three (the require lines, the lua, the cache folder). If the plugin can't be disabled, or shell.json can't confirm it, uninstall stops with nothing removed and says to run `omarchy plugin disable tiedeyez.blotterfx` first. A lock file, `$XDG_RUNTIME_DIR/tiedeyez-blotterfx.lock`, keeps runs one at a time.

**The bundled theme.** `theme/blotter/` is a copy of the Blotter theme: colour and style files, a 1080p wallpaper video, a still image and a preview. It contains no code and the plugin never touches it; nothing happens to it unless you copy it into `~/.config/omarchy/themes/` yourself (the Install line does). Once it is your theme, Omarchy's own background player decodes the video while the desktop is visible, which costs some power on a laptop on battery; pick the still with `omarchy theme bg next` if you'd rather not. Colours and styling: Blacklight by OldJobobo (MIT); wallpaper: Tiedeyez (MIT). See `theme/blotter/CREDITS.md`.

**What it reads.** Its own entry in `~/.config/omarchy/shell.json` (ignored over 4 MB); `~/.local/state/omarchy/current/theme.name`; its own source files; Hyprland's version. Nothing else: not your windows' contents, titles or clipboard. The grid's lighten-only blend is done by the GPU while drawing; the plugin never reads window pixels.

**Processes.** The shell runs `bash bin/blotter-fx on` when the plugin starts and when its settings change, and `off` when it stops, one run at a time; `on` switches anything on only once shell.json confirms the plugin is enabled; when it is no longer enabled `on` switches off instead, and when shell.json can't be read (or `jq` is missing) `on` changes nothing. The script runs `make`/`g++` (only when the plugin or Hyprland changed, into a fresh folder each time), `hyprctl plugin unload`, `hyprctl reload`, `jq`, and `notify-send` if the build fails. The generated lua declares `blotter-fx.so`, that one path, in Hyprland's own config, so Hyprland loads it and unloads it on the first reload after it is switched off; it grants no program permission to load plugins. Inside Hyprland, a Lua timer updates the window-shadow colour about 12 times a second while the glow is on.

**Network.** None. No telemetry, analytics or update checks. No sudo.

**What it does not do.** It does not change your theme, bar, keybindings or any other Hyprland setting beyond window shadow and inactive-window dim (only while it is on), and it does not touch anything outside the paths above.

**Check it yourself.**

```bash
grep -rnE 'curl |wget |https?://|socket|sudo |pacman' Service.qml bin src blotter-fx.lua.in   # no matches: no network, no sudo
hyprctl plugin list                                                                      # "blotter-fx by Tiedeyez" while on
tail -n 3 ~/.config/hypr/hyprland.lua                                                    # the one require line
```

**Maintainer and licence.** Tiedeyez. MIT.
