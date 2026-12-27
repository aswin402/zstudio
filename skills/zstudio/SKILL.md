---
name: zstudio
description: Author, lint, inspect, render, and export unified 2D motion graphics, SVG/Lottie vectors, watertight 3D CAD solids, audio mixes, and hybrid 2D+3D videos from a single declarative `.zs` script using ZStudio (pure Blood, zero external binaries). Use for kinetic typography, UI/diagram promos, mechanical CAD parts (flanges, gears, enclosures), blueprints, `.png`/`.apng`/`.gif`/`.exr`/`.svg`/`.lottie.json`/`.wav`/`.flac`/`.ffv1`/`.mkv`/`.mp4` renders, `.glb`/`.step`/`.3mf`/`.stl`/`.obj` exports, and live previews in `zstudio-ui`.
---

# ZStudio — Unified 2D, 3D CAD & Motion Studio

ZStudio is a headless, pure-Blood creative and CAD studio engine with zero external binaries (no ffmpeg, no Node, no GPU required). One declarative `.zs` language drives vector layout, typography, kinetic timelines, audio beat sync, and watertight 3D polyhedral CAD with transactional strict linting.

---

## 1. Choose Your Interface

### Option A — MCP Server (preferred for iterative editing)
Connect `zstudio-mcp` (newline-delimited JSON-RPC 2.0 over stdio; optional `--journal <path>` for atomic CoW persistence):
```json
{
  "mcpServers": {
    "zstudio": {
      "command": "zstudio-mcp",
      "args": ["--journal", ".zstudio/tx.journal"]
    }
  }
}
```
Exposed tools (**5 tools**, compact schema under 4,400 chars / 1,100 tokens):

| Tool | Purpose | Key Arguments |
|---|---|---|
| `eval` | Evaluate `.zs` `code` or `file` transactionally (`strict: true` auto-rolls back on any error or non-manifold/lint error) and return a delta-first summary (`rev`, `WT=ok`, `NM=0`, changed solids/comps, lint count, `sync: stale`). Pass `out: [...]` to render/export in **1 turn**. | `code?`, `file?`, `strict?=true`, `overrides?`, `out?`, `comp?`, `at?`, `view?`, `width?`, `height?`, `scene?=true`, `journal?` |
| `inspect` | Read scene state without mutating: full summary, single `part` (`WT`, `NM`, `genus`, `vol`, `bbox`), pairwise `clearance`, planar `section`, MRT `pick`, `recipes`, or spec `topic`. | `part?`, `clearance?: [a,b]`, `section?: {part,z}`, `pick?: {x,y,view?,width?,height?}`, `recipes?`, `topic?: "core\|2d\|3d\|motion\|shaders\|recipes\|audio\|gbnf"` |
| `tx` | Instant copy-on-write state control with atomic journal sync. | `action: "checkpoint"\|"rollback"\|"undo"\|"redo"\|"reset"`, `tag?`, `journal?` |
| `lint` | Static pre-render lint across solids, contact overlap, layout/text overflow, timeline cycles, negative-z occlusion, audio clipping/loudness, and `STALE_OVERRIDE_PATH` drift. | `overrides?` (`.zs.overrides.json` path) |
| `export` | Export one `path` or batch `paths[]` across all 16 supported formats (pure Blood). | `path?`, `paths?`, `comp?`, `at?`, `frames?: "a..b"`, `view?`, `width?`, `height?`, `scene?=true`, `part?` |

Supported export extensions: `.png`, `.apng`, `.gif`, `.exr`, `.svg`, `.lottie.json`, `.wav`, `.flac`, `.ffv1`, `.mkv` (lossless FFV1 v3 + PCM16 audio), `.mp4`, `.glb`, `.stl`, `.obj`, `.3mf`, `.step` (`.stp`).

### Option B — CLI (single-shot pipelines)
```bash
zstudio spec                                      # Core .zs reference
zstudio spec --topic 3d                           # 2d | 3d | motion | shaders | recipes | audio
zstudio spec --gbnf                               # GBNF grammar for constrained decoding
zstudio recipes --json                            # List SHOTBOOK motion recipes
zstudio lint --json scene.zs                      # Pre-render lint (flags STALE_OVERRIDE_PATH)
zstudio eval --strict --out preview.png --out part.glb --view iso scene.zs
zstudio render scene.zs --comp main --frames 0..30 --out clip.mp4
zstudio render scene.zs --comp main --frames 0..30 --out master.mkv
zstudio render scene.zs --part flange --view iso --out flange.png
zstudio inspect scene.zs --part flange --clearance flange,pin --section flange,0
zstudio tx checkpoint baseline
```

