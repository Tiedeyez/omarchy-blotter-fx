import QtQuick
import Quickshell
import Quickshell.Io

// Blotter FX: a breathing blacklight glow under every window and a torn-off
// blotter grid inside each one, for the Blotter theme. The work is done by
// Hyprland itself (a generated lua file and a small compiled plugin); this
// service only runs bin/blotter-fx: "on" when it starts and whenever its
// shell.json entry changes, "off" when it stops (plugin disabled or shell
// restarting). It starts no other processes and touches no network. Runs
// never overlap: bin/blotter-fx takes a lock, and "on" re-reads whether the
// plugin is still enabled before (and after) it changes anything, so an "on"
// still in flight when this stops can't outlast the "off" or an uninstall.
Item {
  id: root

  property var shell: null

  readonly property string home: Quickshell.env("HOME") || ""
  readonly property string setup: decodeURIComponent(Qt.resolvedUrl("bin/blotter-fx").toString().replace(/^file:\/\//, ""))
  property string entry: ""

  function run(action) {
    if (action === "on") {
      if (onProc.running) { pending = true; return }
      onProc.running = true
    }
  }
  property bool pending: false

  Process {
    id: onProc
    command: ["bash", root.setup, "on"]
    onExited: if (root.pending) { root.pending = false; running = true }
  }

  // Re-apply only when this plugin's own entry in shell.json changes.
  FileView {
    path: root.home ? root.home + "/.config/omarchy/shell.json" : ""
    watchChanges: true
    printErrors: false
    onFileChanged: reload()
    onLoaded: {
      var t = text()
      if (!t || t.length > 4 * 1024 * 1024) return
      var c
      try { c = JSON.parse(t) } catch (e) { return }
      var mine = null
      if (c && Array.isArray(c.plugins))
        for (var i = 0; i < c.plugins.length && i < 512; i++)
          if (c.plugins[i] && c.plugins[i].id === "tiedeyez.blotterfx") { mine = c.plugins[i]; break }
      var s = JSON.stringify(mine || {})
      if (s !== root.entry) {
        var first = root.entry === ""
        root.entry = s
        if (!first) applyTimer.restart()
      }
    }
  }

  Timer {
    id: applyTimer
    interval: 600
    onTriggered: root.run("on")
  }

  Component.onCompleted: root.run("on")
  Component.onDestruction: Quickshell.execDetached(["bash", root.setup, "off"])
}
