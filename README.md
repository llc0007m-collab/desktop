# Desktop Icon Overlay (DIO)

A minimal, GPU-accelerated desktop icon organizer for Windows 11.
Replaces the native desktop icons with a grouped overlay attached to `WorkerW`.

## Goals
- Cold start ≤ 300 ms
- Idle memory ≤ 25 MB
- Idle CPU ≤ 0.05%
- Single exe ≤ 2 MB (Release + LTO)

## Stack
- C++17, Win32, Direct2D + DirectWrite
- `ReadDirectoryChangesW` for event-driven updates
- No third-party runtime deps

## Build
```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Output: `build/Release/dio.exe`

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) and [`docs/MILESTONES.md`](docs/MILESTONES.md).