### Option C — Native Desktop Studio & Player (`zstudio-ui`)
```bash
zstudio-ui scene.zs                               # Live-reloading desktop Studio
zstudio-ui --player scene.zs                      # Read-only viewer mode
zstudio-ui scene.zs --view iso --at 0 --screenshot out/preview.png
```
`zstudio-ui` watches the `.zs` file via `pkg/watch` and live-reloads external agent edits automatically while keeping human visual tweaks non-destructively in `.zs.overrides.json`.

---

## 2. Token-Efficient Workflow

1. **Batch each scene into 1–2 `eval` calls.** Share dimensions as top-level parameters, reuse geometry with `def` macros and `[expr for i in range(n)]` comprehensions, and prefix helper cutters with `_` (`_hole = cyl(...)`) so they stay excluded from exported solids.
2. **Use `out: [...]` on `eval` for 1-turn build + verify.** Evaluate `.zs` and write `["preview.png", "part.glb"]` in one MCP call. Never boolean-union separate scene parts just to preview them together; keep `scene: true` (default) so all named parts export with intact materials.
3. **Skip routine checkpoints.** `eval` with `strict: true` (default) snapshots the `TxSession` and rolls back both memory and `.zstudio/tx.journal` on any DSL error, non-manifold solid, or `Severity.Error` lint finding. Call `tx(action="checkpoint", tag="...")` only before speculative edits that may pass lint yet be visually unwanted.
4. **Verify numbers first, pixels once.** Check `WT=ok NM=0`, `genus`, `vol`, `bbox`, `clearance`, and `section` directly in `eval`/`inspect` output before exporting a preview image.
5. **Iterate non-destructively with overrides.** Keep layout tweaks, copy edits, camera adjustments, and material color swaps in `.zs.overrides.json` instead of regenerating the base `.zs` script. Run `lint` after structural renames to catch `STALE_OVERRIDE_PATH` drift immediately.
6. **Build incrementally across MCP turns.** Named solids persist in the active session, so follow-up `eval` calls can reference prior solids directly without re-declaring them: `Turn 1: eval(code="a = box(10, 10, 4)")` → `Turn 2: eval(code="b = cyl(3, 4, 16) | on(a)")`.

---

## 3. `.zs` Language Quick Reference

Matches `zstudio.dsl.core_spec()` (load full details via `inspect(topic="2d"|"3d"|"motion"|"shaders"|"recipes"|"audio"|"gbnf")`):

