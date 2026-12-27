# ZStudio v0.1 Headless Engine & Community Package Suite — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended; parallel Gemini Helium subagents across acyclic waves) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build ZStudio v0.1 — six standalone, MIT-licensed, `caps: []` pure-Blood community packages (`zlayout`, `zfont`, `zmedia`, `zvector`, `zcad`, `zmotion`) plus the unified headless engine (`zstudio.ir`, `zstudio.dsl`), CLI (`zstudio-cli`), 5-tool MCP server (`zstudio-mcp`), agent `SKILL.md`, and 4 end-to-end showcase examples with zero external runtime binaries.

**Architecture:** Strictly acyclic 4-tier Blood `0.0.24` monorepo workspace (`workspace.blood`) using handle-indexed arenas and `@derive(std.SoA)` tables (zero-RC, no `dyn`, closed tagged `enum`s). Tier 0 (`zlayout`, `zfont`, `zmedia`) and Tier 1 (`zvector`, `zcad`, `zmotion`) are pure `caps: []` libraries testable offline on Linux x86-64-v3 and compilable to `wasm32`, enabling parallel Helium multi-agent execution across waves. Tier 2 (`zstudio.ir`, `zstudio.dsl`) unifies 2D/SVG/3D/motion/audio behind a canonical `.zs` source + non-destructive `.zs.overrides.json` patch layer, Command Bus, CoW `tx` checkpoints, and static `lint`; Tier 3 (`apps/zstudio-cli`, `apps/zstudio-mcp`) exposes thin host shells over the Command Bus. *(Wave 4 — native desktop `apps/zstudio-ui` + `pkg/gpu` — ships in a dedicated follow-on plan immediately after Wave 3 passes all gates.)*

**Tech Stack:** Blood `0.0.24` (`toolchain: "0.0.24"`), Blood `std` (`std.compress`, `std.json`, `std.SecureMap`, `std.tasks`, `std.simd`, `std.sys.*`), pure-Blood implementations across all `pkg/*` (zero FFmpeg/Chromium/C FFI).

