# Architecture

## Layering
```
+-------------------- App (WinMain) ---------------------+
|  App: owns Layout, DesktopWindow, Watcher              |
|                                                        |
|  +-- DesktopWindow (Win32 + Direct2D) -------------+   |
|  |   attaches to WorkerW, paints groups & icons    |   |
|  +--------------------------------------------------+   |
|                                                        |
|  +-- IconScanner  -----+  +-- RuleEngine ---------+   |
|  |  enumerate desktop  |  |  assign groupIds      |   |
|  +---------------------+  +-----------------------+   |
|                                                        |
|  +-- Watcher (ReadDirectoryChangesW) ----------------+  |
|  +-- Storage (layout.json in %APPDATA%\DIO) ---------+  |
+--------------------------------------------------------+
```

## WorkerW attach
`Progman` owns the desktop. Sending it message `0x052C` forces Windows to
spawn a second `WorkerW` behind `SHELLDLL_DefView`. We parent our overlay
window to that `WorkerW` so the overlay sits between the wallpaper and the
native icon layer.

To replace native icons entirely, the app toggles the `HideIcons` bit of
`SHELLSTATE` on start and restores it on exit.

## Rendering
- `ID2D1HwndRenderTarget` with software clear to transparent.
- Icon bitmaps cached via `IWICImagingFactory` keyed by a hash of target path
  + timestamp.
- Repaint is triggered only on user input or Watcher callback — no timer.

## Threading
- UI thread: message pump + Direct2D.
- Watcher thread: blocks on `ReadDirectoryChangesW`, posts `WM_APP+1` to UI.
- No other threads.

## Storage
`%APPDATA%\DesktopIconOverlay\layout.json` contains groups, rules, and
pinned icon positions. Loaded once at start, written on shutdown and on
explicit user action.