- **Comments & statements:** `// line` or `# line`. One statement per line (or `;`).
- **Units & delete:** `units("mm")`, `del("name")`.
- **Locals:** Names starting with `_` (e.g. `_hole = cyl(...)`) are omitted from exported `solids.parts`.
- **Values & durations:** Numbers, strings `"..."`/`'...'`, bools, durations `2.5s` / `500ms` / `30f`, lists `[...]`.
- **Math & helpers:** `+ - * / % == != < <= > >= && || !`, `sin cos tan sqrt abs floor ceil round min max clamp pow pi rand(i,seed) deg rad`.
- **Macros & comprehensions:** `def name(p1, p2=0) = expr` (depth limit 32); `[expr for i in range(n)]` (optional `if cond`).
- **3D primitives:** `box(sx,sy,sz)` `cyl(r,h,segs=32)` `cone(rb,rt,h,segs)` `sphere(r)` `icosphere(r,subs)` `torus(R,r)` `pipe(Ro,Ri,h)` `gear(t,m,th)` `thread(R,p,turns)` `extrude2d(outer,h)` `revolve(profile)` `loft(secs)` `arc_tube(R,r,deg)` `tube(pts,r)` `sheet(w,d,t)` `text3d(txt,sz,depth)`.
- **3D pipe operators (`a | b`):** `bevel(sel,w,segs=1)` `shell(t,open_top=true)` `add(b,at=...)` `cut(b,at=...)` `intersect(b)` `move(x,y,z)` `rot(axis,deg)` `scale(sx,sy,sz)` `on(base,gap=0)` `align(axis,mode,v=0)` `align_z0(z=0)` `mirror(axis,pos=0)` `array(n,step)` `radial(n,r,axis=z)` `subsurf(lvl,crease)` `decimate(faces)` `deform(kind,amt,axis)` `mat(name,metallic=...,roughness=...)` `color(r,g,b|"hex")`.
- **Selectors:** `vertical` `horizontal` `top` `bottom` `sides` `top_rim` `bottom_rim` `outer_rim` `all` `sharp(deg)`.
- **Batch placement:** `at=` accepts `[x,y,z]` or a list of `[x,y,z]` points to repeat `add`/`cut`.
- **Compositions:** `comp "name" 1920x1080 @30fps 4s { bg("#0e131b") seq ... }`.
- **Timeline anchors:** `seq "intro" 1.5s { ... }`, `seq "hero" after("intro", -0.25s) 2s { ... }`, `with("a", 0s)`, `beat(4)`, `at(1s)`.
- **Layers & audio:**
  - `stage3d("part", view="iso")`
  - `text("hi", size=48, split="words"|"lines"|"chars", align="left"|"center"|"right", x=40, y=80, w=200, h=60, color="#fff")`
  - `rect(x=0, y=0, w=100, h=40, rx=8, ry=8, fill="#38bdf8", fill_to="#0f172a", grad_dir="h"|"v"|"d", stroke="#fff", stroke_w=2, blend="normal"|"multiply"|"screen"|"overlay"|"add")`
  - `circle(cx=40, cy=40, r=16, fill="#38bdf8", stroke="#fff", stroke_w=2, blend="normal")`
  - `ellipse(cx=40, cy=40, rx=24, ry=12, fill="#38bdf8", stroke="#a78bfa", stroke_w=2, blend="normal")`
  - `path(d="M0 0 L10 10", fill="#f59e0b", stroke="#fff", stroke_w=2)`
  - `tone(freq=440, dur=0.4s, wave="sine"|"triangle"|"saw"|"square", gain=0.25, at=0s)`
  - `recipe("title_kinetic", rise_px=32)`
- **Materials:** `mat("steel", metallic=0.9, roughness=0.28)` (built-in default PBR colors for `steel`, `brass`, `gold`, `copper`, `titanium`, `matte`; override with `color=[r,g,b]` or `color="#rrggbb"`), `mat("glass", ior=1.5, transmission=0.8)`, `color(r, g, b)` or `color("#rrggbb")`.
- **Hybrid 2D+3D default precedence** (CLI & MCP for `.png`/`.exr`/`.ffv1`/`.svg`): explicit `part`/`view` → 3D; else explicit `comp`/`at` → 2D comp; else first comp; else 3D solids; else error.

---

## 4. Non-Destructive Overrides, `BRAND.md` & `SHOTBOOK`

### `.zs.overrides.json`
Apply runtime patches without touching source `.zs` geometry or structure:
```json
{
  "version": 1,
  "entries": {
    "comp(promo).background": { "type": "color", "value": [0.05, 0.07, 0.11, 1.0] },
    "comp(promo).layer(title).opacity": { "type": "number", "value": 0.9 },
    "solid(flange).color": { "type": "color", "value": [0.72, 0.78, 0.86, 1.0] },
    "brand.bpm": { "type": "number", "value": 124.0 }
  }
}
```
Supported path scopes: `comp(<c>).<prop>`, `comp(<c>).layer(<l>).<prop>`, `solid(<s>).<prop>`, `param(<k>)`, `brand.<prop>`.
When a `.zs` refactor renames or removes a target node, `lint` emits a `STALE_OVERRIDE_PATH` warning instead of crashing or silently hiding drift.

### `BRAND.md`
Store project color tokens, typography, default easings, BPM (drives `beat(n)` anchors), and safe margin pixels in `BRAND.md` so compositions stay visually consistent across shots.

### `SHOTBOOK` Motion Recipes
Invoke any of the 16 built-in recipes inside `comp` or `seq` blocks via `recipe("<id>", key=val)`:
`title_kinetic`, `ui_deck_flyin`, `ui_25d_tilt`, `callout_pointer`, `split_compare`, `cad_turntable`, `cad_exploded_view`, `diagram_reveal`, `lower_third`, `outro_cta`, `stagger_grid_reveal`, `svg_line_draw`, `svg_shape_morph`, `beat_flash`, `metric_counter`, `chapter_card`.

