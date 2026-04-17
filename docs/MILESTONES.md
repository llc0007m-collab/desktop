# Milestones

| Week | Goal | Definition of Done |
|------|------|--------------------|
| 1 | Overlay window attached to WorkerW | Transparent full-screen child of WorkerW, diagnostic rectangle visible, clean shutdown |
| 2 | Scan desktop + icon bitmap cache | `IconScanner` returns all `.lnk`/`.url`, bitmaps cached in memory |
| 3 | Group rendering + drag-and-drop | Groups laid out, icons draggable across groups, `pinned` flag set |
| 4 | Rule engine + layout.json persistence | Rules auto-assign unpinned icons; layout round-trips via JSON |
| 5 | ReadDirectoryChangesW integration | New/removed shortcuts reflected without restart |
| 6 | Idle sleep, perf tuning, packaging | Meets perf budget, single exe ≤ 2 MB |

## Performance budget
- Cold start ≤ 300 ms
- Idle memory ≤ 25 MB
- Idle CPU ≤ 0.05%
- Drag FPS ≥ 60
