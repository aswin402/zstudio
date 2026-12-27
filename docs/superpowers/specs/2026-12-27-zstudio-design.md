# ZStudio — Native Blood Creative Engine & Community Package Suite (Design Spec)

**Date:** 2026-12-27  
**Status:** Ready for User Approval (builder check completed & integrated)  
**Language & Toolchain:** Blood `0.0.24` (`toolchain: "0.0.24"`)  
**License:** MIT (single monorepo; packages installable via `blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>`)  
**Workspace:** `/home/aswin/programming/vscode/blood_projects/zstudio`

---

## 1. Intent & Why

ZStudio is a **100% pure-Blood, zero-external-binary, deterministic, multi-medium creative studio engine** built for **both AI agents and humans**. From a single unified Scene & Timeline representation, ZStudio creates and exports:

* **2D Raster & Vector Graphics:** PNG, APNG, GIF89a, Linear EXR, static & animated SVG, Lottie JSON.
* **Motion Graphics & Video:** Frame-accurate 2D/2.5D/3D compositions, kinetic typography, diagrams, audio & beat-synced timelines, exported as **100% pure-Blood FFV1, ISOBMFF MP4 (MJPEG-in-MP4 in v0.1; pure-Blood Baseline H.264 in v0.2), image sequences, and audio tracks (WAV/FLAC)** — with zero FFmpeg or Chromium runtime dependencies.
* **Parametric 3D & CAD:** Watertight polyhedral solid modeling, CSG booleans, PBR rendering, dimensioned SVG engineering blueprints, and GLB, STL, OBJ, 3MF, and STEP export.

### Why Now (The Ecosystem Gap)
Current creative-code tools are split across incompatible silos:
* **Web-stack video engines** (*Remotion*, *HyperFrames*, *OpenMotion*, *video-shotcraft*) have great layout and agent workflows, but drag in Headless Chromium (1.5–2.5+ GB RAM, slow frame capture, async loading races, flaky WebGL, and for Remotion, commercial headcount licensing).
* **Native single-domain engines** (*Sculta* for 3D CAD, *EffectCraft* for After Effects compositing, *Bloodshot* for compiled Blood film scripts) prove native engines are 10–100× faster and deterministic, yet none unite 2D vector/layout, parametric watertight 3D CAD, deterministic timeline animation, Shot Recipe Cards, a compact agent DSL/MCP interface, **and** a live human Studio GUI in one engine.
* **Blood's Community Package Opportunity:** Blood (`v0.0.24`) ships a strong first-party `pkg/` baseline (`math`, `color`, `image`, `svg`, `motion`, `timeline`, `audio`, `shader`, `gpu`, `materials`, `ui`, `mcp`, `grammar`, `watch`, `ffv1`, `flac`, `noise`, `mermaid`, `math.tex`), while its community (`awesome-blood` / `hol.org/blood`) still completely lacks standalone, zero-FFI (`caps: []`) libraries for Flexbox/Grid layout, pure-Blood TTF font parsing & MSDF rendering, 2D vector animation/Lottie, watertight 3D/CAD + STEP/3MF/GLB export, pure-Blood GIF/APNG/MP4/DSP media encoding, and declarative timeline choreography.

ZStudio is therefore designed as **two things at once**:
1. **Six standalone, MIT-licensed, `caps: []` pure-Blood community packages** (`zlayout`, `zfont`, `zvector`, `zcad`, `zmedia`, `zmotion`) inside one Blood monorepo, each directly installable by any Blood project via `blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>`.
2. **The ZStudio Engine & Studio** (`zstudio_ir`, `zstudio_dsl`, `zstudio_cli`, `zstudio_mcp`, `zstudio_ui`) uniting those packages behind a single deterministic evaluator, compact agent DSL, non-destructive override patch layer, 5-tool MCP server, and live-reloading native desktop Studio.

---

## 2. Prior-Art Synthesis (What ZStudio Adopts from Each Reference)

