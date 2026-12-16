# Changelog

## 1.1.1 — 2026-12-16

Renamed from Blotter FX to Blotter on the marketplace, now that it carries the wallpaper too. The plugin ID (`tiedeyez.blotterfx`), the repository and every command stay the same.

## 1.1.0 — 2026-12-16

The Blotter wallpaper now comes with the plugin. `theme/blotter/` is a lighter copy of the Blotter theme (about 9 MB): Blacklight's colours and styling, the animated wallpaper as a 1080p loop, and a 1080p still. Copy it into your themes folder with one line (see Install); the full theme with the 4K and ultrawide loops is still at Tiedeyez/omarchy-blotter-theme. Adds `preview.gif` for the marketplace card. No change to the glow or the grid.

## 1.0.2 — 2026-12-12

Marketplace review fix. `uninstall` now removes anything only after the Omarchy plugin is confirmed disabled in shell.json; if the disable command is missing or fails, or shell.json can't confirm it, it stops with nothing removed and exits non-zero. `on` now switches anything on only once shell.json confirms the plugin is enabled: no shell.json means not enabled, and an unreadable one (or no `jq`) leaves everything as it is.

## 1.0.1 — 2026-12-12

Marketplace review fixes. The generated Hyprland lua no longer grants `hyprctl` permission to load plugins: it declares `blotter-fx.so` in Hyprland's own config only while the plugin is on, so Hyprland loads and unloads it itself. `on`, `off` and `uninstall` now run one at a time under a lock; `on` checks the plugin is still enabled (before and after building) and switches off instead when it isn't; `off` no longer re-creates the lua after an uninstall; `uninstall` disables the plugin first so the shell can't switch it back on. A new build key (such as a Hyprland update) always compiles a fresh `.so` in its own folder, published only when the build succeeds.

## 1.0.0 — 2026-12-12

First release. A breathing, rolling blacklight glow under every window and a torn-off blotter grid inside each one (whole squares, dark backgrounds only, off for fullscreen), for the Blotter theme or every theme. Built on your machine as a small Hyprland plugin plus a Hyprland Lua file; rebuilt automatically after Hyprland updates. Settings: `theme`, `everyTheme`, `glow`, `grid`, `dim`.
