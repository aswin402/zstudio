# Changelog

All notable changes to **ZStudio** are documented in this file.

The format follows user-facing release notes organized by capability, highlighting features, improvements, and bug fixes for both human creators and AI agents.

---

## [0.0.1] — 2026-12-28

Initial public release of **ZStudio** — a **100% pure-Blood (`0.0.24`)**, zero-external-binary creative studio engine uniting 2D vector graphics, typography, motion timelines, audio synthesis, lossless video export, watertight 3D/CAD modeling, a live native Vulkan desktop Studio UI, a unified CLI, and a compact 5-tool MCP server for AI agents.

### ✨ New Features

#### Core Pure-Blood Engine Packages (`caps: []`, Zero FFI)
- **`zlayout`** — Deterministic Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation.
- **`zfont`** — Pure-Blood TrueType (`glyf`/`loca`/`cmap`) parser, outline extraction, kinetic text splitting (`words`, `lines`, `chars`), embedded fallback font with typographic symbols (`·`, `•`, `—`, `–`, `°`, `×`), and analytical AA/SDF/MSDF rasterization.
- **`zmedia`** — 16-format pure-Blood media & DSP suite: PNG, APNG, GIF89a, Linear EXR, WAV, FLAC, RFC 9043 FFV1 v3 lossless video, Matroska `.mkv` (FFV1 v3 + PCM16 audio), JPEG, ISOBMFF MJPEG-in-MP4, FFT beat/onset detection, and ITU-R BS.1770-4 / EBU R128 loudness measurement.
- **`zvector`** — 2D analytical anti-aliased rasterizer supporting solid/linear/radial/conic gradients, rounded rectangles, strokes, blend modes (`normal`, `multiply`, `screen`, `overlay`, `add`, alpha/luma mattes), SVG import/export, shape morphing, line draw, and Lottie JSON export.
- **`zmotion`** — Rational-tick anchored timeline DAG (`after`, `with`, `beat`, `at`), springs, stagger grids, additive tracks, `BRAND.md` design tokens, and 16 built-in `SHOTBOOK` motion choreography recipes.
- **`zstudio.ir` & `zstudio.gpu`** — Unified 2D+3D Scene/Timeline IR, non-destructive `.zs.overrides.json` patch layer, transactional Copy-on-Write Command Bus (`checkpoint`, `rollback`, `undo`, `redo`, `reset`), atomic JSON journaling, static pre-render linter, and WGSL GPU render-graph backend with deterministic CPU fallback.

