# Blotter FX

The companion to the [Blotter](https://github.com/Tiedeyez/omarchy-blotter-theme) theme for [Omarchy](https://omarchy.org). Every window becomes a scrap torn off the blotter sheet, lit from underneath by the blacklight.

![Blotter FX](preview.png)

- **Blacklight glow.** A violet glow spills evenly out from under every window. It breathes on an 8-second cycle, the focused window and the rest breathe half a breath apart so the light rolls between them, and the hue drifts violet, orchid, blue-violet. Unfocused windows sit a touch darker.
- **Torn-off grid.** Each window carries its own faint grid of dashed perforations, whole squares only: the square size stretches a little per window so the grid starts and ends on the window's edges. The lines only show where the window is darker than them, so terminal and app backgrounds get the paper and text and images stay clean. Fullscreen windows are left alone.

It runs only while the Blotter theme is active, unless you say otherwise.

## Install

```bash
omarchy plugin add https://github.com/Tiedeyez/omarchy-blotter-fx --enable
[ -d ~/.config/omarchy/themes/blotter ] || cp -r ~/.config/omarchy/plugins/tiedeyez.blotterfx/theme/blotter ~/.config/omarchy/themes/
omarchy theme set blotter
```

The plugin carries a lighter copy of the Blotter theme in `theme/blotter/` (about 9 MB): the same colours and styling, the animated wallpaper as a 1080p loop, and a 1080p still. The second line copies it into your themes folder unless you already have a `blotter` theme. For the full theme instead (a 4K loop, an ultrawide 3440x1440 loop with the torn corners laid out for 21:9, and a 4K still), install it from its own repo and skip the copy:

```bash
omarchy theme install https://github.com/Tiedeyez/omarchy-blotter-theme
```

The first enable builds the grid on your machine, about 10 seconds. It needs `g++`, `make` and `pkg-config` (Omarchy's `base-devel`) and Hyprland's headers, which the Omarchy `hyprland` package ships. No sudo. If the build can't run, you get a notification and the glow still works.

`omarchy plugin disable tiedeyez.blotterfx` switches both off. If you copied the bundled theme, `rm -r ~/.config/omarchy/themes/blotter` removes it (switch to another theme first). To remove every trace, run `bash ~/.config/omarchy/plugins/tiedeyez.blotterfx/bin/blotter-fx uninstall` (it disables the plugin first, and removes nothing if it can't) before `omarchy plugin remove tiedeyez.blotterfx`.

After a Hyprland update the grid is rebuilt automatically the next time the shell starts.

## Settings

Optional, in the plugin's entry in `~/.config/omarchy/shell.json`; changes apply within a second:

```json
{ "id": "tiedeyez.blotterfx", "everyTheme": true, "grid": false, "dim": 0.05 }
```

| Key | Default | What |
|---|---|---|
| `theme` | `"blotter"` | the theme it runs on |
| `everyTheme` | `false` | run on every theme |
| `glow` | `true` | the breathing glow |
| `grid` | `true` | the torn-off grid |
| `dim` | `0.08` | how much darker unfocused windows sit, 0 to 1 |

The grid's own Hyprland options, if you want to tune them in Lua: `plugin.blotterfx.pitch` (square size, default 64) and `plugin.blotterfx.ink` (line colour).

## How it works

The same way the marketplace's Border FX and hyprtitles do it. The Omarchy service runs `bin/blotter-fx`, which compiles `src/` into a small Hyprland plugin in your cache, writes `~/.config/hypr/blotter-fx.lua`, and adds one line to `~/.config/hypr/hyprland.lua` that loads it. The glow is Hyprland's own window shadow, animated by a Hyprland Lua timer; the grid is a window decoration that draws one repeated tile per window with a lighten-only blend.

What it touches on your machine: [DISCLOSURE.md](DISCLOSURE.md).

## Licence

MIT. See [LICENSE](LICENSE).
