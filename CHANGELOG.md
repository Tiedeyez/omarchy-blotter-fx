# Changelog

## 1.0.1 — 2026-12-12

Marketplace review fixes. The generated Hyprland lua no longer grants `hyprctl` permission to load plugins: it declares `blotter-fx.so` in Hyprland's own config only while the plugin is on, so Hyprland loads and unloads it itself. `on`, `off` and `uninstall` now run one at a time under a lock; `on` checks the plugin is still enabled (before and after building) and switches off instead when it isn't; `off` no longer re-creates the lua after an uninstall; `uninstall` disables the plugin first so the shell can't switch it back on. A new build key (such as a Hyprland update) always compiles a fresh `.so` in its own folder, published only when the build succeeds.

## 1.0.0 — 2026-12-12

First release. A breathing, rolling blacklight glow under every window and a torn-off blotter grid inside each one (whole squares, dark backgrounds only, off for fullscreen), for the Blotter theme or every theme. Built on your machine as a small Hyprland plugin plus a Hyprland Lua file; rebuilt automatically after Hyprland updates. Settings: `theme`, `everyTheme`, `glow`, `grid`, `dim`.
