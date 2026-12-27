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

## Quickstart

Build the pure-Blood CLI and MCP server:

```bash
blood build apps/zstudio-cli -o target/zstudio
blood build apps/zstudio-mcp -o target/zstudio-mcp
```

Lint and render the 4 showcase examples (`examples/*`):

```bash
./target/zstudio lint --strict examples/kinetic-promo/promo.zs
./target/zstudio eval --strict --out out/promo.png --out out/promo.mp4 examples/kinetic-promo/promo.zs

./target/zstudio lint --strict examples/svg-morph-diagram/diagram.zs
./target/zstudio eval --strict --out out/diagram.svg --out out/diagram.lottie.json examples/svg-morph-diagram/diagram.zs

./target/zstudio lint --strict examples/cad-gearbox/gearbox.zs
./target/zstudio eval --strict --view quad --out out/gearbox.png --out out/gearbox.glb --out out/gearbox.stl --out out/gearbox.step examples/cad-gearbox/gearbox.zs

./target/zstudio lint --strict examples/hybrid-product-film/film.zs
./target/zstudio eval --strict --out out/film.png --out out/film.mp4 examples/hybrid-product-film/film.zs
```

Run the stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export`):

```bash
./target/zstudio-mcp --journal .zstudio/tx.journal
```

## Architecture & Docs

- Design Spec: [docs/superpowers/specs/2026-12-27-zstudio-design.md](docs/superpowers/specs/2026-12-27-zstudio-design.md)
- Implementation Plan: [docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md](docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md)
- Agent Skill: [skills/zstudio/SKILL.md](skills/zstudio/SKILL.md)

## License

MIT — see [LICENSE](LICENSE).
