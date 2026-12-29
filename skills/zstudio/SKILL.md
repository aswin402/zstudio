---
name: zstudio
description: Author, lint, inspect, render, and export unified 2D motion graphics, SVG/Lottie/PDF vectors, watertight 3D CAD solids, audio mixes, and hybrid 2D+3D videos from a single declarative `.zs` script using ZStudio (pure Blood, zero external binaries). Use for kinetic typography, UI/diagram promos, mechanical CAD parts (flanges, gears, enclosures), blueprints, `.png`/`.apng`/`.gif`/`.exr`/`.svg`/`.pdf`/`.lottie.json`/`.wav`/`.flac`/`.ffv1`/`.h264`/`.mkv`/`.mp4`/`.otio`/`.edl`/`.srt`/`.vtt` renders, `.glb`/`.step`/`.3mf`/`.stl`/`.obj` exports, and live previews in `zstudio-ui`.
---

# ZStudio — Unified 2D, 3D CAD & Motion Studio (`v0.0.9`)

ZStudio is a headless, pure-Blood creative and CAD studio engine with zero external binaries (no ffmpeg, no Node, no GPU required). One declarative `.zs` language drives vector layout, typography, kinetic timelines, color grading, optical tracking, audio beat sync, and watertight 3D polyhedral CAD (including pure-Blood spectral/PBR path tracing) with transactional strict linting.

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
Exposed tools (**5 tools**, compact schema strictly under 4,400 chars):

| Tool | Purpose | Key Arguments |
|---|---|---|
| `eval` | Evaluate `.zs` `code` or `file` transactionally (`strict: true` auto-rolls back on error/non-manifold/lint error). Pass `out: [...]` to render/export in **1 turn**. | `code?`, `file?`, `strict?=true`, `overrides?`, `out?`, `comp?`, `at?`, `view?`, `mode?`, `samples?`, `bounces?`, `transparent?`, `width?`, `height?`, `scene?=true`, `journal?` |
| `inspect` | Read scene state without mutating: summary, `part` (`WT`, `NM`, `genus`, `vol`, `bbox`), pairwise `clearance`, planar `section`, MRT `pick`, `recipes`, spec `topic`, `audit`, or image `diff`. | `part?`, `clearance?: [a,b]`, `section?: {part,z}`, `pick?: {x,y,view?,width?,height?}`, `recipes?`, `topic?: "core\|2d\|3d\|motion\|shaders\|recipes\|audio\|gbnf\|audit\|diff"`, `at?`, `a?`, `b?` |
| `tx` | Instant copy-on-write state control with atomic journal sync. | `action: "checkpoint"\|"rollback"\|"undo"\|"redo"\|"reset"`, `tag?`, `journal?` |
| `lint` | Static pre-render lint across solids, contact overlap, layout/text overflow, timeline cycles, negative-z occlusion, audio clipping/loudness, and `STALE_OVERRIDE_PATH` drift. | `overrides?` (`.zs.overrides.json` path) |
| `export` | Export one `path` or batch `paths[]` across all **23** pure-Blood formats. | `path?`, `paths?`, `comp?`, `at?`, `frames?: "a..b"`, `view?`, `mode?`, `samples?`, `bounces?`, `transparent?`, `width?`, `height?`, `scene?=true`, `part?` |

Supported pure-Blood formats (23 extensions):
- **2D / Raster / Print:** `.png`, `.apng`, `.gif`, `.exr`, `.svg`, `.pdf`, `.lottie.json`
- **Video / Audio / Interchange:** `.mp4` (default H.264 P-slice + ISO `fLaC` audio; or MJPEG / PCM16), `.h264`, `.mkv` (lossless FFV1 v3 + PCM16), `.ffv1`, `.wav`, `.flac`, `.otio`, `.edl`, `.srt`, `.vtt`
- **3D CAD:** `.glb`, `.stl`, `.obj`, `.3mf`, `.step` (`.stp`)

### Option B — CLI (single-shot pipelines)
```bash
zstudio new <commercial|cad|poster|reel|visualizer> <dir>
zstudio spec [--topic 2d|3d|motion|shaders|recipes|audio|color | --gbnf]
zstudio recipes --json
zstudio lint --strict --json scene.zs
zstudio audit scene.zs --at 0.5 --strict --json
zstudio diff a.png b.png --heatmap hm.png --threshold 0.98 --json
zstudio eval --strict --out preview.png --out part.glb --view iso --mode pathtrace --samples 16 --bounces 4 scene.zs
zstudio render scene.zs --comp main --frames 0..30 --codec h264 --audio-codec flac --gop 24 --qp 24 --out clip.mp4
zstudio render scene.zs --part flange --view iso --mode pathtrace --samples 8 --no-denoise --out flange.png
zstudio inspect scene.zs --part flange --clearance flange,pin --section flange,0
zstudio tx checkpoint baseline
```