| Reference | Core Idea Adopted in ZStudio |
|---|---|
| **Sculta** | Compact pipe DSL (`<= 600`-token core spec), EBNF/GBNF constrained grammar, semantic selectors (`vertical`, `top_rim`, `sharp`, `top`, `sides`) instead of integer indices, strict invariant verification (`WT=ok NM=0`) with transactional auto-rollback, copy-on-write `tx` checkpoints, delta-first compact diffs, CPU studio preview (~ms, zero GPU), spatial queries (`clearance`, `section`), dimensioned SVG blueprints, small 5-tool MCP surface. |
| **Remotion** | Pure function `eval(SceneIR, RationalTick) -> FramePlan` determinism, nested local-time `Sequence` scoping, stills as single-frame renders, official agent `SKILL.md`. |
| **Anime.js v4** | Springs, multi-axis stagger grids (`from: center`, 2D/3D grids, timeline staggering), additive animation tracks, SVG stroke-drawing (`drawable`), path morphing (`morph_to`), motion paths, and kinetic `split_text(chars\|words\|lines)`. |
| **Three.js** | Composable node-graph PBR materials (`NodeMaterial` hooks for color/roughness/normal/position) and declarative MRT Render Graph (beauty + depth + normals + object-ID + motion vectors in one pass). |
| **HyperFrames** | Relative named timeline anchors (`after("intro", -0.5s)`), pre-render static `lint` catching layout/z-index/asset/timing errors before rendering, clean 5-layer package separation. |
| **OpenMotion** | Human- and agent-readable `BRAND.md` & `MOTION.md` style contracts (design tokens, typography scales, easing curves, rhythm, safe areas) bound directly to scenes. |
| **video-shotcraft** | Parameterized **Shot Recipe Cards (`SHOTBOOK`)** so agents compose proven motion patterns instead of reinventing choreography from scratch, automatic musical beat-grid sync, and a lightweight visual human tweak workbench. |
| **EffectCraft** | **Engine-first Unified Command Bus** (every GUI action, CLI call, and MCP edit runs the exact same typed command) + live-reloaded project files via file watcher + rational integer time ticks + Lottie vector I/O. |

---

## 3. Goals, Non-Goals, and Anti-Goals

### Goals
1. **100% Pure Native Blood (Zero External Binaries):** Every core package, evaluator, parser, rasterizer, geometry kernel, media encoder/muxer, CLI, MCP server, and Studio UI is written in native Blood (`v0.0.24`), reusing official `anomalyco/blood/pkg/*` wherever suitable. Zero FFmpeg, Chromium, or Node.js runtime dependencies.
2. **Community-First Standalone Packages (Monorepo, MIT):** All six foundational libraries (`zlayout`, `zfont`, `zvector`, `zcad`, `zmedia`, `zmotion`) declare `caps: []` (zero host FS/network/process I/O), zero C FFI, zero `dbg()`, no library `main()`, and compile cleanly on both native targets and `wasm32`.
3. **Deterministic Reference Evaluation:** The CPU reference renderer produces bit-identical pixels, SVG output, meshes, and audio samples across thread counts (`std.tasks.par_map_dynamic`) and out-of-order frame seeks on the same target architecture. *(Spec Call: optional Wave 4 GPU acceleration allows `<= 1–2 LSB` perceptual tolerance vs. CPU reference; strict `--strict` exports and tests always verify against CPU reference.)*
4. **Dual Human + Agent First-Class Ergonomics:** Agents author and evolve canonical `.zs` scenes via a compact pipe/declarative DSL + EBNF/GBNF grammar + 5-tool MCP server (`eval`, `inspect`, `tx`, `lint`, `export`) with delta-first outputs; humans visually inspect and tweak via a native `pkg/ui` Studio that saves non-destructive edits into `.zs.overrides.json` without clobbering procedural `.zs` macros or loops.
5. **Headless-First Vertical Delivery (Waves 1–3), Followed by Studio & GPU (Wave 4):** Initial build delivers all 6 pure-Blood community packages + unified 2D/Video & 3D/CAD engine + CLI + MCP in parallel Helium waves; Wave 4 adds `zstudio_ui` (native desktop Studio + read-only WASM player) and `pkg/gpu` hardware acceleration.

### Non-Goals (Out of Scope for v0.1)
* No external media/browser binaries (FFmpeg, Chromium, WebKit, Electron, Node.js).
* No on-device generative AI diffusion/LLM inference (external raster/audio plates plug in as local assets).
* No pure-Blood H.264/HEVC/AV1 encoder in v0.1 (v0.1 ships pure-Blood **MJPEG-in-MP4**, **FFV1**, **APNG**, **GIF89a**, **PNG**, **EXR**, **WAV**, **FLAC**; pure-Blood Baseline H.264 is explicitly planned for v0.2).
* No WebP encoding, EXR PIZ wavelet compression, or MP3/AAC/OGG compressed audio decoding in v0.1 *(Spec Call: deferred to v0.2; WAV/FLAC cover beat-sync input audio in v0.1)*.
* No full Class-A NURBS surfacing or analytic surface–surface intersection trimming after CSG booleans in `zcad` v0.1 *(Spec Call: un-booleaned primitives/extrusions/revolutions emit exact analytic STEP surfaces; arbitrary CSG boolean/bevel results emit clean watertight faceted planar B-Rep STEP faces in v0.1; analytic post-boolean trimming deferred to v0.2)*.
* No OpenType `CFF ` Type 2 charstrings or complex BiDi/Arabic/Indic GSUB/GPOS shaping in `zfont` v0.1 *(Spec Call: TrueType `glyf`/`loca` + embedded fallback font in v0.1; `CFF ` and GSUB/GPOS deferred to v0.2)*.
* No client-side WASM filesystem editor in Wave 4 *(Spec Call: `caps: []` libraries compile to `wasm32` with full parity, while `zstudio_ui` on WASM targets a read-only interactive player/viewer; full editing Studio targets native desktop first)*.
* No distributed cloud render-farm control plane (`--frames start..end` deterministic sharding suffices).

