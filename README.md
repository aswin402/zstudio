# ZStudio

A **100% pure-Blood**, zero-external-binary, deterministic creative studio engine for both **AI agents** and **humans** — unifying 2D graphics, SVG/Lottie animation, kinetic typography, watertight 3D/CAD modeling, audio/beat-sync, and lossless video export in a single engine.

## Workspace Architecture (16 Members)

ZStudio is organized as a single MIT-licensed Blood `0.0.24` workspace (`workspace.blood`) with **16 members**: 6 standalone community packages, 3 ZStudio engine crates, 3 native host applications, and 4 showcase examples.

### Standalone Pure-Blood Community Packages (`caps: []`)

Every foundational package under `pkg/` declares `caps: []` (zero host I/O, zero C FFI, zero `dbg()`) and can be installed independently in any Blood `0.0.24` project via:

```bash
blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>
```

| Package | Install Path | Description |
|---|---|---|
| `zlayout` | `--path pkg/zlayout` | Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation |
| `zfont` | `--path pkg/zfont` | TrueType (`glyf`/`loca`) parser, outlines, kinetic `split_text`, embedded fallback font, AA/SDF/MSDF |
| `zmedia` | `--path pkg/zmedia` | PNG, APNG, GIF89a, Linear EXR, WAV, FLAC, FFV1 v3, Matroska `.mkv` (FFV1 v3 + PCM16), JPEG, ISOBMFF MJPEG-MP4, FFT beat detection, BS.1770-4 loudness |
| `zvector` | `--path pkg/zvector` | 2D analytical AA rasterizer, gradients, blend modes, masks, SVG draw/morph/motion-path, SVG & Lottie I/O |
| `zcad` | `--path pkg/zcad` | Watertight polyhedral 3D/CAD kernel, exact-predicate CSG, semantic selectors, CPU PBR MRT renderer, SVG blueprints, GLB/STL/OBJ/3MF/STEP |
| `zmotion` | `--path pkg/zmotion` | Rational-tick anchored timeline DAG, springs, stagger grids, additive tracks, `BRAND.md`, `SHOTBOOK` recipes |

### ZStudio Engine Crates (`caps: []`)

| Package | Path | Description |
|---|---|---|
| `zstudio.ir` | `pkg/zstudio/ir` | Unified 2D+3D Scene/Timeline IR, non-destructive `.zs.overrides.json` patch layer, Command Bus, CoW `tx` journal, static linter, deterministic frame evaluator |
| `zstudio.dsl` | `pkg/zstudio/dsl` | Compact `.zs` pipe & block DSL parser, formatter, `<= 600`-token spec emitter, and GBNF constrained decoding grammar |
| `zstudio.gpu` | `pkg/zstudio/gpu` | Pure-Blood GPU render-graph backend over official `pkg/gpu` with WGSL shaders, LRU cache, device-loss recovery, and deterministic CPU fallback |

### Native Host Binaries

| Binary | Package | Size | Description |
|---|---|---|---|
| `target/zstudio` | `apps/zstudio-cli` | ~2.7 MB | CLI: `eval`, `render`, `inspect`, `lint`, `tx`, `spec`, `recipes`, `studio` |
| `target/zstudio-mcp` | `apps/zstudio-mcp` | ~2.4 MB | 5-tool stdio MCP server (`eval`, `inspect`, `tx`, `lint`, `export`; schema `<= 4,400` chars) |
| `target/zstudio-ui` | `apps/zstudio-ui` | ~3.2 MB | Live-reloading native desktop Studio & `--player` read-only viewer over official Blood `pkg/ui`, `pkg/ui.app`, and `pkg/watch`, writing non-destructively to `.zs.overrides.json` |

### Showcase Examples

| Example | Path | Demonstrates |
|---|---|---|
| `kinetic-promo` | `examples/kinetic-promo` | 2D typography, `BRAND.md` tokens, layout, and beat-synced promo video |
| `svg-morph-diagram` | `examples/svg-morph-diagram` | Animated SVG vector diagram and Lottie JSON export |
| `cad-gearbox` | `examples/cad-gearbox` | Parametric 3D gears, CSG booleans, multi-view studio render, GLB/STL/STEP export |
| `hybrid-product-film` | `examples/hybrid-product-film` | Watertight 3D CAD composited with 2D motion graphics and synthesized audio |

## Supported Export Formats

All 16 export formats are encoded and muxed in **100% pure Blood** (no FFmpeg, no Chromium, no Node):

- **2D Raster:** `.png`, `.apng`, `.gif`, `.exr`
- **Vector & Motion:** `.svg`, `.lottie.json`
- **Audio:** `.wav`, `.flac`
- **Video:** `.mkv` (**lossless FFV1 v3 + PCM16 audio**), `.ffv1`, `.mp4` (ISOBMFF MJPEG-in-MP4)
- **3D & CAD:** `.glb`, `.stl`, `.obj`, `.3mf`, `.step` (`.stp`)