### Option C — Native Desktop Studio & Player (`zstudio-ui`)
```bash
zstudio-ui scene.zs                               # Live-reloading desktop Studio
zstudio-ui --watch scene.zs                       # Explicit watch mode
zstudio-ui --bridge scene.zs                      # Headless/live bridge mode
zstudio-ui --player scene.zs                      # Read-only viewer mode
zstudio-ui scene.zs --scope vectorscope --gizmo pen --layer curve --graph-track 0 # Broadcast scopes, transform/pen gizmos, editable curves
zstudio-ui scene.zs --view iso --at 0 --screenshot out/preview.png
```
`zstudio-ui` watches the `.zs` file via `pkg/watch`, live-reloads external agent edits automatically, and keeps human visual tweaks non-destructively in `.zs.overrides.json`.

---

## 2. Token-Efficient Workflow

1. **Batch each scene into 1–2 `eval` calls.** Share dimensions as top-level parameters, reuse geometry with `def` macros, `[expr for i in range(n)]` comprehensions, and `import "lib/brand.zs"`. Prefix helper cutters with `_` so they stay excluded from exported solids.
2. **Use `out: [...]` on `eval` for 1-turn build + verify.** Evaluate `.zs` and write `["preview.png", "part.glb"]` in one MCP call. Keep `scene: true` (default) so all named parts export with intact materials.
3. **Skip routine checkpoints.** `eval` with `strict: true` (default) rolls back both memory and `.zstudio/tx.journal` on any DSL error, non-manifold solid, or `Severity.Error` lint finding.
4. **Verify numbers first, pixels once.** Check `WT=ok NM=0`, `genus`, `vol`, `bbox`, `clearance`, `section`, and `audit` metrics before exporting a high-sample path-traced render.
5. **Fast preview vs final path trace.** Iterate with `mode="shaded"` or `mode="pathtrace", samples=4` (fast preview automatically caps `samples <= 4`), then export final frames with `--mode pathtrace --samples 32 --bounces 4` (denoising enabled by default; disable with `--no-denoise` / `denoise=false`).
6. **Iterate non-destructively with overrides.** Keep copy, color, camera, and layout tweaks in `.zs.overrides.json`; `lint` flags `STALE_OVERRIDE_PATH` after structural renames.

---

## 3. `.zs` Language Quick Reference (`v0.0.9`)

Matches `zstudio.dsl.core_spec()` (full details via `inspect(topic="2d"|"3d"|"motion"|"shaders"|"recipes"|"audio"|"color"|"gbnf")`):

- **Comments, modules & statements:** `//` or `#`, `;` separator, `import "lib/brand.zs"` / `import("lib/brand.zs")`, `units("mm")`, `del("name")`, `_local` prefix.
- **Macros, math & comprehensions:** `def f(p, q=0) = expr`, `[expr for i in range(n) if cond]`, trig/clamp/rand/deg/rad.
- **2D Vector+, Sketch & Compositing:**
  - `rect2d`, `circle2d`, `ellipse2d`, `slot2d`, `regpoly2d`, `bezier`, `nurbs`, `fillet2d`, `chamfer2d`, `offset2d`, `union2d`, `cut2d`, `intersect2d`.
  - Layers: `rect`, `circle`, `ellipse`, `star`, `polygon`, `line`, `path`, `image`, `svg`, `svg_trace`, `trace`, `text`, `text_on_path`.
  - EffectCraft layers: `precomp("comp", offset=, speed=, loop=)`, `adjust(preset=, exposure=, blur=, displace=)`, `particles(preset="sparks"|"confetti"|"bokeh"|"snow"|"smoke"|"embers", count=, burst="beat")`, `fractal_noise(kind="fbm"|"ridged"|"turbulent", scale=, evo_speed=)`, `video("clip.mp4|mkv|gif|apng", trim_in=, trim_out=, speed=, loop=)` (pure-Blood H.264 MP4 import, zero FFmpeg), `captions(file="subs.srt|vtt", cues=, style=)`, `timecode(mode="nondrop"|"drop"|"frames", size=)`.
  - Shared compositing kwargs: `chroma_key`, `displace`, `corner_pin`, `matte`, `matte_mode`, `clip`, `shadow`, `glow`, `blur`, `backdrop_blur`, `blend`.
