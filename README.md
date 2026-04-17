# Desktop Icon Overlay (DIO)

A minimal, GPU-accelerated desktop icon organizer for Windows 11.
Replaces the native desktop icons with a grouped overlay attached to `WorkerW`.

## Features (MVP)
- Attaches a Direct2D overlay to `WorkerW`, between wallpaper and icon layer
- Hides native desktop icons on start, restores on exit
- Scans `%USERPROFILE%\Desktop` and `C:\Users\Public\Desktop`
- Built-in rule engine: auto-groups Browsers / Dev / Docs / Apps / Misc
- Drag icons between groups — dragged icons become `pinned` and stick there
- Double-click to launch
- `ReadDirectoryChangesW` updates the overlay as shortcuts appear / disappear
- Layout persisted to `%APPDATA%\DesktopIconOverlay\layout.json`

## Goals
- Cold start ≤ 300 ms
- Idle memory ≤ 25 MB
- Idle CPU ≤ 0.05%
- Single exe ≤ 2 MB (Release + LTO)

## Stack
- C++17, Win32, Direct2D + DirectWrite, WIC
- `ReadDirectoryChangesW` for event-driven updates
- `nlohmann/json` (FetchContent)

## Build
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```
Output: `build\Release\dio.exe`

## Run
Just launch `dio.exe`. Native desktop icons disappear, grouped overlay appears.
Exit the process to restore native icons.

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) and
[`docs/MILESTONES.md`](docs/MILESTONES.md).