**Spec:** [2026-12-27-zstudio-design.md](file:///home/aswin/programming/vscode/blood_projects/zstudio/docs/superpowers/specs/2026-12-27-zstudio-design.md)

---

## Global Constraints

- **Toolchain & License:** `toolchain: "0.0.24"` in `workspace.blood`; MIT `LICENSE` at repo root; single monorepo installable via `blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>`.
- **Zero External Binaries:** Zero FFmpeg, Chromium, Node.js, or C FFI anywhere in v0.1 (`caps: []` on all 8 packages under `pkg/`).
- **Blood `0.0.24` Language Laws:** No `dyn`, no associated types, no generic trait methods, no `/* */` comments, no `let mut`, no self-recursive inline structs (use `u32` arena handles or `Box<T>`), no `str.clear()` in pure code (use fresh `str` or `std.bytes.Bytes`), `std.SecureMap` for untrusted user/DSL string keys.
- **Community Package Hygiene:** Explicit `pub` on all exported items/fields and `priv` on internal helpers; zero `dbg(...)` in any `pkg/*` package; no `pub fn main()` inside library packages; bare package error names (`<pkg>.Error` with `kind: Error.Kind`, never `*Err`); spell out `Options`, `Config`, `Context`; kebab-case for `apps/*` package names and folders; `*_tests.blood` for sibling test files; `{"lexicon": true}` in `blood-lint.json`.
- **Canonical Editing & Determinism:** `.zs` is canonical (never flattened); interactive tweaks write to `.zs.overrides.json`. CPU reference rendering is strictly deterministic across thread counts (`std.tasks.par_map_dynamic`) and out-of-order frames.
- **Finish Gate per Task:** Every task must pass `blood test <pkg>`, `blood check <pkg>`, and `blood lint <pkg>` with zero errors; every `caps: []` library task must also verify `wasm32` build compatibility.

---

## Review Focus

Five real-world input classes and failure modes implied by the spec that could silently break users or agents if left untested (each is explicitly pinned to an owning task's test suite below):

1. **Coplanar / Grazing 3D CSG Booleans & Zero-Thickness Kisses (`Task 5 — pkg/zcad`):** Cutting a plate with a flush-height cylinder or joining two touching boxes with shared coplanar faces must never silently emit non-manifold edges or open boundaries; exact predicates must either produce a verified watertight solid (`WT=ok NM=0`) or fail cleanly in strict mode so `tx` auto-rolls back.
2. **Cyclic or Negative-Duration Relative Timeline Anchors (`Task 6 — pkg/zmotion` & `Task 7 — pkg/zstudio/ir`):** Mutual anchor cycles (`a: after("b")`, `b: after("a")`), missing anchor names, or negative offset pushes before tick `0` must fail deterministically during DAG resolution / `lint` with an actionable error instead of hanging, underflowing `u64`, or trapping.
3. **Hostile / Malformed Binary Inputs (`Task 2 — pkg/zfont`, `Task 3 — pkg/zmedia`, `Task 4 — pkg/zvector`):** Truncated TTF headers, out-of-bounds `loca`/`glyf` offsets, zero-dimension canvases, corrupt WAV headers, or Lottie JSON with unsupported AE expressions/3D layers must never trap with `bounds_check` or `integer_overflow`; parsers must return typed `Error` (or structured `LintWarning` for unsupported Lottie features).
4. **Override Patch Path Drift & Strict Auto-Rollback (`Task 7 — pkg/zstudio/ir` & `Task 9 — apps/zstudio-cli/mcp`):** Applying `.zs.overrides.json` after a `.zs` refactor renamed or removed a target node must surface a structured lint warning (never crash or silently drop edits), and a failing `eval(strict=true)` batch must leave both in-memory IR and on-disk `.zstudio/tx.journal` byte-identical to pre-call state.
5. **Text Overflow, Unicode Non-ASCII & Degenerate Layout Constraints (`Task 1 — pkg/zlayout` & `Task 2 — pkg/zfont`):** Zero-width containers, long unbroken tokens, multi-byte UTF-8 strings (`"é"`, `"日本語"`, `"—"`), and missing glyph fallback codepoints must never panic with `utf8_boundary` or infinite wrap loops, and must accurately set `overflow_x` / `overflow_y` flags for `lint`.

---

## Workspace File Map

```text
zstudio/
├── workspace.blood
├── blood-lint.json
├── blood-resource.json
├── LICENSE
├── README.md
├── skills/zstudio/SKILL.md
├── pkg/
│   ├── zlayout/          # Task 1 (Wave 1) — package.blood, src/{lib,style,tree,flex,grid,layout_tests}.blood
│   ├── zfont/            # Task 2 (Wave 1) — package.blood, src/{lib,ttf,outline,fallback,layout,raster,msdf,font_tests}.blood
│   ├── zmedia/           # Task 3 (Wave 1) — package.blood, src/{lib,png,apng,gif,exr,wav,jpeg,mp4,mixer,dsp,loudness,media_tests}.blood
│   ├── zvector/          # Task 4 (Wave 2) — package.blood, src/{lib,color,path,style,scene,anim,raster,svg,lottie,vector_tests}.blood
│   ├── zcad/             # Task 5 (Wave 2) — package.blood, src/{lib,math3,predicates,solid,primitives,selectors,csg,ops,query,material,raster3d,blueprint,export_mesh,export_step,cad_tests}.blood
│   ├── zmotion/          # Task 6 (Wave 2) — package.blood, src/{lib,time,easing,timeline,stagger,noise,brand,recipes,motion_tests}.blood
│   └── zstudio/
│       ├── ir/           # Task 7 (Wave 3) — package.blood, src/{lib,doc,overrides,cmd,tx,lint,eval,ir_tests}.blood
│       └── dsl/          # Task 8 (Wave 3) — package.blood, src/{lib,lexer,ast,parser,eval_dsl,format,spec_doc,dsl_tests}.blood
├── apps/
│   ├── zstudio-cli/      # Task 9 (Wave 3B) — package.blood, src/{main,journal,cli_tests}.blood
│   └── zstudio-mcp/      # Task 9 (Wave 3B) — package.blood, src/{main,server,mcp_tests}.blood
└── examples/
    ├── kinetic-promo/    # Task 9 (Wave 3B)
    ├── svg-morph-diagram/# Task 9 (Wave 3B)
    ├── cad-gearbox/      # Task 9 (Wave 3B)
    └── hybrid-product-film/ # Task 9 (Wave 3B)
```

---

## Wave Execution Schedule (Parallel Helium Subagents)

| Wave | Tasks | Parallelism | Gate Before Next Wave |
|---|---|---|---|
| **Milestone 0** | Task 0 | 1 Coordinator | `git status`, `blood check`, `blood lint` clean |
| **Wave 1 (Tier 0)** | Task 1 (`zlayout`), Task 2 (`zfont`), Task 3 (`zmedia`) | **3 parallel Helium agents** | All 3 pass `blood test`, `blood check`, `blood lint`, `wasm32` check |
| **Wave 2 (Tier 1)** | Task 4 (`zvector`), Task 5 (`zcad`), Task 6 (`zmotion`) | **3 parallel Helium agents** | All 3 pass `blood test`, `blood check`, `blood lint`, `wasm32` check |
| **Wave 3A (Tier 2)** | Task 7 (`zstudio.ir`), Task 8 (`zstudio.dsl`) | **2 sequential/pipelined Helium agents** (`dsl` consumes `ir` interfaces) | Both pass `blood test`, `blood check`, `blood lint` |
| **Wave 3B (Tier 3)** | Task 9 (`zstudio-cli`, `zstudio-mcp`, `SKILL.md`, `examples/*`) | **2 parallel Helium agents** (CLI+examples / MCP+SKILL) | Full workspace `blood check && blood lint && blood test` + real artifact renders verified |

---

## Tasks

### Task 0: Workspace Bootstrap, License, Metadata & Blood `0.0.24` Verification

**Files:**
- Create: `workspace.blood`
- Create: `blood-lint.json`
- Create: `blood-resource.json`
- Create: `LICENSE`
- Create: `README.md`
- Create: `.gitignore`

**Interfaces:**
- Produces: Initialized Git repository, `workspace.blood` (`toolchain: "0.0.24"`, `members: ["pkg/*", "pkg/zstudio/*", "apps/*", "examples/*"]` added progressively as packages are created so `blood check` stays green at every step), strict `blood-lint.json` (`{"lexicon": true}`), MIT `LICENSE`, and `awesome-blood` / `hol.org/blood` `blood-resource.json`.

- [ ] **Step 1: Initialize Git repo and root metadata files**
  Create MIT `LICENSE`, `.gitignore` (ignoring `target/`, `.zstudio/`, `*.png`, `*.mp4`, `*.gif`, `*.glb`, `*.step` outside test fixtures), `blood-lint.json` with `{"lexicon": true}`, `blood-resource.json` listing the 6 `pkg/z*` libraries + `zstudio` CLI/MCP, and `README.md` documenting installation (`blood pkg add github:<owner>/zstudio@v0.1.0 --path pkg/<name>`).
- [ ] **Step 2: Create initial `workspace.blood` and smoke-check Blood `0.0.24` toolchain**
  Create `workspace.blood` with `Workspace { toolchain: "0.0.24", members: [] }` (updated as each task adds its package) and verify `blood --version` reports `0.0.24`. Verify `std.compress` and `std.json` availability via `blood map --sig 'std.compress.*'` / `'std.json.*'` (or a tiny temporary check if outside a package) and confirm whether `wasm-ld` is present on host for `wasm32` target checks.
- [ ] **Step 3: Commit baseline workspace + approved design spec & plan**
  ```bash
  git init
  git add LICENSE .gitignore README.md blood-lint.json blood-resource.json workspace.blood docs/
  git commit -m "chore: bootstrap ZStudio MIT Blood 0.0.24 monorepo with design spec and plan"
  ```

---

### Task 1 (Wave 1 — Parallel): `pkg/zlayout` — Pure-Blood Flexbox + CSS Grid Layout Engine

**Files:**
- Create: `pkg/zlayout/package.blood` (`Package { name: "zlayout", version: "0.1.0", caps: [] }`)
- Create: `pkg/zlayout/README.md`
- Create: `pkg/zlayout/src/lib.blood` (`namespace zlayout`)
- Create: `pkg/zlayout/src/style.blood` (`namespace zlayout`)
- Create: `pkg/zlayout/src/tree.blood` (`namespace zlayout`)
- Create: `pkg/zlayout/src/flex.blood` (`namespace zlayout`)
- Create: `pkg/zlayout/src/grid.blood` (`namespace zlayout`)
- Create: `pkg/zlayout/src/layout_tests.blood` (`namespace zlayout`)
- Modify: `workspace.blood` (add `"pkg/zlayout"`)

**Interfaces:**
- Consumes: Blood `std` only (`caps: []`).
- Produces (`namespace zlayout`):
  - `@derive(Copy, Eq, Hash) pub struct NodeId { pub index: u32 }`
  - `@derive(Copy, Eq) pub enum Error.Kind { InvalidNode, CycleDetected, NonFiniteInput }` + `pub struct Error { pub kind: Error.Kind, pub node: NodeId }`
  - `@derive(Copy) pub enum Dimension { Auto, Px(f32), Percent(f32), Fr(f32) }`
  - `@derive(Copy) pub struct Edges { pub top: f32 = 0.0, pub right: f32 = 0.0, pub bottom: f32 = 0.0, pub left: f32 = 0.0 }`
  - `@derive(Copy, Eq) pub enum Display { Flex, Grid, Block, None }`
  - `@derive(Copy, Eq) pub enum FlexDirection { Row, RowReverse, Column, ColumnReverse }`
  - `@derive(Copy, Eq) pub enum FlexWrap { NoWrap, Wrap, WrapReverse }`
  - `@derive(Copy, Eq) pub enum Align { Start, Center, End, Stretch, SpaceBetween, SpaceAround, SpaceEvenly }`
  - `@derive(Copy, Eq) pub enum Position { Relative, Absolute }`
  - `pub struct Style` (display, direction, wrap, justify, align_items, align_self: `Option<Align>`, position, inset: `Edges`, width/height/min_width/min_height/max_width/max_height: `Dimension`, aspect_ratio: `Option<f32>`, flex_grow/flex_shrink: `f32`, flex_basis: `Dimension`, padding/margin/border: `Edges`, gap_x/gap_y: `f32`, grid_cols/grid_rows: `Vec<Dimension>`, grid_col_span/grid_row_span: `u32`, z_index: `i32`)
  - `@derive(Copy) pub struct KnownSize { pub width: Option<f32>, pub height: Option<f32> }`
  - `@derive(Copy) pub struct Size { pub width: f32, pub height: f32 }`
  - `@derive(Copy) pub struct Rect { pub x: f32, pub y: f32, pub width: f32, pub height: f32, pub content_width: f32, pub content_height: f32, pub overflow_x: bool, pub overflow_y: bool }`
  - `pub struct Tree` with:
    - `Tree.new() -> Tree`
    - `Tree.add_leaf(mut self, move style: Style) -> NodeId`
    - `Tree.add_node(mut self, move style: Style, children: [NodeId]) -> NodeId fails { Error }`
    - `Tree.set_style(mut self, id: NodeId, move style: Style) fails { Error }`
    - `Tree.append_child(mut self, parent: NodeId, child: NodeId) fails { Error }`
    - `Tree.is_dirty(self, id: NodeId) -> bool`
    - `Tree.rect(self, id: NodeId) -> Rect fails { Error }`
    - `Tree.compute(mut self, root: NodeId, viewport: Size) fails { Error }`
    - `Tree.compute_with(mut self, root: NodeId, viewport: Size, measure: (NodeId, KnownSize) -> Size) fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zlayout/src/layout_tests.blood`**
  Write unit tests asserting:
  1. `flex row justify and grow`: 3 children in a `300x100` row (`gap_x: 10`, `flex_grow: 1.0` on middle child, fixed `50` on ends) compute exact `x` and `width` (`0..50`, `60..240`, `250..300`).
  2. `flex column wrap and align`: wrapped items break cleanly onto a second line with exact `gap_y`.
  3. `css grid fr tracks and span`: 3-column grid (`Px(80)`, `Fr(1.0)`, `Fr(2.0)`) in `380px` yields widths `80`, `100`, `200`, and a `grid_col_span: 2` child spans columns 1+2 plus gap.
  4. `absolute positioning and intrinsic measure`: `compute_with` invokes `measure` on leaf nodes and resolves `Position.Absolute` insets without shifting sibling flex flow.
  5. `dirty subtree tracking`: mutating a leaf marks only its ancestor path dirty; after `compute`, `is_dirty` is `false`.
  6. **[Review Focus #5] degenerate zero-width overflow and non-finite input:** zero-width viewport (`0x100`) with a measured `120x24` text leaf sets `overflow_x == true` without trapping; `NaN`/`inf` width fails `Error { kind: .NonFiniteInput, .. }`; parent cycle fails `Error { kind: .CycleDetected, .. }`.
- [ ] **Step 2: Run `blood test pkg/zlayout` to verify failure**
  Expected: FAIL (missing definitions).
- [ ] **Step 3: Implement `pkg/zlayout` (`style.blood`, `tree.blood`, `flex.blood`, `grid.blood`, `lib.blood`)**
  Implement arena-backed `Tree`, dirty propagation, CSS Flexbox sizing/wrapping/alignment/distribution (`flex.blood`), CSS Grid track sizing (`Px`/`Percent`/`Fr`/`Auto`) and span placement (`grid.blood`), and overflow calculation (`content_width > inner_width`). Validate all inputs for finite values and cycle-free parent links. Zero `dbg()`, zero host caps.
- [ ] **Step 4: Run tests, check, lint, and WASM check**
  Run: `blood test pkg/zlayout && blood check pkg/zlayout && blood lint pkg/zlayout`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zlayout`**
  ```bash
  git add workspace.blood pkg/zlayout
  git commit -m "feat(zlayout): add pure-Blood Flexbox and CSS Grid layout package"
  ```

---

### Task 2 (Wave 1 — Parallel): `pkg/zfont` — Pure-Blood TrueType Parser, Outlines, `split_text` & SDF/MSDF

**Files:**
- Create: `pkg/zfont/package.blood` (`Package { name: "zfont", version: "0.1.0", caps: [] }`)
- Create: `pkg/zfont/README.md`
- Create: `pkg/zfont/src/lib.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/ttf.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/outline.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/fallback.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/layout.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/raster.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/msdf.blood` (`namespace zfont`)
- Create: `pkg/zfont/src/font_tests.blood` (`namespace zfont`)
- Modify: `workspace.blood` (add `"pkg/zfont"`)

**Interfaces:**
- Consumes: Blood `std` only (`caps: []`).
- Produces (`namespace zfont`):
  - `@derive(Copy, Eq) pub enum Error.Kind { Truncated, BadMagic, MissingTable, InvalidOffset, UnsupportedFormat, InvalidGlyph }` + `pub struct Error { pub kind: Error.Kind, pub offset: u64 }`
  - `@derive(Copy) pub enum PathCommand { MoveTo(f32, f32), LineTo(f32, f32), QuadTo(f32, f32, f32, f32), CubicTo(f32, f32, f32, f32, f32, f32), Close }`
  - `pub struct GlyphOutline { pub glyph_id: u16, pub advance: f32, pub lsb: f32, pub min_x: f32, pub min_y: f32, pub max_x: f32, pub max_y: f32, pub commands: Vec<PathCommand> }`
  - `@derive(Copy) pub struct FontMetrics { pub units_per_em: u16, pub ascender: i16, pub descender: i16, pub line_gap: i16 }`
  - `@derive(Copy, Eq) pub enum SplitMode { Lines, Words, Chars }`
  - `@derive(Copy, Eq) pub enum TextAlign { Left, Center, Right }`
  - `pub struct TextOptions { pub size_px: f32 = 32.0, pub line_height: f32 = 1.25, pub letter_spacing: f32 = 0.0, pub max_width: Option<f32> = .None, pub align: TextAlign = .Left }`
  - `pub struct PositionedGlyph { pub codepoint: u32, pub glyph_id: u16, pub x: f32, pub y: f32, pub advance: f32, pub line_index: u32, pub word_index: u32, pub char_index: u32 }`
  - `pub struct TextSpan { pub key: str, pub text: str, pub x: f32, pub y: f32, pub width: f32, pub height: f32, pub index: u32, pub glyphs: Vec<PositionedGlyph> }`
  - `pub struct TextLayout { pub width: f32, pub height: f32, pub line_count: u32, pub overflow_x: bool, pub glyphs: Vec<PositionedGlyph> }`
  - `pub struct GlyphBitmap { pub width: u32, pub height: u32, pub channels: u8, pub offset_x: i32, pub offset_y: i32, pub pixels: Vec<u8> }` (`channels: 1` for AA alpha or SDF, `channels: 3` for RGB MSDF)
  - `pub struct Font` with:
    - `Font.from_ttf(bytes: [u8]) -> Font fails { Error }`
    - `Font.builtin_sans() -> Font` (embedded geometric sans outlines covering ASCII 32..126 + `.notdef` box + basic symbols, zero external files)
    - `Font.metrics(self) -> FontMetrics`
    - `Font.glyph_id(self, codepoint: u32) -> u16`
    - `Font.kerning(self, left: u16, right: u16) -> i16`
    - `Font.outline(self, glyph_id: u16, size_px: f32) -> GlyphOutline fails { Error }`
    - `Font.layout_text(self, text: str, options: TextOptions) -> TextLayout`
    - `Font.split_text(self, text: str, mode: SplitMode, options: TextOptions) -> Vec<TextSpan>`
    - `Font.rasterize_alpha(self, glyph_id: u16, size_px: f32) -> GlyphBitmap fails { Error }`
    - `Font.rasterize_sdf(self, glyph_id: u16, size_px: f32, spread_px: f32) -> GlyphBitmap fails { Error }`
    - `Font.rasterize_msdf(self, glyph_id: u16, size_px: f32, spread_px: f32) -> GlyphBitmap fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zfont/src/font_tests.blood`**
  Write tests asserting:
  1. `builtin_sans outlines and raster`: `Font.builtin_sans()` returns non-empty `GlyphOutline` for `'A'..'Z'`, `'a'..'z'`, `'0'..'9'`, and `rasterize_alpha` produces non-zero coverage inside stroke pixels and `0` on outer border.
  2. `synthetic valid ttf round-trip`: construct a minimal valid in-memory TrueType binary (`sfnt`, `head`, `hhea`, `maxp`, `hmtx`, `cmap` format 4, `loca`, `glyf` with a simple triangle glyph + compound glyph) and verify `Font.from_ttf` parses `units_per_em`, `glyph_id`, `advance`, and exact `QuadTo`/`LineTo` outline points.
  3. `split_text lines words chars`: `"Hello World\nZStudio"` splits into 2 `Lines`, 3 `Words`, and 18 `Chars` with monotonically increasing positions and deterministic keys (`"line_0"`, `"word_0"`, `"char_0"`).
  4. `sdf and msdf distance fields`: `rasterize_sdf` and `rasterize_msdf` produce center pixel `> 128` (inside glyph), corner pixel `< 128` (outside glyph), and `channels == 1` / `channels == 3` respectively.
  5. **[Review Focus #3 & #5] hostile TTF binaries & UTF-8 / zero-width wrapping:** truncated bytes (`[]`, `b"\x00\x01"`), corrupt table offsets exceeding file length, and `OTTO` (CFF) magic return typed `Error` (`.Truncated`, `.InvalidOffset`, `.UnsupportedFormat`) without trapping; multi-byte UTF-8 `"Café 日本語 — Z"` with `max_width: .Some(0.0)` and `.Some(40.0)` wraps cleanly using `.notdef` fallback for unmapped codepoints without `utf8_boundary` traps and sets `overflow_x == true` on oversized tokens.
- [ ] **Step 2: Run `blood test pkg/zfont` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zfont` (`ttf.blood`, `outline.blood`, `fallback.blood`, `layout.blood`, `raster.blood`, `msdf.blood`, `lib.blood`)**
  Implement bounds-checked big-endian TTF reader (`head`, `hhea`, `maxp`, `hmtx`, `cmap` format 4 & 12, `kern` format 0, `loca` short/long, `glyf` simple + composite glyphs with recursion depth cap `<= 16`), embedded clean geometric sans outline font (`fallback.blood` using exact closed vector contours for printable ASCII + punctuation + `.notdef`), UTF-8 `.chars()` word/line wrapping & `split_text`, analytical scanline AA coverage rasterizer, exact signed-distance SDF evaluator, and 3-channel edge-colored MSDF generator.
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zfont && blood check pkg/zfont && blood lint pkg/zfont`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zfont`**
  ```bash
  git add workspace.blood pkg/zfont
  git commit -m "feat(zfont): add pure-Blood TrueType parser, outlines, split_text, and SDF/MSDF package"
  ```

---

### Task 3 (Wave 1 — Parallel): `pkg/zmedia` — 100% Pure-Blood PNG, APNG, GIF89a, EXR, WAV, MJPEG-in-MP4 & Audio DSP

**Files:**
- Create: `pkg/zmedia/package.blood` (`Package { name: "zmedia", version: "0.1.0", caps: [] }`)
- Create: `pkg/zmedia/README.md`
- Create: `pkg/zmedia/src/lib.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/png.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/apng.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/gif.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/exr.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/wav.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/jpeg.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/mp4.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/mixer.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/dsp.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/loudness.blood` (`namespace zmedia`)
- Create: `pkg/zmedia/src/media_tests.blood` (`namespace zmedia`)
- Modify: `workspace.blood` (add `"pkg/zmedia"`)

**Interfaces:**
- Consumes: Blood `std` (`std.compress`, `std.bytes`, `std.math`) only (`caps: []`).
- Produces (`namespace zmedia`):
  - `@derive(Copy, Eq) pub enum Error.Kind { InvalidDimensions, BufferMismatch, Truncated, BadHeader, UnsupportedFormat, EmptySequence, InvalidParameter }` + `pub struct Error { pub kind: Error.Kind, pub detail: str = "" }`
  - `pub struct ImageRgba { pub width: u32, pub height: u32, pub pixels: Vec<u8> }` (row-major RGBA8, `pixels.len() == width * height * 4`)
  - `pub struct ImageRgbaF32 { pub width: u32, pub height: u32, pub pixels: Vec<f32> }` (linear float RGBA for EXR)
  - `pub struct AudioBuffer { pub sample_rate: u32, pub channels: u16, pub samples: Vec<f32> }` (interleaved `-1.0..1.0`)
  - `@derive(Copy, Eq) pub enum ExrCompression { None, Zip }`
  - `@derive(Copy, Eq) pub enum WavFormat { Pcm16, Pcm24, Float32 }`
  - `pub struct Mp4Options { pub fps_num: u32 = 30, pub fps_den: u32 = 1, pub jpeg_quality: u8 = 88 }`
  - `pub struct AudioTrack { pub start_sample: u64, pub gain: f32 = 1.0, pub pan: f32 = 0.0, pub fade_in_samples: u64 = 0, pub fade_out_samples: u64 = 0, pub buffer: AudioBuffer }`
  - `pub struct BeatAnalysis { pub bpm: f64, pub onset_seconds: Vec<f64>, pub beat_seconds: Vec<f64> }`
  - `@derive(Copy) pub struct LoudnessReport { pub integrated_lufs: f64, pub true_peak_dbtp: f64, pub clipped_samples: u64, pub pop_events: u64 }`
  - Functions:
    - `encode_png(img: ImageRgba) -> Vec<u8> fails { Error }` & `decode_png(bytes: [u8]) -> ImageRgba fails { Error }`
    - `encode_apng(frames: [ImageRgba], delay_num: u16, delay_den: u16, loops: u32) -> Vec<u8> fails { Error }`
    - `encode_gif(frames: [ImageRgba], delay_cs: u16, loops: u16) -> Vec<u8> fails { Error }`
    - `encode_exr(img: ImageRgbaF32, compression: ExrCompression) -> Vec<u8> fails { Error }`
    - `encode_wav(audio: AudioBuffer, format: WavFormat) -> Vec<u8> fails { Error }` & `decode_wav(bytes: [u8]) -> AudioBuffer fails { Error }`
    - `encode_flac(audio: AudioBuffer) -> Vec<u8> fails { Error }` & `decode_flac(bytes: [u8]) -> AudioBuffer fails { Error }` (pure-Blood lossless FLAC stream/verbatim+fixed-LPC frames or wrapping verified official `pkg/flac` if cached in Task 0)
    - `encode_ffv1_frame(img: ImageRgba) -> Vec<u8> fails { Error }` (lossless FFV1 intra frame — wrapping verified official `pkg/ffv1` if cached in Task 0, or pure-Blood RFC 9043 v3 lossless frame writer)
    - `encode_jpeg(img: ImageRgba, quality: u8) -> Vec<u8> fails { Error }`
    - `encode_mp4_mjpeg(frames: [ImageRgba], audio: Option<AudioBuffer>, options: Mp4Options) -> Vec<u8> fails { Error }`
    - `mix_tracks(tracks: [AudioTrack], sample_rate: u32, total_samples: u64) -> AudioBuffer fails { Error }`
    - `detect_beats(audio: AudioBuffer) -> BeatAnalysis fails { Error }`
    - `measure_loudness(audio: AudioBuffer) -> LoudnessReport fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zmedia/src/media_tests.blood`**
  Write tests asserting:
  1. `png encode and decode roundtrip`: 16×16 gradient+alpha `ImageRgba` encodes with valid PNG signature `\x89PNG\r\n\x1a\n` + CRC32 chunks and decodes pixel-identically.
  2. `apng and gif89a animation headers`: 3-frame sequence emits valid `acTL`/`fcTL`/`fdAT` chunks for APNG and valid `GIF89a` + NETSCAPE2.0 loop + LZW blocks + `0x3B` trailer for GIF89a.
  3. `exr uncompressed and zip`: 8×8 linear HDR `ImageRgbaF32` (with values `> 1.0`) encodes valid OpenEXR magic `0x76, 0x2F, 0x31, 0x01` in both `.None` and `.Zip` modes.
  4. `wav roundtrip`: 48kHz stereo sine wave round-trips accurately in `Pcm16`, `Pcm24`, and `Float32`.
  5. `jpeg and mp4 mjpeg container`: 32×32 3-frame sequence + optional WAV audio emits valid JPEG `FFD8..FFD9` and ISOBMFF MP4 containing `ftyp`, `moov`, `mvhd`, `trak`, `stbl` (`stsd` with `mp4v`/`jpeg` + `lpcm`/`sowt` audio when present, `stts`, `stsz`, `stco`), and `mdat` with exact box size sums matching total file length.
  6. `beat detection and BS.1770-4 loudness`: synthetic 120 BPM click track (`48000` Hz, impulses every `0.5s`) reports `bpm` within `116.0..124.0` and detects onsets near `0.5s`, `1.0s`, `1.5s`; full-scale `-14 LUFS` calibrated 1kHz sine measures `integrated_lufs` within `-15.5..-12.5` and detects clipping when amplitude exceeds `1.0`.
  7. **[Review Focus #3] hostile / degenerate media inputs:** `0x0` image, mismatched `pixels.len()`, empty frame slice, truncated PNG/WAV headers, and `fps_den == 0` return typed `Error` without trapping.
- [ ] **Step 2: Run `blood test pkg/zmedia` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zmedia` modules**
  Implement IEEE CRC32 + Adler32 + zlib wrapper (over `std.compress` deflate/zlib or pure-Blood stored/deflate if needed), PNG encoder/decoder (filters None/Sub/Up/Paeth), APNG, GIF89a (median-cut 256-color quantizer + Floyd-Steinberg dithering + variable-width LZW), OpenEXR scanline writer (half-float IEEE 754 f32→f16 + uncompressed/ZIP), WAV R/W, pure-Blood Baseline JPEG encoder (RGB→YCbCr, 8×8 forward DCT, standard luminance/chrominance quantization + zigzag + Annex K Huffman tables + byte stuffing), pure-Blood ISOBMFF MP4 muxer (exact 32-bit/64-bit box sizing + sample tables), deterministic audio mixer, Radix-2 FFT + spectral-flux onset/autocorrelation BPM estimator, and ITU-R BS.1770-4 K-weighting biquad filter + gated LUFS + true-peak detector.
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zmedia && blood check pkg/zmedia && blood lint pkg/zmedia`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zmedia`**
  ```bash
  git add workspace.blood pkg/zmedia
  git commit -m "feat(zmedia): add pure-Blood PNG/APNG/GIF/EXR/WAV/MJPEG-MP4 and audio DSP package"
  ```

---

### Task 4 (Wave 2 — Parallel): `pkg/zvector` — Pure-Blood 2D AA Rasterizer, Blend/Masks, SVG Anim & Lottie

**Files:**
- Create: `pkg/zvector/package.blood` (`Package { name: "zvector", version: "0.1.0", caps: [], deps: [zlayout, zfont, zmedia] }`)
- Create: `pkg/zvector/README.md`
- Create: `pkg/zvector/src/lib.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/color.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/path.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/style.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/scene.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/anim.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/raster.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/svg.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/lottie.blood` (`namespace zvector`)
- Create: `pkg/zvector/src/vector_tests.blood` (`namespace zvector`)
- Modify: `workspace.blood` (add `"pkg/zvector"`)

**Interfaces:**
- Consumes: `zlayout.{Tree, Style, Rect, Size, NodeId}`, `zfont.{Font, PathCommand, TextOptions, SplitMode}`, `zmedia.ImageRgba`.
- Produces (`namespace zvector`):
  - `@derive(Copy, Eq) pub enum Error.Kind { InvalidPath, InvalidSvg, InvalidLottie, InvalidCanvas, InvalidNode }` + `pub struct Error { pub kind: Error.Kind, pub detail: str = "" }`
  - `@derive(Copy) pub struct Color { pub r: f32, pub g: f32, pub b: f32, pub a: f32 }` (display sRGB `0..1` with `from_hex`, `to_rgba8`, `lerp`)
  - `@derive(Copy) pub struct Transform2D { pub a: f32 = 1.0, pub b: f32 = 0.0, pub c: f32 = 0.0, pub d: f32 = 1.0, pub tx: f32 = 0.0, pub ty: f32 = 0.0 }`
  - `pub struct VectorPath { pub commands: Vec<zfont.PathCommand> }` + helpers `rect`, `rounded_rect`, `circle`, `ellipse`, `polygon`, `star`, `from_svg_d`, `to_svg_d`
  - `@derive(Copy) pub struct MotionSample { pub x: f32, pub y: f32, pub tangent_rad: f32 }`
  - Anime.js v4 vector ops:
    - `drawable(path: VectorPath, start_t: f32, end_t: f32) -> VectorPath`
    - `morph_to(from: VectorPath, to: VectorPath, t: f32) -> VectorPath`
    - `motion_path(path: VectorPath, t: f32) -> MotionSample`
  - `@derive(Copy, Eq) pub enum BlendMode { Normal, Multiply, Screen, Overlay, SoftLight, HardLight, Add, Difference, Exclusion, AlphaMatte, LumaMatte }`
  - `pub enum Paint { Solid(Color), LinearGradient { x0: f32, y0: f32, x1: f32, y1: f32, stops: Vec<(f32, Color)> }, RadialGradient { cx: f32, cy: f32, r: f32, stops: Vec<(f32, Color)> }, ConicGradient { cx: f32, cy: f32, start_angle: f32, stops: Vec<(f32, Color)> } }`
  - `pub struct StrokeStyle`, `pub struct ShadowStyle`, `pub struct LayerEffect` (`BoxBlur`, `GaussianBlur`, `DropShadow`, `ColorMatrix`)
  - `pub struct Canvas2D` (width, height, background: `Color`, flat node arena of `Group`, `Shape`, `Text`, `RasterPlate`, `ClipMask`)
  - `render_rgba(canvas: Canvas2D) -> zmedia.ImageRgba fails { Error }` (CPU analytical AA tile rasterizer)
  - `export_svg(canvas: Canvas2D) -> str` & `export_animated_svg(frames: [(f64, Canvas2D)], duration_s: f64) -> str`
  - `import_svg(svg_text: str) -> Canvas2D fails { Error }`
  - `pub struct LottieWarning { pub path: str, pub reason: str }` + `pub struct LottieImport { pub canvas: Canvas2D, pub fps: f64, pub duration_frames: f64, pub warnings: Vec<LottieWarning> }`
  - `export_lottie(canvas: Canvas2D, fps: f64, duration_frames: f64) -> str` & `import_lottie(json_text: str) -> LottieImport fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zvector/src/vector_tests.blood`**
  Write tests asserting:
  1. `analytical AA circle and rounded rect`: rendering a centered red circle on transparent background produces solid red center, smooth anti-aliased edge alpha (`0 < a < 255`), and exact symmetry across quadrants.
  2. `blend modes and clip mask`: `Multiply`, `Screen`, `Add`, and `AlphaMatte` produce exact expected RGB values on overlapping rectangles.
  3. `drawable morph_to and motion_path`: `drawable(line_100px, 0.25, 0.75)` trims to exact `25..75`; `morph_to(square, circle, 0.5)` produces valid closed interpolated path; `motion_path(quarter_arc, 0.5)` matches `45°` position and tangent within `1e-2`.
  4. `svg roundtrip and animated svg`: `export_svg` emits valid `<svg>` with `<path>`, `<linearGradient>`, `<text>`; `import_svg` parses it back and renders matching pixels; `export_animated_svg` emits SMIL `<animate>` tags.
  5. **[Review Focus #3] Lottie roundtrip and warn-and-skip:** `export_lottie` -> `import_lottie` preserves vector shapes, fills, strokes, and transforms; importing a Lottie JSON containing an unsupported JS expression (`"x": "wiggle(2,10)"`) and `"ddd": 1` 3D layer succeeds with `warnings.len() >= 2` instead of crashing; invalid JSON fails `Error { kind: .InvalidLottie, .. }`.
- [ ] **Step 2: Run `blood test pkg/zvector` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zvector` modules**
  Implement adaptive Bezier flattening, arc-length parameterization (`drawable`, `motion_path`), cubic-resampled subpath morphing (`morph_to`), exact signed-area analytical scanline AA rasterizer (parallelized across horizontal bands/tiles when `Tasks` available, sequential pure path for `caps: []`), separable Gaussian/box blur, Porter-Duff + AE blend modes, SVG parser/serializer (basic shapes, `<path d>`, `<g>`, `<defs>` gradients, transforms), and Lottie JSON subset reader/writer via `std.json`.
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zvector && blood check pkg/zvector && blood lint pkg/zvector`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zvector`**
  ```bash
  git add workspace.blood pkg/zvector
  git commit -m "feat(zvector): add pure-Blood 2D AA rasterizer, vector ops, SVG, and Lottie package"
  ```

---

### Task 5 (Wave 2 — Parallel): `pkg/zcad` — Pure-Blood Sculta-Style Watertight 3D/CAD Kernel

**Files:**
- Create: `pkg/zcad/package.blood` (`Package { name: "zcad", version: "0.1.0", caps: [], deps: [zfont, zmedia] }`)
- Create: `pkg/zcad/README.md`
- Create: `pkg/zcad/src/lib.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/math3.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/predicates.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/solid.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/primitives.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/selectors.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/csg.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/ops.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/query.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/material.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/raster3d.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/blueprint.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/export_mesh.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/export_step.blood` (`namespace zcad`)
- Create: `pkg/zcad/src/cad_tests.blood` (`namespace zcad`)
- Modify: `workspace.blood` (add `"pkg/zcad"`)

**Interfaces:**
- Consumes: `zfont.{Font, GlyphOutline}`, `zmedia.ImageRgba`.
- Produces (`namespace zcad`):
  - `@derive(Copy, Eq) pub enum Error.Kind { InvalidParameter, NonManifold, DegenerateGeometry, BooleanFailed, EmptySelection, InvalidMesh }` + `pub struct Error { pub kind: Error.Kind, pub detail: str = "" }`
  - `@derive(Copy) pub struct Vec3 { pub x: f64, pub y: f64, pub z: f64 }` + `Mat4`, `BBox3`
  - `pub struct Material { pub name: str, pub color: [f32; 4], pub metallic: f32 = 0.0, pub roughness: f32 = 0.5, pub emissive: [f32; 3] = [0.0, 0.0, 0.0], pub emissive_strength: f32 = 1.0, pub transmission: f32 = 0.0, pub ior: f32 = 1.5, pub double_sided: bool = false }`
  - `@derive(Copy, Eq) pub enum Selector { Vertical, Horizontal, Top, Bottom, Sides, TopRim, BottomRim, OuterRim, Sharp(u32), All }` (sharp angle in degrees)
  - `@derive(Copy, Eq) pub enum Axis { X, Y, Z }`
  - `@derive(Copy, Eq) pub enum AlignMode { Min, Center, Max }`
  - `@derive(Copy, Eq) pub enum DeformKind { Bend, Twist, Taper }`
  - `@derive(Copy, Eq) pub enum ViewPreset { Quad, Front, Back, Left, Right, Top, Iso }`
  - `@derive(Copy) pub struct SolidReport { pub watertight: bool, pub non_manifold_edges: u64, pub open_edges: u64, pub vertex_count: u64, pub face_count: u64, pub genus: i64, pub volume: f64, pub bbox: BBox3 }`
  - `pub struct Section2D { pub z: f64, pub loops: Vec<Vec<(f64, f64)>>, pub area: f64 }`
  - `pub struct PolySolid` (SoA vertex/face tables + per-face material index + analytic B-Rep provenance tag `AnalyticSource` for un-booleaned primitives/extrusions/revolutions)
  - `pub struct Scene3D { pub units: str, pub parts: Vec<(str, PolySolid)>, pub materials: Vec<Material> }`
  - Primitives: `box_solid`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `tube`, `arc_tube`, `sheet`, `text3d`
  - Ops: `translate`, `rotate_deg`, `scale_xyz`, `place_on`, `align`, `align_z0`, `csg_union`, `csg_cut`, `csg_intersect`, `bevel`, `shell`, `extrude_faces`, `inset_faces`, `subsurf`, `mirror`, `array_linear`, `array_radial`, `decimate`, `deform`
  - Queries: `verify_manifold(s: PolySolid) -> SolidReport`, `clearance(a: PolySolid, b: PolySolid) -> f64`, `section(s: PolySolid, z: f64) -> Section2D`, `contact_graph(scene: Scene3D) -> Vec<(str, str, f64)>`
  - Render & Blueprint:
    - `pub struct FrameMrt { pub rgba: zmedia.ImageRgba, pub depth: Vec<f32>, pub normals: Vec<f32>, pub object_id: Vec<u32> }`
    - `render_studio(scene: Scene3D, width: u32, height: u32, view: ViewPreset) -> FrameMrt fails { Error }`
    - `render_camera(scene: Scene3D, width: u32, height: u32, eye: Vec3, target: Vec3, up: Vec3, fov_deg: f64) -> FrameMrt fails { Error }`
    - `render_blueprint_svg(scene: Scene3D, width: f64, height: f64) -> str`
  - Exporters: `export_stl_binary`, `export_obj`, `export_glb`, `export_3mf`, `export_step`

- [ ] **Step 1: Write failing tests in `pkg/zcad/src/cad_tests.blood`**
  Write tests asserting:
  1. `all primitives watertight with accurate volume`: `box_solid(2,3,4)` has `watertight == true`, `non_manifold_edges == 0`, `genus == 0`, `volume` within `24.0 ± 1e-6`; `cyl`, `sphere`, `torus` (`genus == 1`), `pipe` (`genus == 1`), `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `arc_tube`, `text3d` all pass `verify_manifold` with `WT=ok NM=0`.
  2. `semantic selectors bevel shell and flange`: box beveled with `Selector.Vertical`, hollowed with `shell(0.15, true)` stays watertight; 5-hole mounting flange (`box | cut(cyl)` batch) matches `section(flange, 0.0)` loop count == `6` (1 outer + 5 inner holes).
  3. **[Review Focus #1] coplanar and grazing CSG booleans:** cutting a `z: 0..1` box with an exact flush `z: 0..1` cylinder and unioning two face-kissing boxes either return a strictly watertight solid (`watertight == true && non_manifold_edges == 0`) or return `.Err(Error { kind: .BooleanFailed, .. })` — NEVER silently returning a non-manifold mesh.
  4. `spatial queries`: `clearance(box_at_0, box_at_3)` returns `1.0 ± 1e-5`; `place_on(top_box, base_box)` yields `clearance == 0.0 ± 1e-6`.
  5. `exporters`: `export_glb` starts with `glTF` magic (`0x46546C67`), valid version `2`, JSON+BIN chunks; `export_stl_binary` matches `84 + 50 * tri_count` bytes; `export_3mf` emits valid ZIP (`PK\x03\x04`) containing `3D/3dmodel.model`; `export_step` emits valid `ISO-10303-21;` with `CYLINDRICAL_SURFACE` for an un-booleaned `cyl` and valid `CLOSED_SHELL` faceted `ADVANCED_FACE`s for a CSG boolean result.
  6. `studio MRT renderer and blueprint SVG`: `render_studio(..., .Quad)` produces non-empty shaded RGBA + valid finite depth buffer + non-zero `object_id` hits; `render_blueprint_svg` emits valid `<svg>` with orthographic projections and dimension text.
- [ ] **Step 2: Run `blood test pkg/zcad` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zcad` modules**
  Implement exact 2D/3D Shewchuk-style adaptive predicates (`predicates.blood`), SoA indexed `PolySolid` + half-edge verification (`solid.blood`), exact primitives (`primitives.blood`), semantic edge/face classifiers (`selectors.blood`), robust BSP/coplanar-aware CSG boolean kernel with post-boolean manifold repair & strict verification (`csg.blood`), modeling ops (`ops.blood`), BVH-accelerated exact triangle-triangle `clearance` & plane-mesh `section` (`query.blood`), OpenPBR CPU tiled software rasterizer with shadow map + 3-point studio lighting + MRT buffers (`raster3d.blood`), orthographic hidden-line SVG projector with dimension callouts (`blueprint.blood`), binary STL/OBJ/glTF 2.0 GLB/pure-Blood ZIP 3MF (`export_mesh.blood`), and ISO 10303-21 STEP AP214/AP242 writer (`export_step.blood`).
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zcad && blood check pkg/zcad && blood lint pkg/zcad`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zcad`**
  ```bash
  git add workspace.blood pkg/zcad
  git commit -m "feat(zcad): add pure-Blood watertight 3D/CAD kernel, CSG, studio rasterizer, and CAD exporters"
  ```

---

### Task 6 (Wave 2 — Parallel): `pkg/zmotion` — Pure-Blood Rational Timeline, Choreography, `BRAND.md` & `SHOTBOOK`

**Files:**
- Create: `pkg/zmotion/package.blood` (`Package { name: "zmotion", version: "0.1.0", caps: [], deps: [zmedia] }`)
- Create: `pkg/zmotion/README.md`
- Create: `pkg/zmotion/src/lib.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/time.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/easing.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/timeline.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/stagger.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/noise.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/brand.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/recipes.blood` (`namespace zmotion`)
- Create: `pkg/zmotion/src/motion_tests.blood` (`namespace zmotion`)
- Modify: `workspace.blood` (add `"pkg/zmotion"`)

**Interfaces:**
- Consumes: `zmedia.BeatAnalysis`.
- Produces (`namespace zmotion`):
  - `pub const TICKS_PER_SEC: u64 = 141_120_000`
  - `@derive(Copy, Eq, Ord) pub struct Tick { pub value: u64 }` + `FrameRate { pub num: u32, pub den: u32 }` (`fps_24`, `fps_30`, `fps_60`, `fps_2997`, `fps_23976`) + exact `Tick.from_seconds`, `Tick.from_frame`, `Tick.to_frame`, `Tick.to_seconds`
  - `@derive(Copy, Eq) pub enum Error.Kind { AnchorCycle, UnknownAnchor, NonPositiveDuration, NegativeStartTime, InvalidParameter, UnknownRecipe, InvalidBrandDoc }` + `pub struct Error { pub kind: Error.Kind, pub detail: str = "" }`
  - `pub enum Anchor { Absolute(Tick), Beat(f64), After { target: str, offset_ticks: i64 }, With { target: str, offset_ticks: i64 } }`
  - `pub struct SequenceSpec { pub name: str, pub start: Anchor, pub duration_ticks: u64 }`
  - `pub struct ResolvedSpan { pub name: str, pub start: Tick, pub end: Tick }`
  - `resolve_timeline(specs: [SequenceSpec], bpm: f64) -> Vec<ResolvedSpan> fails { Error }`
  - `@derive(Copy) pub enum Easing { Linear, Hold, InQuad, OutQuad, InOutQuad, InCubic, OutCubic, InOutCubic, InQuint, OutQuint, InOutQuint, InOutExpo, CubicBezier(f64, f64, f64, f64), Spring { stiffness: f64, damping: f64, mass: f64 }, Steps(u32) }`
  - `pub struct Keyframe { pub tick: Tick, pub value: f64, pub easing: Easing }`
  - `@derive(Copy, Eq) pub enum TrackBlend { Replace, Add }`
  - `pub struct Track { pub property: str, pub blend: TrackBlend = .Replace, pub keyframes: Vec<Keyframe> }`
  - `evaluate_tracks(tracks: [Track], tick: Tick, base: f64) -> f64`
  - `@derive(Copy, Eq) pub enum StaggerFrom { Start, Center, End, Index(u32) }`
  - `stagger_1d(count: u32, step_ticks: u64, from: StaggerFrom, easing: Easing) -> Vec<u64>`
  - `stagger_grid(cols: u32, rows: u32, step_ticks: u64, from: StaggerFrom) -> Vec<u64>`
  - `seeded_noise_1d(t: f64, seed: u64) -> f64` & `wiggle(t: f64, freq: f64, amp: f64, seed: u64) -> f64`
  - `pub struct BrandKit { pub name: str, pub colors: std.SecureMap<str, str>, pub fonts: std.SecureMap<str, str>, pub easings: std.SecureMap<str, Easing>, pub bpm: f64, pub safe_margin_px: f32 }`
  - `parse_brand_md(md: str) -> BrandKit fails { Error }`
  - `pub struct RecipeInfo { pub id: str, pub category: str, pub summary: str, pub params: Vec<str> }`
  - `pub struct RecipeExpansion { pub sequence: SequenceSpec, pub tracks: Vec<Track>, pub tags: Vec<str> }`
  - `list_recipes() -> Vec<RecipeInfo>` (at least 16 built-in recipes covering `title_kinetic`, `ui_deck_flyin`, `ui_25d_tilt`, `callout_pointer`, `split_compare`, `cad_turntable`, `cad_exploded_view`, `diagram_reveal`, `lower_third`, `outro_cta`, `stagger_grid_reveal`, `svg_line_draw`, `svg_shape_morph`, `beat_flash`, `metric_counter`, `chapter_card`)
  - `expand_recipe(id: str, name: str, start: Anchor, duration_ticks: u64, params: std.SecureMap<str, str>) -> RecipeExpansion fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zmotion/src/motion_tests.blood`**
  Write tests asserting:
  1. `exact rational ticks`: `24`, `30`, `60`, `120`, and `30000/1001` fps round-trip without drift across `10_000` frames; `TICKS_PER_SEC % 48000 == 0` and `TICKS_PER_SEC % 44100 == 0`.
  2. `anchored timeline topological resolution`: `intro` (`0..2s`), `body` (`after("intro", -0.5s)`, `3s`), `outro` (`after("body", 0s)`, `1s`) resolve to exact ticks `[0, 2s)`, `[1.5s, 4.5s)`, `[4.5s, 5.5s)` even when input specs are out of order.
  3. **[Review Focus #2] anchor cycles, missing anchors, negative start & zero duration:** mutual cycle `a -> b -> a` fails `.AnchorCycle`; unknown target fails `.UnknownAnchor`; `after("intro", -10s)` pushing start `< 0` fails `.NegativeStartTime` without `u64` underflow; `duration_ticks == 0` fails `.NonPositiveDuration`.
  4. `spring easing, additive tracks, and stagger grids`: spring reaches `~1.0` smoothly without NaN; two `.Add` tracks targeting `"x"` sum cleanly on top of base value; `stagger_grid(3, 3, 100, .Center)` gives center cell delay `0` and 4 symmetric corners identical max delay.
  5. `brand markdown parser and shotbook recipes`: `parse_brand_md` extracts `$brand.accent`, `$brand.font_display`, BPM, and easing curves; `list_recipes().len() >= 16` and `expand_recipe("cad_turntable", ...)` emits deterministic rotation keyframes (`0 -> 360`).
- [ ] **Step 2: Run `blood test pkg/zmotion` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zmotion` modules**
  Implement exact rational tick math, Kahn topological sort for anchored DAG with cycle/underflow checks, Newton-Raphson cubic-bezier solver + damped harmonic oscillator spring evaluator, additive multi-track evaluator, 1D/2D/3D stagger delay calculators, deterministic hash-based 1D/2D gradient noise & wiggle, structured Markdown `BRAND.md`/`MOTION.md` parser, and the `SHOTBOOK` recipe catalog.
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zmotion && blood check pkg/zmotion && blood lint pkg/zmotion`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zmotion`**
  ```bash
  git add workspace.blood pkg/zmotion
  git commit -m "feat(zmotion): add pure-Blood rational timeline, choreography, BRAND.md, and SHOTBOOK package"
  ```

---

### Task 7 (Wave 3A): `pkg/zstudio/ir` — Unified Scene+Timeline IR, Override Patch Layer, Command Bus, `tx`, `lint` & Hybrid 2D+3D Evaluator

**Files:**
- Create: `pkg/zstudio/ir/package.blood` (`Package { name: "zstudio.ir", version: "0.1.0", caps: [], deps: [zlayout, zfont, zmedia, zvector, zcad, zmotion] }`)
- Create: `pkg/zstudio/ir/src/lib.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/doc.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/overrides.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/cmd.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/tx.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/lint.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/eval.blood` (`namespace zstudio.ir`)
- Create: `pkg/zstudio/ir/src/ir_tests.blood` (`namespace zstudio.ir`)
- Modify: `workspace.blood` (add `"pkg/zstudio/ir"`)

**Interfaces:**
- Consumes: All 6 Tier 0/1 packages (`zlayout`, `zfont`, `zmedia`, `zvector`, `zcad`, `zmotion`).
- Produces (`namespace zstudio.ir`):
  - `@derive(Copy, Eq) pub enum Error.Kind { UnknownNode, UnknownComp, UnknownSolid, UnknownCheckpoint, StrictLintFailed, EvalFailed, InvalidOverride, EmptyHistory }` + `pub struct Error { pub kind: Error.Kind, pub detail: str = "" }`
  - `pub enum ParamValue { Number(f64), Text(str), Bool(bool), Color(zvector.Color), Vec3(zcad.Vec3) }`
  - `pub struct OverridePatch { pub version: u32 = 1, pub entries: std.SecureMap<str, ParamValue> }` (`to_json`, `from_json`)
  - `pub enum LayerKind { Group, Box, Path(zvector.VectorPath), Text { content: str, font_size: f32, split: Option<zfont.SplitMode> }, Image(str), Stage3D { solid_names: Vec<str>, camera_eye: zcad.Vec3, camera_target: zcad.Vec3, fov_deg: f64, view: Option<zcad.ViewPreset> }, RecipeRef { recipe_id: str, params: std.SecureMap<str, str> } }`
  - `pub struct Layer { pub name: str, pub layout: zlayout.Style, pub kind: LayerKind, pub fill: Option<zvector.Paint>, pub stroke: Option<zvector.StrokeStyle>, pub opacity: f32 = 1.0, pub blend: zvector.BlendMode = .Normal, pub tracks: Vec<zmotion.Track>, pub children: Vec<u32> }`
  - `pub struct Composition { pub name: str, pub width: u32, pub height: u32, pub fps: zmotion.FrameRate, pub duration_ticks: u64, pub background: zvector.Color, pub sequences: Vec<zmotion.SequenceSpec>, pub layers: Vec<Layer>, pub audio_tracks: Vec<zmedia.AudioTrack> }`
  - `pub struct Document { pub brand: zmotion.BrandKit, pub params: std.SecureMap<str, ParamValue>, pub solids: zcad.Scene3D, pub comps: Vec<Composition>, pub overrides: OverridePatch, pub revision: u64 }`
  - `pub enum Command { SetParam { key: str, value: ParamValue }, SetOverride { path: str, value: ParamValue }, ClearOverride { path: str }, UpsertSolid { name: str, solid: zcad.PolySolid }, DeleteSolid { name: str }, UpsertComp(Composition), AddSequence { comp: str, spec: zmotion.SequenceSpec }, SetBrand(zmotion.BrandKit), ReplaceDocument(Document) }`
  - `pub struct CommandDelta { pub revision: u64, pub changed_solids: Vec<str>, pub changed_comps: Vec<str>, pub stale_outputs: Vec<str>, pub summary: str }`
  - `pub struct TxSession` (`new`, `doc_view`, `apply(cmd, strict: bool) -> CommandDelta fails { Error }`, `apply_batch(cmds, strict: bool) -> CommandDelta fails { Error }`, `checkpoint(tag: str)`, `rollback(tag: str) fails { Error }`, `undo() fails { Error }`, `redo() fails { Error }`, `reset()`, `export_journal_json() -> str`, `import_journal_json(str) -> TxSession fails { Error }`)
  - `@derive(Copy, Eq) pub enum Severity { Error, Warning }` + `pub struct LintFinding { pub code: str, pub severity: Severity, pub path: str, pub message: str }`
  - `lint_document(doc: Document) -> Vec<LintFinding>`
  - `pub struct RenderResult { pub rgba: zmedia.ImageRgba, pub svg: Option<str>, pub mrt: Option<zcad.FrameMrt> }`
  - `render_frame(doc: Document, comp_name: str, tick: zmotion.Tick, include_svg: bool) -> RenderResult fails { Error }`
  - `render_sequence(doc: Document, comp_name: str, start_frame: u64, end_frame: u64) -> Vec<zmedia.ImageRgba> fails { Error }`
  - `render_audio(doc: Document, comp_name: str) -> zmedia.AudioBuffer fails { Error }`

- [ ] **Step 1: Write failing tests in `pkg/zstudio/ir/src/ir_tests.blood`**
  Write tests asserting:
  1. `hybrid 2D + Stage3D composition render`: a 2D composition containing a `Stage3D` layer (displaying a `zcad` colored box) overlaid with a `zfont` headline text renders deterministic RGBA pixels with both 3D shading and crisp 2D text on top; rendering frame 15 twice yields bit-identical pixel buffers.
  2. `non-destructive override patch roundtrip`: `SetOverride { path: "comp(main).layer(title).opacity", value: .Number(0.5) }` alters rendered output without mutating canonical base fields; `OverridePatch.to_json` -> `from_json` round-trips losslessly.
  3. **[Review Focus #2 & #4] static lint & stale override path drift & strict tx rollback:**
     - `lint_document` catches timeline anchor cycles, text overflow from `zlayout`, negative z-index behind opaque background, non-manifold solid, and an `.zs.overrides.json` path pointing to a renamed/deleted node (`STALE_OVERRIDE_PATH` warning, never crash).
     - `TxSession.apply_batch(..., strict: true)` with a lint error rolls back automatically so `doc_view().revision` and serialized journal are byte-identical to pre-call state; `checkpoint("v1")` -> mutate -> `rollback("v1")` -> `undo` -> `redo` all work and survive `export_journal_json` / `import_journal_json`.
- [ ] **Step 2: Run `blood test pkg/zstudio/ir` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zstudio/ir` modules**
  Implement `Document`, non-destructive `OverridePatch` resolver, `Command` application + compact delta computation (`CommandDelta`), copy-on-write snapshot history & JSON journal serialization (`tx.blood`), comprehensive `lint_document` (`lint.blood`), and unified 2D layout + 3D MRT plate compositing + animated property evaluation (`eval.blood`).
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zstudio/ir && blood check pkg/zstudio/ir && blood lint pkg/zstudio/ir`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zstudio/ir`**
  ```bash
  git add workspace.blood pkg/zstudio/ir
  git commit -m "feat(zstudio.ir): add unified Scene+Timeline IR, override patches, Command Bus, tx, lint, and evaluator"
  ```

---

### Task 8 (Wave 3A): `pkg/zstudio/dsl` — Compact `.zs` Pipe & Block DSL, `<= 600`-Token Spec & EBNF/GBNF Grammar

**Files:**
- Create: `pkg/zstudio/dsl/package.blood` (`Package { name: "zstudio.dsl", version: "0.1.0", caps: [], deps: [zstudio.ir, zlayout, zfont, zmedia, zvector, zcad, zmotion] }`)
- Create: `pkg/zstudio/dsl/src/lib.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/lexer.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/ast.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/parser.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/eval_dsl.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/format.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/spec_doc.blood` (`namespace zstudio.dsl`)
- Create: `pkg/zstudio/dsl/src/dsl_tests.blood` (`namespace zstudio.dsl`)
- Modify: `workspace.blood` (add `"pkg/zstudio/dsl"`)

**Interfaces:**
- Consumes: `zstudio.ir.{Document, Command, ParamValue, OverridePatch}`, `zcad`, `zvector`, `zmotion`, `zlayout`, `zfont`.
- Produces (`namespace zstudio.dsl`):
  - `@derive(Copy, Eq) pub enum Error.Kind { LexError, ParseError, EvalError, UnknownSymbol, TypeMismatch, DepthLimit }` + `pub struct Error { pub kind: Error.Kind, pub line: u32, pub col: u32, pub message: str }`
  - `pub struct Program` (parsed `.zs` AST supporting scalars, math expressions, `def name(p1, p2=default) = expr`, `[expr for i in range(...)]` comprehensions, `_local` helpers, 3D pipes `box(4,2,0.4) | bevel(vertical, 0.1) | cut(...) | mat(...)`, 2D `comp "main" 1920x1080 @30fps 4s { ... }`, anchored `seq "intro" 2s { ... }`, `seq "main" after("intro", -0.3s) 2s { ... }`, `stage3d(...)`, `text(...)`, `rect(...)`, `path(...)`, `recipe(...)`, `units("mm")`, `del("name")`)
  - `parse(source: str) -> Program fails { Error }`
  - `format(program: Program) -> str`
  - `compile_to_commands(source: str, base_params: std.SecureMap<str, zstudio.ir.ParamValue>) -> Vec<zstudio.ir.Command> fails { Error }`
  - `eval_into_session(mut session: zstudio.ir.TxSession, source: str, strict: bool) -> zstudio.ir.CommandDelta fails { Error, zstudio.ir.Error }`
  - `core_spec() -> str` (concise core language reference, strictly `<= 2,400` chars / `<= 600` tokens)
  - `topic_spec(topic: str) -> str fails { Error }` (`"2d" | "3d" | "motion" | "shaders" | "recipes" | "audio"`)
  - `gbnf_grammar() -> str` (valid GBNF grammar constraining LLM output to `.zs` syntax)

- [ ] **Step 1: Write failing tests in `pkg/zstudio/dsl/src/dsl_tests.blood`**
  Write tests asserting:
  1. `sculta-style 3D pipe script`: evaluate a parametric 5-hole mounting flange with `units("mm")`, scalar variables, `def ring(...)`, `[... for i in range(4)]`, `_hole = ...` (excluded from exported parts!), `bevel(vertical, 0.2)`, `cut(_hole, at=...)`, and `mat("steel", ...)`, producing a single watertight `flange` solid in `TxSession`.
  2. `2D + 3D anchored timeline script`: parse and evaluate a multi-sequence `.zs` composition with `comp "promo" 640x360 @30fps 3s`, `seq "intro" 1.5s`, `seq "hero" after("intro", -0.25s) 1.75s`, `stage3d("flange", view="iso")`, `text("ZStudio", split="words")`, and `recipe("title_kinetic", ...)`; verify frame 0 and frame 45 render cleanly.
  3. `spec budget and GBNF grammar`: `core_spec().len() <= 2400`; all 6 `topic_spec` topics return non-empty docs; `gbnf_grammar()` contains `root ::=`.
  4. `syntax errors report exact line and col` & `macro recursion depth limit` fails `.DepthLimit` instead of stack overflow.
- [ ] **Step 2: Run `blood test pkg/zstudio/dsl` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `pkg/zstudio/dsl` modules**
  Implement single-pass lexer (line/col tracking, `//` and `#` comments, strings, dimensions `1920x1080`, durations `2.5s`/`30f`, `@30fps`), recursive-descent parser with pipe operator `|` and comprehension grammar, bounded-depth evaluator emitting `zstudio.ir.Command`s, deterministic pretty-printer, `<= 600`-token `core_spec()` + topic specs, and formal `gbnf_grammar()`.
- [ ] **Step 4: Run tests, check, and lint**
  Run: `blood test pkg/zstudio/dsl && blood check pkg/zstudio/dsl && blood lint pkg/zstudio/dsl`
  Expected: All tests PASS, 0 errors, 0 lint warnings.
- [ ] **Step 5: Commit `pkg/zstudio/dsl`**
  ```bash
  git add workspace.blood pkg/zstudio/dsl
  git commit -m "feat(zstudio.dsl): add compact .zs DSL parser, evaluator, spec docs, and GBNF grammar"
  ```

---

### Task 9 (Wave 3B — Parallel): `apps/zstudio-cli`, `apps/zstudio-mcp`, `skills/zstudio/SKILL.md` & `examples/*`

**Files:**
- Create: `apps/zstudio-cli/package.blood` (`Package { name: "zstudio-cli", entry: "zstudio_cli.main", caps: [.Fs, .Stdio, .Env, .Clock, .Scheduler], deps: [zstudio.ir, zstudio.dsl, zmedia, zcad, zvector, zmotion] }`)
- Create: `apps/zstudio-cli/src/journal.blood` (`namespace zstudio_cli`)
- Create: `apps/zstudio-cli/src/main.blood` (`namespace zstudio_cli`)
- Create: `apps/zstudio-cli/src/cli_tests.blood` (`namespace zstudio_cli`)
- Create: `apps/zstudio-mcp/package.blood` (`Package { name: "zstudio-mcp", entry: "zstudio_mcp.main", caps: [.Fs, .Stdio, .Env, .Clock, .Scheduler], deps: [zstudio.ir, zstudio.dsl, zmedia, zcad, zvector, zmotion] }`)
- Create: `apps/zstudio-mcp/src/server.blood` (`namespace zstudio_mcp`)
- Create: `apps/zstudio-mcp/src/main.blood` (`namespace zstudio_mcp`)
- Create: `apps/zstudio-mcp/src/mcp_tests.blood` (`namespace zstudio_mcp`)
- Create: `skills/zstudio/SKILL.md`
- Create: `examples/kinetic-promo/{package.blood,src/main.blood,promo.zs,BRAND.md}`
- Create: `examples/svg-morph-diagram/{package.blood,src/main.blood,diagram.zs}`
- Create: `examples/cad-gearbox/{package.blood,src/main.blood,gearbox.zs}`
- Create: `examples/hybrid-product-film/{package.blood,src/main.blood,film.zs}`
- Modify: `workspace.blood` (add `apps/*` and `examples/*`)

**Interfaces:**
- Consumes: `zstudio.ir`, `zstudio.dsl`, `zmedia`, `zcad`, `zvector`, `zmotion`.
- Produces:
  - **`zstudio-cli` subcommands:**
    - `zstudio eval [--strict] [--json] [--set k=v] [--out path...] [--at t] [--view preset] [file.zs]` (reads stdin if no file; loads sibling `.zs.overrides.json` & `BRAND.md` if present; writes `.zstudio/tx.journal` atomically via `std.sys.Fs.write_atomic`)
    - `zstudio render <file.zs> --comp <name> [--at t | --frames a..b] [--set k=v] --out <path>` (dispatches `.png`, `.apng`, `.gif`, `.exr`, `.svg`, `.lottie.json`, `.wav`, `.mp4`, `.glb`, `.stl`, `.obj`, `.3mf`, `.step` purely in Blood)
    - `zstudio inspect <file.zs> [--part name] [--pick x,y] [--clearance a,b] [--section part,z] [--json]`
    - `zstudio lint <file.zs> [--json]`
    - `zstudio tx <checkpoint|rollback|undo|redo|reset> [tag]`
    - `zstudio spec [--topic 2d|3d|motion|shaders|recipes|audio | --gbnf]`
    - `zstudio recipes [--json]`
  - **`zstudio-mcp` JSON-RPC 2.0 stdio MCP server:**
    - Implements MCP `initialize`, `tools/list`, `tools/call` exposing **exactly 5 tools** (`eval`, `inspect`, `tx`, `lint`, `export`) with total schema size strictly `<= 4,400` chars (`<= 1,100` tokens), returning delta-first responses and supporting 1-turn `eval` + `out: ["preview.png", "part.glb"]` export.
  - **`skills/zstudio/SKILL.md`:** Concise, actionable agent skill mirroring Sculta/Remotion best practices (workflow, `.zs` quick reference, 5 MCP tools, `--strict` hygiene, verified recipes).
  - **4 Showcase Examples:** Each runs cleanly end-to-end producing real verified PNG, SVG, Lottie, GIF, MP4 (MJPEG), GLB, STL, 3MF, STEP, and WAV outputs with zero external binaries.

- [ ] **Step 1: Write failing tests for CLI (`cli_tests.blood`) and MCP (`mcp_tests.blood`)**
  Write tests asserting:
  1. `cli eval render lint and atomic tx journal`: using `std.test.TempDir`, evaluate a `.zs` file, export `.png`, `.svg`, `.glb`, `.step`, `.gif`, `.mp4`, verify magic bytes of every generated file, persist a `tx` checkpoint in `.zstudio/tx.journal`, apply a failing strict edit, verify automatic rollback leaves the journal & files intact.
  2. `mcp initialize tools/list and 5-tool roundtrip`: feed JSON-RPC requests (`initialize`, `tools/list`, `tools/call` for `eval` with `out: ["preview.png"]`, `inspect`, `lint`, `tx`, `export`) into `zstudio_mcp.handle_message` and verify: exactly 5 tools exist, serialized `tools/list` schema length `<= 4400` chars, `eval` returns compact delta + `WT=ok`, and `preview.png` is written with valid PNG signature.
  3. **[Review Focus #4] override patch drift surfaced through CLI/MCP `lint`:** modify a `.zs` file to rename a node referenced by `.zs.overrides.json`, run `lint --json`, and assert `STALE_OVERRIDE_PATH` warning is returned cleanly with exit 0 (warnings) vs. exit 1 on hard errors under `--strict`.
- [ ] **Step 2: Run `blood test apps/zstudio-cli apps/zstudio-mcp` to verify failure**
  Expected: FAIL.
- [ ] **Step 3: Implement `apps/zstudio-cli`, `apps/zstudio-mcp`, `skills/zstudio/SKILL.md`, and `examples/*`**
  Use `std.sys.Fs.write_atomic` for project/override/journal writes, `std.tasks.PoolTasks` + `par_map_dynamic` for multi-core frame sequence rendering, and strict `std.json` framing for MCP stdio.
- [ ] **Step 4: Run full workspace verification & build release binaries**
  Run:
  ```bash
  blood check
  blood lint
  blood test
  blood build apps/zstudio-cli -o target/zstudio
  blood build apps/zstudio-mcp -o target/zstudio-mcp
  ```
  Run all 4 examples via `target/zstudio` to verify real PNG, SVG, Lottie, GIF, MJPEG-MP4, GLB, STL, 3MF, STEP, and WAV artifacts end-to-end.
  Also verify `wasm32` compilation on all `caps: []` packages if `wasm-ld` is installed.
- [ ] **Step 5: Final commit for Wave 3B**
  ```bash
  git add workspace.blood apps/ skills/ examples/
  git commit -m "feat(zstudio): add CLI, 5-tool MCP server, agent SKILL.md, and end-to-end examples"
  ```

---

## Self-Review Checklist (Completed Inline)

1. **Spec Coverage:** Every v0.1 spec section is mapped — `zlayout` (Task 1), `zfont` (Task 2), `zmedia` pure-Blood PNG/APNG/GIF/EXR/WAV/MJPEG-MP4/DSP/BS.1770-4 (Task 3), `zvector` 2D AA/blends/masks/Anime ops/SVG/Lottie (Task 4), `zcad` PolySolid/primitives/CSG/selectors/queries/CPU PBR MRT/blueprints/GLB+STL+OBJ+3MF+STEP (Task 5), `zmotion` rational ticks/anchors/springs/staggers/noise/`BRAND.md`/`SHOTBOOK` (Task 6), `zstudio.ir` unified IR/`.zs.overrides.json`/Command Bus/`tx`/`lint`/hybrid eval (Task 7), `zstudio.dsl` `.zs`/spec/GBNF (Task 8), `zstudio-cli`/`zstudio-mcp`/`SKILL.md`/examples (Task 9). Wave 4 (`apps/zstudio-ui` + `pkg/gpu`) is explicitly staged as the next plan once Wave 3B passes.
2. **Step Scan:** Every task defines exact files, exact Blood `0.0.24` signatures, concrete test assertions, verification commands, and commit steps — zero "TBD" or vague placeholders.
3. **Type Consistency:** Verified `zlayout.Style`/`Rect`/`Tree`, `zfont.Font`/`PathCommand`/`SplitMode`, `zmedia.ImageRgba`/`AudioBuffer`/`BeatAnalysis`, `zvector.Color`/`VectorPath`/`Paint`/`BlendMode`/`Canvas2D`, `zcad.Vec3`/`PolySolid`/`Scene3D`/`ViewPreset`/`FrameMrt`, `zmotion.Tick`/`FrameRate`/`Anchor`/`SequenceSpec`/`Track`/`BrandKit`, and `zstudio.ir.Document`/`Command`/`TxSession` match across all consuming tasks. Caught and fixed `@derive(Copy)` on structs/enums containing `str` (`zcad.Material`, `zmotion.Anchor`) so no invalid Blood derives remain.
4. **Review Focus:** All 5 high-risk failure modes (coplanar CSG, anchor cycles/underflow, hostile binary/Lottie inputs, override path drift + strict rollback, UTF-8/zero-width text overflow) are listed in Review Focus and explicitly pinned to concrete tests in Tasks 1–9.
5. **Proportion:** Concise, interface-driven plan (~380 lines) matching the spec without transcribing implementations.