- **3D Parametric CAD & Path Tracing:**
  - Prims: `box`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `sweep`, `arc_tube`, `tube`, `sheet`, `text3d`, `load("f.stl|obj|glb")`.
  - Pipes: `bevel`, `shell`, `solidify`, `extrude`, `inset`, `repair`, `add/cut/intersect`, `smooth_add/cut/intersect`, `remesh`, `bisect`, `move`, `rot`, `scale`, `pivot`, `on`, `align`, `mirror`, `array`, `radial`, `inst`, `group`, `subsurf`, `decimate`, `deform`, `smooth`/`flat`, `unwrap`, `vcolor`, `mat`, `shader` (ZSL nodes), `color`.
  - Stage3D: `stage3d("part", view="iso"|"front"|"back"|"left"|"right"|"top"|"bottom"|"quad", transparent=false, mode="shaded"|"clay"|"wireframe"|"section"|"pathtrace", samples=32, bounces=4, denoise=true)` (`"pt"` alias supported).
- **Motion, Color Grading & Tracking:**
  - Timelines: `comp "n" WxH @30fps 4s { ... }`, `seq "a" 1.5s`, `after("a", -0.25s)`, `with("a", 0s)`, `beat(4)`, `at(1s)`.
  - Animation, Rigging & Physics: `anim(layer, prop, from, to, ease=, start=, dur=, yoyo=, repeat=)`, `expr(target, prop, "wiggle(3,12)", seed=1)`, `follow_path(target, points=, closed=, bank=, look_at=)`, `rig(solid, parent=, pivot=[x,y,z])`, `ik(chain, upper=, lower=, end=, root=, len_upper=, len_lower=, target=, pole=)`, `physics_world(gravity=-180, floor_z=0, substeps=240)`, `physics(solid, shape="box"|"sphere", mass=, restitution=, friction=, vel=, ang_vel=, start=, static=)`, `track_point(video, x=, y=, target=)`, `track_quad(video, pin=, target=)`.
  - Temporal & VFX: `motion_blur(shutter=180, samples=5)`, `echo(copies=, delay=, decay=, blend=)`, `vfx(...)`, `transition(...)`, `speed_ramp(...)`.
  - Color grading: `grade(preset="kodak_portra", exposure=, contrast=, highlights=, shadows=, temp=, vibrance=, curve=, hsl_*=, grain=, vignette=, halation=, lut=)` and `mask_grade(...)`.
- **Audio & DSP:** `audio("f.wav|flac", duck_by=, duck_db=)`, `sfx(...)`, `tone(...)`, `audio_fx(normalize=-14, reverb=, lowpass=, highpass=, limiter=, comp_db=, eq_low=, eq_mid=, eq_high=)`, `audio_bars(...)`, `react(target, prop, band="bass"|"mid"|"high"|"energy"|"beat", gain=, base=)`.

---

## 4. Non-Destructive Overrides, `BRAND.md` & `SHOTBOOK`

- `.zs.overrides.json` scopes: `comp(<c>).<prop>`, `comp(<c>).layer(<l>).<prop>` (including `path_d`), `comp(<c>).track(<target>.<prop>)`, `solid(<s>).<prop>`, `param(<k>)`, `brand.<prop>`.
- `BRAND.md`: shared palette, fonts, easings, BPM, and safe margins.
- 16 built-in `SHOTBOOK` recipes via `recipe("<id>", key=val)`:
  `title_kinetic`, `ui_deck_flyin`, `ui_25d_tilt`, `callout_pointer`, `split_compare`, `cad_turntable`, `cad_exploded_view`, `diagram_reveal`, `lower_third`, `outro_cta`, `stagger_grid_reveal`, `svg_line_draw`, `svg_shape_morph`, `beat_flash`, `metric_counter`, `chapter_card`.

---

## 5. Hygiene & Troubleshooting

- Make through-cutters taller than targets (e.g. `12` tall at `z=-6` for a `4` plate).
- Overlap joined parts slightly (`0.05`–`0.2`) before `add()`.
- Apply `bevel(vertical, w)` before `shell(t)`.
- Use `at=[...]` batch cuts instead of chained `cut()` stages.
- Prefix helpers with `_`, keep `strict: true`, and resolve `STALE_OVERRIDE_PATH` warnings promptly.
- Pure-Blood MP4 defaults to H.264 P-slice video (`gop=24`, `qp=24`) + ISO `fLaC` audio; use `--audio-codec pcm` or `--codec mjpeg` for legacy players.