---

## 5. Verified Single-Call Recipes

### A. 2D Kinetic Promo
```zs
comp "promo" 640x360 @30fps 3s {
  bg("#0e131b")
  seq "intro" 1.5s {
    rect(x=40, y=64, w=120, h=6, fill="#38bdf8")
    text("ZStudio", size=56, split="words", x=40, y=88, w=560, h=90, color="#ffffff")
    recipe("title_kinetic", rise_px=32)
  }
  seq "cta" after("intro", -0.25s) 1.75s {
    text("Pure Blood Media & CAD", size=24, x=40, y=196, w=520, h=48, color="#94a3b8")
    recipe("lower_third")
  }
}
```
MCP: `eval(code=..., out=["promo.png", "promo.gif", "promo.mp4"], comp="promo")`.

### B. SVG Vector Diagram / Lottie Export
```zs
comp "diagram" 480x320 @30fps 2s {
  bg("#0b1120")
  rect(x=24, y=24, w=432, h=272, fill="#111827", stroke="#334155", stroke_w=2)
  path(d="M80 220 L240 64 L400 220 Z", fill="#f59e0b", stroke="#fde68a", stroke_w=3)
  text("Pipeline", size=28, x=180, y=244, color="#f8fafc")
  recipe("diagram_reveal")
}
```
MCP: `eval(code=..., out=["diagram.svg", "diagram.lottie.json"], comp="diagram")`.

### C. 3D Mounting Flange & Meshing Gears
```zs
units("mm")
_bore = cyl(3.0, 12.0, 24) | move(0, 0, -6)
_bolt = cyl(1.6, 12.0, 16) | move(0, 0, -6)
flange = box(28, 28, 4)
  | bevel(vertical, 0.5)
  | cut(_bore)
  | cut(_bolt, at=[[-9,-9,0],[9,-9,0],[-9,9,0],[9,9,0]])
  | mat("steel", metallic=0.9, roughness=0.25)

pinion = gear(12, 2.0, 6.0)
  | move(32, 0, 0)
  | mat("brass", metallic=0.88, roughness=0.28)
```
MCP: `eval(code=..., out=["gearbox.png", "gearbox.glb", "gearbox.step", "gearbox.3mf"], view="quad", scene=true)`.

### D. Hybrid 2D + 3D Product Video
```zs
units("mm")
_hole = cyl(2.0, 10.0, 16) | move(0, 0, -5)
plate = box(24, 24, 3)
  | bevel(vertical, 0.25)
  | cut(_hole, at=[[-8,-8,0],[8,-8,0],[-8,8,0],[8,8,0]])
  | mat("titanium", metallic=0.92, roughness=0.22)

comp "film" 640x360 @30fps 2s {
  bg("#0e131b")
  seq "intro" 1.0s {
    text("ZStudio CAD", size=40, split="words", x=36, y=32, w=400, h=64, color="#f8fafc")
    rect(x=36, y=96, w=96, h=4, fill="#38bdf8")
  }
  seq "hero" after("intro", -0.25s) 1.25s {
    stage3d("plate", view="iso")
    recipe("cad_turntable")
  }
}
```
MCP: `eval(code=..., out=["frame.png", "film.mp4", "plate.glb"], comp="film")`.

---

## 6. Troubleshooting & Hygiene

- **Through-cuts:** Make cutters taller than the target solid (e.g., cut a `4`-thick plate with a `12`-tall cylinder moved to `-6`) to avoid grazing coplanar faces.
- **Overlapping joins:** Overlap parts slightly (`0.05`–`0.2`) before `add()` instead of kissing on a zero-thickness plane.
- **Bevel before shell:** Apply `bevel(vertical, w)` before `shell(t)` so inner/outer walls stay uniform.
- **Batch cuts:** Pass `at=[...]` to `cut()` rather than chaining many identical `cut()` stages.
- **Clean scenes:** Prefix helpers with `_` and remove obsolete solids with `del("name")`.
- **Keep strict mode on:** Only export assets after `WT=ok NM=0` and `lint` reports `0 error(s)`. Address `STALE_OVERRIDE_PATH` warnings immediately after renaming nodes.