### Anti-Goals (Failure Modes to Actively Prevent)
* **No bloated MCP surface:** Strictly 5 high-leverage MCP tools (`<= 1,100` total schema tokens).
* **No fragile index selectors:** Never reference 3D faces/edges by volatile integer index or timeline beats by brittle hardcoded frame numbers.
* **No leaky package boundaries:** Community packages (`zlayout`, `zfont`, `zvector`, `zcad`, `zmedia`, `zmotion`) must NEVER depend on `zstudio_ir`, `zstudio_dsl`, or host capabilities.
* **No destructive GUI round-tripping:** Visual human edits in Studio must NEVER flatten or erase `.zs` macros, comprehensions, or comments.
* **No silent broken outputs:** Never silently export non-manifold 3D meshes, overflowing/occluded text, broken asset paths, or clipping audio when `--strict` / `lint` is enabled.

---

## 4. Technical Constraints (Blood `0.0.24` Ground Truth)

Every package must obey Blood `0.0.24`'s compiler rules:
1. **No `dyn` trait objects, no associated types, no generic trait methods:** Use closed tagged `enum`s for ASTs, IR nodes, shapes, materials, effects, commands, and codecs; use static generics `<T: Trait>` and `service`/`layer` for pluggable backends (e.g., CPU vs. GPU rasterizer).
2. **Zero-RC ownership & no self-recursive inline structs:** Represent Scene Trees, Layout Trees, Polyhedral Meshes, and Timeline Graphs using **index-based typed handles (`u32`) into flat arena `Vec`s / `@derive(std.SoA)` tables**.
3. **Strict Community Package Hygiene:**
   * `caps: []` on all 6 foundational libraries + `zstudio_ir` + `zstudio_dsl`.
   * Zero `dbg(...)` calls in library packages (`dbg_in_external` rejects external deps containing `dbg`).
   * No `pub fn main()` inside library packages; all binaries and runnable examples live in `apps/*` and `examples/*`.
   * Explicit `pub` on exported items/fields and `priv` on internal helpers; no `/* */` comments; `std.SecureMap` for untrusted DSL/user keys; no `str.clear()` in pure code (use fresh `str` or `std.bytes.Bytes`); `@budget(max_heap_allocs: 0)` only on private test wrappers.
4. **Official `pkg/*` Audit Gate (Milestone 0):** Before implementing overlapping primitives, Milestone 0 fetches and inspects the exact `v0.0.24` signatures (`blood pkg add` + `blood map --sig`) of official `pkg/math`, `pkg/color`, `pkg/image`, `pkg/svg`, `pkg/motion`, `pkg/timeline`, `pkg/audio`, `pkg/audio.sfx`, `pkg/flac`, `pkg/ffv1`, `pkg/shader`, `pkg/gpu`, `pkg/materials`, `pkg/noise`, `pkg/mermaid`, `pkg/math.tex`, `pkg/ui`, `pkg/mcp`, `pkg/grammar`, `pkg/watch`, `pkg/zip`, `pkg/xml`, `pkg/verify`. We wrap/reuse every working official package and build fresh only where capabilities are missing.
5. **Platform Targets:** Primary dev & CI on **Linux x86-64-v3** + **WASM32** (`wasm32-unknown-unknown` / `wasm32-wasip1`) for all `caps: []` packages; macOS arm64 compatible; Windows experimental (matching Blood `0.x`). Note `pkg/ui` desktop app manifest requires `allow_ffi: true` and `allow_callbacks: ["blood_ui_live_relayout_cb"]`, isolated strictly inside `apps/zstudio_ui`.

---

## 5. Approaches Considered & Chosen Decision

