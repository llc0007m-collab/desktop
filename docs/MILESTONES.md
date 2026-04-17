# Milestones

| Week | Goal | Status |
|------|------|--------|
| 1 | Overlay window attached to WorkerW | ✅ shipped |
| 2 | Scan desktop + icon bitmap cache | ✅ shipped |
| 3 | Group rendering + drag-and-drop | ✅ shipped |
| 4 | Rule engine + layout.json persistence | ✅ shipped |
| 5 | ReadDirectoryChangesW integration | ✅ shipped |
| 6 | Hide native icons, perf tuning, packaging | ✅ shipped |

## Performance budget
- Cold start ≤ 300 ms
- Idle memory ≤ 25 MB
- Idle CPU ≤ 0.05%
- Drag FPS ≥ 60

## Post-MVP backlog
- True alpha-blended panels over wallpaper (WS_EX_LAYERED top-level with UpdateLayeredWindow)
- Context menu (rename groups, toggle collapse, delete rule)
- Search box via global hotkey
- Multi-monitor per-monitor overlays
- Icon label rendering under each cell
- Background thread for icon extraction to keep first paint snappy