#### Watertight 3D/CAD Modeling Kernel (`zcad`)
- **Solid Primitives & Parametric Modeling:** `box`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear` (involute), `thread` (helical), `extrude2d`, `revolve`, `loft`, `arc_tube`, `tube`, `sheet`, and `text3d`.
- **General Polyhedral Operations & Mesh Healing:**
  - Watertight general polyhedral edge `bevel()` with rational quadratic circular-arc profiles on any solid (cylinders, pipes, extrusions, and post-boolean geometry).
  - Topology-preserving `repair()` mesh healer (vertex welding, duplicate cancellation, non-manifold pruning, T-junction splitting, Newell-plane boundary loop capping).
  - Coplanar-hardened multi-pass batch CSG (`add`, `cut`, `intersect`) with sub-micron stabilization.
  - $C^2$ smooth SDF booleans (`smooth_add`, `smooth_cut`, `smooth_intersect`), isotropic voxel `remesh()`, and exact watertight plane `bisect()` using BVH ray-parity sign, 6-tet Marching Tetrahedra, 2-step Newton `f(p) = 0` surface projection, and fold-safe Taubin smoothing.
  - Surface & topology modifiers: `shell`, `solidify`, `extrude`, `inset`, `subsurf`, `decimate`, `pivot`, `deform` (`bend`, `twist`, `taper`, `curve`, `lattice`), `smooth(angle)`, `flat()`, `unwrap()`, `vcolor(...)`, and per-face `mat(..., faces=...)`.
- **Shared 2D Parametric Sketch Engine & Curves:**
  - `rect2d`, `circle2d`, `ellipse2d`, `slot2d`, `regpoly2d`, `move2d`, `rot2d`, `scale2d`, `fillet2d`, `chamfer2d`, `offset2d`, and planar 2D booleans (`union2d`, `cut2d`, `intersect2d`) powering both 3D `extrude2d` and 2D vector `path(poly=...)`.
  - Arbitrary-degree De Casteljau `bezier` and clamped uniform Cox-de Boor `nurbs` (2D & 3D) plus rotation-minimizing parallel-transport `sweep`.
- **Pure-Blood CAD I/O & Post-Boolean Analytic STEP AP214:**
  - Export to `.glb` (with PBR materials, `KHR_materials_emissive_strength`, `TEXCOORD_0`, `COLOR_0`), binary `.stl`, `.obj`, pure-Blood ZIP `.3mf`, 4-view dimensioned `.svg` engineering blueprints, and ISO 10303-21 `.step` AP214/AP242 with post-boolean analytic surface lifting (`CYLINDRICAL_SURFACE`, `CONICAL_SURFACE`, `SPHERICAL_SURFACE`, and merged planar faces with inner `FACE_BOUND` hole loops).
  - Pure-Blood mesh importer (`load("*.stl|*.obj|*.glb")`) wired across CLI, MCP, and Desktop UI while preserving `caps: []` in `pkg/*`.
- **Exact 4-State Contact Graph & Craftsmanship Lint:**
  - BVH triangle-level contact classification (`Intersecting`, `Contact`, `NearGap`, `Disjoint`), `clearance(a, b)`, `section(part, z)`, and craftsmanship lint checks (`NON_MANIFOLD_SOLID`, `DEGENERATE_SOLID`, `THIN_FEATURE`, and volumetric `SOLID_OVERLAP` without hollow-cavity false positives).

#### Studio PBR 3D Renderer
- **Linear HDR `2×2` SSAA Pipeline:** True linear HDR supersampling with ACES filmic tone mapping, sRGB conversion, and `4×4` Bayer ordered micro-dithering.
- **High-Contrast Studio Softbox IBL & Shadows:** Split twin angled studio strip softboxes, rear rim strip, Karis/Unreal split-sum `EnvBRDFApprox`, 5-tap roughness-convolved specular IBL, tight-fitted `768×768` shadow map with 16-tap rotated Vogel-disk PCF soft penumbras, 12-tap bilateral-blurred Screen-Space Ambient Occlusion (SSAO), and a grounded cyclorama floor with directional cast shadows + Gaussian contact shadows.
- **Diagnostic Modes & Framing:** `Shaded`, `Wireframe`, and `Section` cutaway modes, alpha-transparent `stage3d(..., transparent=true)` compositing over 2D layers, exact 8-corner projected bounding-box tight camera framing, and spherical `orbit_camera`.

#### Compact `.zs` DSL, Native CLI, 5-Tool MCP Server & Native Vulkan Desktop UI
- **`.zs` Pipe & Block DSL (`zstudio.dsl`):** Inline primitive placement (`at=`, `z0=`, `rot=`), list-of-solids auto-union, macros (`def`), list comprehensions, `inst(...)`, `group(...)`, audio `tone(...)` synthesis, `<= 2,400`-char `core_spec()`, topic specs, and formal GBNF grammar.
- **Unified Native CLI (`target/zstudio`):** `eval`, `render` (default HD `1280×720`, `--width`/`--height`/`--size`, `--view`, `--mode`, `--transparent`, `--frames`), `inspect` (with exact 4-state contacts, `--pick`, `--clearance`, `--section`, `--json`), `lint --strict`, `tx`, `spec`, `recipes`, and `studio`.
- **5-Tool Stdio MCP Server (`target/zstudio-mcp`):** `eval`, `inspect`, `tx`, `lint`, `export` (total schema strictly `<= 4,400` chars) with transactional strict rollback, delta-first compact responses collapsing unchanged healthy parts, per-export `sync: stale (...)` tracking, and incremental multi-turn solid persistence.
- **Live Native Desktop Studio UI (`target/zstudio-ui`):** Minimal shadcn/ui Zinc Dark desktop app over Blood `pkg/ui` + Linux `wgpu-native v29` Vulkan renderer with custom GPU-drawn vector icons, interactive 3D mouse orbit/pan/zoom (`W`/`X`/`R` diagnostic modes + `Section Z` slider), fast `720×405` drag / crisp `1280×720` rest rendering, non-destructive `.zs.overrides.json` inspector, live file watching, read-only `--player` mode, and headless `--screenshot` / `--headless-render`.
- **Real-World Showcase Suite (`examples/`):** Mechanical watch movement & bezel (`mechanical-watch`), 2D sketch-boolean CNC quadcopter CAD (`drone-frame-cad`), organic $C^2$ SDF + Bezier sweep sculpture (`organic-sculpt-studio`), hybrid 2D+3D gyroscope poster (`audio-visualizer-poster`), 4-scene product launch video (`product-launch-video`), plus `kinetic-promo`, `svg-morph-diagram`, `cad-gearbox`, and `hybrid-product-film`.

### 🔧 Improvements

- Automatic crease-angle smooth shading (`smooth_angle_deg`) across curved bevels (`segs >= 2`), extrusions, sweeps, lofts, tubes, subdivision, and SDF meshes while keeping 90° CAD edges razor sharp.
- Added Linux `wgpu-native v29` build helper (`scripts/build-ui-linux.sh`) and responsive stage layout in `zstudio-ui`.
- Eliminated redundant per-frame static linting and double startup renders during playback in `zstudio-ui`.

### 🐛 Fixes

- Fixed UTF-8 `std.text.Builder.push_byte` traps across DSL lexer/formatter, SVG exporter, CLI, and UI by switching to UTF-8-safe byte buffers.
- Fixed multiline pipe continuation (`\n | stage(...)`) parsing in `.zs` scripts.
- Fixed infinite retry loop in `zstudio-ui` when launched without a native window backend (exits cleanly with code `2`).
- Fixed SDF sign-flip spikes in chained smooth booleans by replacing local pseudonormals with exact BVH ray-parity inside/outside queries and fold-safe Taubin smoothing.
- Fixed false-positive `SOLID_OVERLAP` lint warnings on hollow cavities and flush-seated parts by switching from bounding-box overlap to exact triangle-level 4-state contact classification.
- Fixed analytic STEP revolve face sense orientation and edge-loop tracing on post-boolean meshes.