1. **Approach 1 — Community-First Modular Blood Workspace (CHOSEN):** One MIT-licensed monorepo (`workspace.blood`) housing 6 standalone, zero-FFI, `caps: []` pure-Blood community packages (`zlayout`, `zfont`, `zvector`, `zcad`, `zmedia`, `zmotion`) + ZStudio umbrella (`zstudio_ir`, `zstudio_dsl`, `zstudio_cli`, `zstudio_mcp`, `zstudio_ui`). Maximizes community reusability via `blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>` and enables clean 6-way parallel Helium execution across acyclic package tiers.
2. **Approach 2 — Layer Over `anomalyco/bloodshot` (Rejected):** Couples to Bloodshot's pre-alpha `v0.0.23` monolith and macOS-first MetalRT/VideoToolbox vs. Linux FFmpeg split.
3. **Approach 3 — Monolithic Prototype First, Extract Later (Rejected):** Causes multi-agent merge contention and tightly coupled internals that are hard to extract into `caps: []` community packages.

---

## 6. Workspace Architecture & Acyclic Dependency DAG

```text
zstudio/
├── workspace.blood                      # toolchain: "0.0.24", members: ["pkg/*", "apps/*", "examples/*"]
├── README.md
├── LICENSE                              # MIT
├── blood-resource.json                  # awesome-blood / hol.org/blood registry metadata
├── docs/superpowers/specs/
│   └── 2026-12-27-zstudio-design.md
├── skills/zstudio/
│   └── SKILL.md                         # Official AI-agent skill for ZStudio
├── pkg/                                 # Standalone, caps: [], publishable community Blood packages
│   ├── zlayout/                         # Tier 0: Pure-Blood Flexbox + CSS Grid layout engine
│   ├── zfont/                           # Tier 0: Pure-Blood TrueType parser, outlines, metrics, SDF/MSDF
│   ├── zmedia/                          # Tier 0: Pure-Blood PNG/APNG/GIF89a/EXR/WAV/FLAC/FFV1/ISOBMFF MJPEG-MP4 + DSP
│   ├── zvector/                         # Tier 1: Pure-Blood 2D AA rasterizer, blend/masks, SVG anim/morph/draw, Lottie
│   ├── zcad/                            # Tier 1: Pure-Blood watertight 3D/CAD kernel, CSG, selectors, CPU PBR raster, GLB/STL/OBJ/3MF/STEP
│   ├── zmotion/                         # Tier 1: Pure-Blood rational-tick timeline, anchors, stagger/springs, BRAND/MOTION/SHOTBOOK
│   ├── zstudio_ir/                      # Tier 2: Unified Scene+Timeline IR, Override Patch Layer, Command Bus, tx journal, lint, evaluator
│   └── zstudio_dsl/                     # Tier 2: Compact .zs DSL parser/formatter, ~500-token spec, EBNF/GBNF grammar
├── apps/                                # Thin executables & hosts (host caps declared strictly per binary)
│   ├── zstudio_cli/                     # CLI: eval, render, inspect, lint, tx, spec, recipes, mcp, studio
│   ├── zstudio_mcp/                     # 5-tool MCP server over pkg/mcp.stdio
│   └── zstudio_ui/                      # Wave 4: Native desktop Studio over pkg/ui + pkg/watch (+ read-only WASM player)
└── examples/                            # Standalone demo workspace members (never inside library pkgs)
    ├── kinetic_promo/                   # 2D typography + layout + beat-synced promo video (MP4 + GIF)
    ├── svg_morph_diagram/               # Animated SVG + stroke draw + Lottie export
    ├── cad_gearbox/                     # Parametric 3D gears + CSG + STEP/GLB + dimensioned SVG blueprint
    └── hybrid_product_film/             # 3D CAD object composited into 2D motion video with synthesized audio
```

### Acyclic Dependency DAG (Parallel Helium Execution Tiers)
* **Tier 0 (Zero internal deps — Wave 1 parallel):** `zlayout`, `zfont`, `zmedia`
* **Tier 1 (Depend only on Tier 0 + official `pkg/*` — Wave 2 parallel):**
  * `zvector` → `zlayout`, `zfont` (+ `pkg/svg`, `pkg/color`, `pkg/image`, `pkg/shader`)
  * `zcad` → `zfont` [for `text3d`] (+ `pkg/math`, `pkg/color`, `pkg/materials`, `pkg/shader`, `pkg/image`, `pkg/zip`, `pkg/xml`)
  * `zmotion` → `zmedia` [for beat-grid analysis] (+ `pkg/motion`, `pkg/timeline`, `pkg/noise`)