## `.zs` 2D, Audio & Incremental Session Ergonomics

- **Rounded rects, gradients & blends:** `rect(name="card", x=20, y=20, w=160, h=80, rx=8, fill="#1e293b", fill_to="#334155", grad_dir="h", blend="screen")` (`rx`/`ry` corner radii, `grad_dir="h"|"v"|"d"`, `blend="normal"|"multiply"|"screen"|"overlay"|"add"`).
- **Geometric primitives:** `circle(cx=..., cy=..., r=..., fill=..., stroke=..., stroke_w=..., blend=...)` and `ellipse(cx=..., cy=..., rx=..., ry=..., fill=..., stroke=..., stroke_w=..., blend=...)`.
- **Aligned typography:** `text("CENTER", size=18, x=20, y=50, w=160, h=24, align="center", color="#f8fafc")` (`align="left"|"center"|"right"`).
- **Synthesized audio tracks:** `tone(freq=440, dur=0.4s, wave="triangle", gain=0.25)` (`wave="sine"|"triangle"|"saw"|"square"`, optional `at=`, `attack=`, `decay=`, `sustain=`, `release=`) mixed deterministically into exported `.wav`/`.flac`/`.mp4`/`.mkv`.
- **Incremental session solid references:** Multi-turn MCP `eval` calls (and persistent CLI sessions) retain named solids across turns, so later turns can compose against earlier parts directly:
  - Turn 1: `a = box(10, 10, 4)`
  - Turn 2: `b = cyl(3, 4, 16) | on(a)`

## Quickstart

Build the CLI, MCP server, and native desktop Studio UI:

```bash
blood build apps/zstudio-cli -o target/zstudio
blood build apps/zstudio-mcp -o target/zstudio-mcp
blood build apps/zstudio-ui -o target/zstudio-ui
```

Lint and render the 4 showcase examples (`examples/*`):

```bash
./target/zstudio lint --strict examples/kinetic-promo/promo.zs
./target/zstudio eval --strict --out out/promo.png --out out/promo.mp4 --out out/promo.mkv examples/kinetic-promo/promo.zs

./target/zstudio lint --strict examples/svg-morph-diagram/diagram.zs
./target/zstudio eval --strict --out out/diagram.svg --out out/diagram.lottie.json examples/svg-morph-diagram/diagram.zs

./target/zstudio lint --strict examples/cad-gearbox/gearbox.zs
./target/zstudio eval --strict --view quad --out out/gearbox.png --out out/gearbox.glb --out out/gearbox.stl --out out/gearbox.step examples/cad-gearbox/gearbox.zs

./target/zstudio lint --strict examples/hybrid-product-film/film.zs
./target/zstudio eval --strict --out out/film.png --out out/film.mp4 --out out/film.mkv examples/hybrid-product-film/film.zs
```

Launch the live-reloading native desktop Studio, read-only Player, or capture a headless viewport screenshot:

```bash
./target/zstudio-ui examples/mechanical-watch/watch.zs
./target/zstudio-ui --player examples/product-launch-video/launch.zs
./target/zstudio-ui examples/drone-frame-cad/drone.zs --view iso --at 0 --screenshot out/drone-ui.png
```

> **Linux desktop window note:** Blood's `pkg/ui` links `wgpu-native` v29 from `/usr/local/{include/webgpu,lib}` (plus standard Wayland/XCB/FreeType/HarfBuzz/Fontconfig/Vulkan dev libraries). Run `./scripts/build-ui-linux.sh` to stage and install `wgpu-native` v29 and build `target/zstudio-ui` with the live Vulkan/Wayland/X11 renderer. Without `wgpu-native`, `--screenshot` still works headlessly and interactive window mode exits cleanly with code `2`.

Run the stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export`):

```bash
./target/zstudio-mcp --journal .zstudio/tx.journal
```

## Architecture & Docs

- Design Spec: [docs/superpowers/specs/2026-12-27-zstudio-design.md](docs/superpowers/specs/2026-12-27-zstudio-design.md)
- Headless Implementation Plan: [docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md](docs/superpowers/plans/2026-12-27-zstudio-v01-headless.md)
- Wave 4 Studio & GPU Plan: [docs/superpowers/plans/2026-12-27-zstudio-v01-wave4-studio-gpu.md](docs/superpowers/plans/2026-12-27-zstudio-v01-wave4-studio-gpu.md)
- Agent Skill: [skills/zstudio/SKILL.md](skills/zstudio/SKILL.md)

## License

MIT — see [LICENSE](LICENSE).
