# ZStudio

A **100% pure-Blood**, zero-external-binary, deterministic creative studio engine for both **AI agents** and **humans** — unifying 2D graphics, SVG/Lottie animation, kinetic typography, watertight 3D/CAD modeling, audio/beat-sync, and video export in a single engine.

## Standalone Pure-Blood Community Packages (`caps: []`)

Every foundational package under `pkg/` declares `caps: []` (zero host I/O, zero C FFI, zero `dbg()`) and can be installed independently in any Blood `0.0.24` project:

| Package | Install Path | Description |
|---|---|---|
| `zlayout` | `--path pkg/zlayout` | Flexbox & CSS Grid layout engine with overflow tracking |
| `zfont` | `--path pkg/zfont` | TrueType (`glyf`/`loca`) parser, outlines, `split_text`, fallback font, AA/SDF/MSDF |
| `zmedia` | `--path pkg/zmedia` | PNG, APNG, GIF89a, Linear EXR, WAV, FLAC, FFV1, JPEG, ISOBMFF MJPEG-MP4, FFT beat detection, BS.1770-4 loudness |
| `zvector` | `--path pkg/zvector` | 2D analytical AA rasterizer, blend modes, masks, SVG draw/morph/motion-path, SVG & Lottie I/O |
| `zcad` | `--path pkg/zcad` | Watertight polyhedral 3D/CAD kernel, CSG, semantic selectors, CPU PBR MRT renderer, SVG blueprints, GLB/STL/OBJ/3MF/STEP |
| `zmotion` | `--path pkg/zmotion` | Rational-tick anchored timeline DAG, springs, stagger grids, additive tracks, `BRAND.md`, `SHOTBOOK` recipes |

## Architecture & Docs

- Design Spec: [docs/superpowers/specs/2026-12-27-zstudio-design.md](docs/superpowers/specs/2026-12-27-zstudio-design.md)
- Implementation Plan: [docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md](docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md)
- Agent Skill: [skills/zstudio/SKILL.md](skills/zstudio/SKILL.md)

## License

MIT — see [LICENSE](LICENSE).