* **Tier 2 (Umbrella Core — Wave 3 parallel):**
  * `zstudio_ir` → all 6 Tier 0/1 packages
  * `zstudio_dsl` → `zstudio_ir`, `pkg/grammar`
* **Tier 3 (Host Interfaces — Wave 3B & Wave 4):**
  * Wave 3B: `zstudio_cli`, `zstudio_mcp`, `skills/zstudio/SKILL.md`
  * Wave 4: `zstudio_ui` (native desktop Studio + read-only WASM viewer), `pkg/gpu` backend, `examples/*`, community release verification.

---

## 7. Detailed Package Specifications

### 7.1 `pkg/zlayout` (Pure-Blood Flexbox + CSS Grid Layout, `caps: []`)
* Arena-backed `LayoutTree` with typed `NodeId(u32)` handles and dirty-subtree invalidation.
* `Style`: `Display` (`Flex`, `Grid`, `Block`, `None`), `FlexDirection`, `FlexWrap`, `JustifyContent`, `AlignItems`, `AlignSelf`, `Gap`, `Padding`, `Margin`, `Border`, `Position` (`Relative`, `Absolute`), `Size`/`MinSize`/`MaxSize` (`Px`, `Percent`, `Auto`, `Fr`), `AspectRatio`, `GridTrack` templates/spans, `ZIndex`.
* Pluggable intrinsic measurement callback (`measure: (NodeId, KnownSize) -> Size`) so `zlayout` has zero dependency on `zfont`.
* Deterministic `compute_layout(mut tree, root, viewport)` outputting `LayoutRect { x, y, w, h, content_w, content_h, overflow_x, overflow_y }` (overflow flags directly feed `zstudio_ir`'s `lint`).

### 7.2 `pkg/zfont` (Pure-Blood TrueType Font Parser, Outlines & SDF/MSDF, `caps: []`)
* Pure-Blood TrueType (`glyf`/`loca`) parser reading `[u8]` (`head`, `hhea`, `maxp`, `hmtx`, `cmap` formats 4 & 12, `kern`, `OS/2`, `name`). *(Spec Call: OpenType `CFF ` Type 2 charstrings deferred to v0.2.)*
* Exact quadratic/cubic Bezier `GlyphOutline` extraction for SVG path export, `zvector` rasterization, and `zcad` `text3d` extrusion.
* Text layout & measurement: wrapping, line height, tracking, alignment, baseline metrics, and **Anime.js-style `split_text(Lines | Words | Chars)`** returning positioned spans with stable semantic keys.
* Analytical coverage anti-aliased glyph rasterizer + single-channel SDF and multi-channel **MSDF** atlas generator.
* Embedded permissive fallback geometric sans font (public-domain/OFL subset compiled as `const` bytes) so text works out of the box with zero host font paths on Linux, macOS, Windows, and WASM32.

### 7.3 `pkg/zmedia` (100% Pure-Blood Containers, Encoders & Audio DSP, `caps: []`)
* **Zero external binaries (User Decision):** Every format below is encoded and muxed in 100% pure Blood:
  * **PNG** (bridging `pkg/image` / pure-Blood RGBA + zlib/deflate) & **APNG** (`acTL`/`fcTL`/`fdAT` full-alpha animated PNG).
  * **GIF89a** (median-cut palette quantization + Floyd-Steinberg/ordered dithering + pure-Blood LZW encoder + frame disposal/delay).
  * **Linear EXR** *(Spec Call: uncompressed & ZIP scanline float16/float32 in v0.1; PIZ wavelet deferred to v0.2)*.
  * **WAV** (PCM 16/24-bit & float32 read/write) & **FLAC** (via `pkg/flac`). *(Spec Call: WAV/FLAC input audio for beat-sync in v0.1; MP3/AAC/OGG decode deferred to v0.2.)*
  * **FFV1** lossless video frames (via `pkg/ffv1`) + pure-Blood **ISOBMFF (MP4/MOV) muxer**.
  * **Pure-Blood Baseline JPEG / MJPEG-in-MP4 Video Encoder (v0.1, User Decision):** Pure-Blood RGB→YCbCr, 8×8 DCT, quantization tables, Huffman coding, and MP4 (`ftyp`/`moov`/`trak`/`stbl`/`mdat`) muxing paired with PCM/FLAC audio tracks — playable natively by VLC/QuickTime/browsers/players with zero external tools. *(Pure-Blood Baseline H.264 intra/inter encoder is scheduled for v0.2 as a drop-in codec module inside `pkg/zmedia`.)*
* **Deterministic Audio Mixer & DSP:**
  * Sample-accurate multi-track mixer (gain envelopes, fades, stereo pan, ducking, peak limiter) integrated with `pkg/audio` & `pkg/audio.sfx`.
  * Radix-2 FFT / STFT spectral flux **onset & beat-grid / BPM detector**.
  * **ITU-R BS.1770-4** integrated LUFS + true-peak loudness meter + clipping/pop QA detector.

### 7.4 `pkg/zvector` (Pure-Blood 2D Vector Compositor, SVG Anim & Lottie, `caps: []`)
* **Primitives:** Rect (per-corner radii), Circle/Ellipse, Polygon/Star, Cubic/Quadratic Bezier Paths, Rich Text spans (`zfont`), Embedded Raster Images, Embedded 3D Stage plates (`zcad` MRT RGBA+Depth), Masks/Clips, Groups.
* **Styling & Compositing:** Solid/linear/radial/conic gradients, stroke width/cap/join/dash/miter, drop/inner shadows, box/Gaussian blur, color matrix & `.cube` LUT (`pkg/color`), Porter-Duff + AE-style blend modes (Normal, Multiply, Screen, Overlay, SoftLight, HardLight, Add, Difference, Exclusion, AlphaMatte, LumaMatte).
* **Anime.js v4 Vector Ops:** `drawable(path, start_t, end_t)` (arc-length stroke trim), `morph_to(path_a, path_b, t)` (automatic subpath alignment & cubic resampling), and `motion_path(path, t) -> (x, y, tangent_rad)`.
* **CPU Analytical Anti-Aliased Rasterizer:** Tile-based scanline/analytic-area coverage rasterizer parallelized with `par_for_chunks_mut` + SIMD, plus custom WGSL fragment shader fills/effects via `pkg/shader` CPU mode.
* **SVG & Lottie I/O:**
  * Static SVG import (via `pkg/svg`) & clean **SVG writer** (static + SMIL/CSS animated SVG).
  * **Lottie (Bodymovin) JSON** exporter & importer *(Spec Call: v0.1 cleanly round-trips ZStudio's vector subset — shapes, fills, strokes, transforms, trim paths, opacity, bezier keyframes — and **warns-and-skips** unsupported external Bodymovin features like JS expressions or 3D AE layers, surfacing structured warnings to `lint`)*.

### 7.5 `pkg/zcad` (Pure-Blood Sculta-Style Watertight 3D/CAD Kernel, `caps: []`)
* `@derive(std.SoA)` vertex/face/attribute tables + half-edge topology index (`PolySolid`) enforcing closed 2-manifold invariants.
* **Primitives:** `box`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear` (involute spur), `thread` (helical watertight), `extrude2d` (polygon + holes via earcut/CDT), `revolve` (lathe), `loft`, `sweep`/`tube`/`arc_tube`, `sheet`, `text3d` (via `zfont`).
* **Operations & Semantic Selectors:**
  * Robust CSG booleans (`add`, `cut`, `intersect`) with adaptive exact geometric predicates (Shewchuk-style `orient2d`/`orient3d`) and coplanar handling.
  * Features: `bevel(selector, width, segs)`, `shell(thickness, open_top)`, `extrude(selector, dist)`, `inset(selector, amt, depth)`, `subsurf(levels, crease)`, `mirror`, `array`, `radial`, `decimate` (manifold-preserving QEM), `deform` (`bend`, `twist`, `taper`).
  * **Semantic Selectors (never integer indices):** `vertical`, `horizontal`, `top`, `bottom`, `sides`, `top_rim`, `bottom_rim`, `outer_rim`, `sharp(angle)`, `all`.
  * Relational placement: `on(base)`, `align(axis, min|center|max, val)`, `align_z0(z)`.
* **Verification & Spatial Queries:**
  * `verify_manifold(solid) -> SolidReport { watertight, non_manifold_edges, open_edges, genus, volume, bbox }`.
  * `clearance(a, b) -> f64`, `section(part, z) -> Section2D`, pairwise contact/intersection graph for `lint`.
* **Materials, Rendering & Exporters:**
  * OpenPBR materials (`pkg/materials` + `NodeMaterial` procedural hooks via `pkg/shader` / `pkg/noise`).
  * **CPU Deterministic Studio Renderer:** Tiled software PBR rasterizer with shadow maps, 3-point/IBL studio lighting, SSAO, and MRT buffers (beauty RGBA, depth, normals, object ID) for ~ms headless previews and 2D/3D hybrid compositing (`quad | front | back | left | right | top | iso` + animated cameras).
  * **Dimensioned SVG Blueprint Renderer:** Orthographic hidden-line removal + auto dimension callouts.
  * **Exporters:** **GLB / glTF 2.0**, **STL** (binary/ASCII), **OBJ (+MTL)**, **3MF** (`pkg/zip` + `pkg/xml`), and **STEP (ISO 10303-21 AP214/AP242)** *(Spec Call: exact analytic B-Rep surfaces for un-booleaned primitives/extrusions/revolutions; clean watertight faceted planar B-Rep STEP faces after arbitrary CSG booleans/bevels in v0.1)*.

### 7.6 `pkg/zmotion` (Pure-Blood Timeline, Choreography & Recipes, `caps: []`)
* **Rational Integer Time:** Base `TICKS_PER_SEC = 141_120_000` (exact integer division for 24, 25, 30, 48, 50, 60, 120, 240 fps, NTSC `24000/1001` & `30000/1001`, and 44.1kHz/48kHz audio).
* **Anchored Timeline DAG:** Absolute (`0s`, `30f`), musical (`beat(4)`, `bar(2)`), and relative (`after("intro", -0.5s)`, `with("title", +0.2s)`) anchors resolved topologically; cycles fail `lint`.
* **Evaluators:** Keyframes (linear, cubic-bezier, hold, steps), physical springs (`pkg/motion`), **stagger grids** (`1D`/`2D`/`3D`, `from: start|center|end|index`), **additive track blending**, seeded procedural noise/wiggle (`pkg/noise`).
* **Style Contracts (`BRAND.md` / `MOTION.md`):** Structured Markdown parser -> typed `BrandKit` tokens (`$brand.accent`, `$brand.font_display`, `$motion.enter`, safe margins).
* **Shot Recipe Catalog (`SHOTBOOK`):** Parameterized, pure-Blood motion recipes (`title_kinetic`, `ui_deck_flyin`, `ui_25d_tilt`, `callout_pointer`, `split_compare`, `cad_turntable`, `cad_exploded_view`, `diagram_reveal`, `lower_third`, `outro_cta`) expanding into standard `zstudio_ir` sequences.

### 7.7 `pkg/zstudio_ir` & `pkg/zstudio_dsl` (Umbrella Core, `caps: []`)
* **Canonical Source of Truth & Override Patch Layer (User Decision):**
  * **`.zs` is the canonical source file** (preserving all user/agent macros `def`, list comprehensions, `_local` helpers, and `//` comments untouched).
  * **`.zs.overrides.json` is a non-destructive patch layer** keyed by stable semantic paths (e.g., `comp("main").seq("intro").node("headline").color`, `solid("flange").param("radius")`, `seq("main").start_offset`).
  * Both visual Studio GUI tweaks and interactive MCP property overrides write to `.zs.overrides.json` (and can optionally be promoted/baked into `.zs` on explicit request), while structural/procedural edits update `.zs`. `zstudio_ir` deterministically evaluates `Document = apply_overrides(compile(.zs), .zs.overrides.json)`.
* **Unified Command Bus & `tx` Persistence *(Spec Call)*:**
  * Every mutation (CLI, MCP, or Wave 4 Studio GUI) executes a typed `Command` enum via `apply_command(mut doc, cmd) -> CommandDelta`.
  * Copy-on-write snapshot stack (`checkpoint(tag)`, `rollback(tag)`, `undo`, `redo`, strict auto-rollback on lint/manifold failure).
  * Host apps persist commits atomically via `std.sys.Fs.write_atomic` alongside a lightweight `.zstudio/tx.journal` checkpoint/undo log so `tx rollback`/`undo` survives across CLI invocations and restarts. `pkg/watch` uses monotonic write-generation guards to avoid self-reload loops.
* **Pre-Render Static Linter (`lint`):** Catches timeline cycles, zero durations, text overflow/clipping (via `zlayout`), occluded/negative z-index layers, unresolved brand tokens/assets, non-manifold 3D solids (`WT!=ok`, `NM>0`), unintended solid intersections, Lottie skip warnings, and audio clipping/loudness violations.
* **Compact DSL & Grammar (`zstudio_dsl`):**
  * Parses `.zs` pipe & block syntax (scalars, `def` macros, `[... for i in range(n)]`, `_local` helpers, 3D pipes, 2D layout/vector blocks, anchored `seq` blocks, `recipe(...)` invocations).
  * Emits a **`<= 600`-token core spec** (`zstudio spec` + `--topic 2d|3d|motion|shaders|recipes|audio`) and a formal **EBNF/GBNF grammar** via `pkg/grammar`.

### 7.8 Host Applications (`apps/*`)
1. **`apps/zstudio_cli` (Wave 3B):** `zstudio eval`, `render`, `inspect`, `lint`, `tx`, `spec`, `recipes`, `mcp`, `studio` — supporting `--strict`, `--scene`, `--at`, `--frames start..end`, `--set key=val`, `--pick x,y`, `--view quad|iso|...`, `--out <paths...>`, `--json`.
2. **`apps/zstudio_mcp` (Wave 3B):** 5-tool MCP server over `pkg/mcp.stdio` (`eval`, `inspect`, `tx`, `lint`, `export`) targeting `<= 1,100` total schema tokens, returning compact delta-first diffs and supporting 1-turn build + verify + preview (`out: ["preview.png"]`).
3. **`apps/zstudio_ui` (Wave 4):** Native desktop Studio over `pkg/ui` + `pkg/ui.app` + `pkg/watch` (isolated `allow_ffi: true` + `allow_callbacks: ["blood_ui_live_relayout_cb"]`), plus a read-only `pkg/ui.web` WASM player/viewer. Live-reloads external agent edits in milliseconds; exposes 2D/3D viewport, timeline scrubber with beat grid, curve/token inspector, and `SHOTBOOK` workbench — dispatching exclusively through the Command Bus into `.zs.overrides.json`.

---

## 8. Multi-Agent Parallel Execution Waves (Helium Swarm)

* **Milestone 0 (Coordinator Gate):** Audit official Blood `0.0.24` `pkg/*` APIs (`blood pkg add` + `blood map --sig`), initialize MIT monorepo `workspace.blood`, and freeze shared handle/error/color conventions across `pkg/z*`.
* **Wave 1 (3 Parallel Helium Agents — Tier 0 `caps: []` Community Packages):**
  * Agent A: `pkg/zlayout`
  * Agent B: `pkg/zfont`
  * Agent C: `pkg/zmedia` (PNG, APNG, GIF89a, uncompressed/ZIP EXR, WAV, FLAC, FFV1, pure-Blood ISOBMFF MJPEG-in-MP4, FFT beat-sync, BS.1770-4 loudness)
* **Wave 2 (3 Parallel Helium Agents — Tier 1 `caps: []` Community Packages):**
  * Agent D: `pkg/zvector` (2D AA rasterizer, blend/masks, SVG draw/morph/motion-path, SVG + Lottie subset I/O)
  * Agent E: `pkg/zcad` (PolySolid half-edge, primitives, exact-predicate CSG booleans, semantic selectors, manifold/clearance/section, CPU PBR studio rasterizer, GLB/STL/OBJ/3MF/STEP + dimensioned SVG blueprints)
  * Agent F: `pkg/zmotion` (rational ticks, anchored timeline DAG, springs/staggers/additive, `BRAND.md`/`MOTION.md`, `SHOTBOOK` recipes)
* **Wave 3 (Headless Engine + CLI + MCP — End of Initial Vertical Delivery):**
  * Agent G: `pkg/zstudio_ir` (Unified IR, `.zs.overrides.json` patch merge, Command Bus, `tx` CoW + journal, `lint`, 2D+3D deterministic evaluator)
  * Agent H: `pkg/zstudio_dsl` (`.zs` parser/formatter, `<= 600`-token spec, `pkg/grammar` EBNF/GBNF)
  * Integration: `apps/zstudio_cli`, `apps/zstudio_mcp`, `skills/zstudio/SKILL.md`, cross-package integration tests, and showcase `examples/*`.
* **Wave 4 (Post-Headless — Human Studio GUI, GPU & Community Release):**
  * Agent I: `apps/zstudio_ui` (native desktop `pkg/ui` + `pkg/watch` live-reloading Studio + read-only WASM viewer)
  * Agent J: `pkg/gpu` hardware-accelerated backend + `blood-resource.json` / `awesome-blood` release prep (`blood check`, `blood lint`, `blood test`, WASM32 build checks, `v0.1.0` tag readiness).

---

## 9. What Is Left to the Builder

* Exact internal memory layouts, arena handle bit-packing, tile sizes for parallel CPU rasterization, and SIMD lane widths (`u8x32` / `f32x4`).
* Exact half-edge vs. indexed wing-edge struct internals in `zcad` (provided watertight invariants, semantic selectors, and all target exporters pass verification).
* Exact initial catalog of 20–30 built-in `SHOTBOOK` recipes (extensible via user recipe files).
* Exact panel geometry, keybindings, and dark/light tokens inside Wave 4 `zstudio_ui` (following `pkg/ui` idioms).
* Specific v0.2 codec roadmap details (pure-Blood Baseline H.264 encoder, WebP, OpenType `CFF `, analytic post-boolean STEP trimming).
