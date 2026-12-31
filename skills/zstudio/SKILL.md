---
name: zstudio
description: Author, lint, inspect, render, and export unified 2D motion graphics, PhotoCraft retouching/warps/layered PSD, FilmCraft NLE optical-flow/multicam/FCPXML, watertight 3D CAD & procedural worlds, volumetric path tracing, polyphonic music/MIDI synthesis, and hybrid 2D+3D videos from a single declarative `.zs` script using ZStudio (pure Blood, zero external binaries). Use for kinetic typography, UI/diagram promos, mechanical CAD parts, procedural worlds, blueprints, `.png`/`.apng`/`.gif`/`.exr`/`.svg`/`.pdf`/`.psd`/`.lottie.json`/`.wav`/`.flac`/`.ffv1`/`.h264`/`.mkv`/`.mp4`/`.otio`/`.edl`/`.fcpxml`/`.srt`/`.vtt` renders, `.glb`/`.step`/`.3mf`/`.stl`/`.obj` exports, and live previews in `zstudio-ui`.
---

# ZStudio — Unified 2D, PhotoCraft, FilmCraft, MaterialCraft, TextureCraft, 3D CAD, Music & Motion Studio (`v0.9.4`)

ZStudio is a headless, pure-Blood creative and CAD studio engine with zero external binaries (no ffmpeg, no Node, no GPU required; optional hardware Vulkan compute acceleration via `--gpu` and live `zstudio-ui` GPU viewport with automatic CPU fallback). One declarative `.zs` language drives vector layout, typography, kinetic timelines, color grading, optical tracking, polyphonic music/MIDI synthesis, broadcast audio mixing, watertight 3D polyhedral CAD, procedural terrain/scatter/shatter, and pure-Blood / Vulkan `VK-PT` v5 volumetric BVH path tracing with transactional strict linting.

---

## 1. Choose Your Interface

### Option A — MCP Server (preferred for iterative editing)
Connect `zstudio-mcp` (newline-delimited JSON-RPC 2.0 over stdio; optional `--journal <path>` for atomic CoW persistence; see `docs/MCP_SETUP.md` for Claude Code / Cursor / Claude Desktop / Antigravity configs):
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
| `eval` | Evaluate `.zs` `code` or `file` transactionally (`strict: true` auto-rolls back on error/non-manifold/lint error). Pass `out: [...]` to render/export in **1 turn**. | `code?`, `file?`, `strict?=true`, `overrides?`, `out?`, `comp?`, `at?`, `view?`, `mode?`, `channel?`, `samples?`, `bounces?`, `transparent?`, `width?`, `height?`, `scene?=true`, `journal?` |
| `inspect` | Read scene state without mutating: summary, `part` (`WT`, `NM`, `genus`, `vol`, `bbox`), pairwise `clearance`, planar `section`, MRT `pick`, `recipes`, spec `topic`, `audit`, or image `diff`. | `part?`, `clearance?: [a,b]`, `section?: {part,z}`, `pick?: {x,y,view?,width?,height?}`, `recipes?`, `topic?: "core\|2d\|3d\|motion\|shaders\|recipes\|audio\|gbnf\|audit\|diff"`, `at?`, `a?`, `b?` |
| `tx` | Instant copy-on-write state control with atomic journal sync. | `action: "checkpoint"\|"rollback"\|"undo"\|"redo"\|"reset"`, `tag?`, `journal?` |
| `lint` | Static pre-render lint across solids, contact overlap, layout/text overflow, timeline/rig cycles, negative-z occlusion, audio clipping/loudness, and `STALE_OVERRIDE_PATH` drift. | `overrides?` (`.zs.overrides.json` path) |
| `export` | Export one `path` or batch `paths[]` across all **25** pure-Blood formats + packed PBR texture sets. | `path?`, `paths?`, `export_textures?`, `texture_preset?`, `comp?`, `at?`, `frames?: "a..b"`, `view?`, `mode?`, `channel?`, `samples?`, `bounces?`, `transparent?`, `width?`, `height?`, `scene?=true`, `part?` |

Supported pure-Blood formats (25 extensions):
- **2D / Raster / Print / Layered:** `.png`, `.jpg`, `.apng`, `.gif`, `.exr`, `.svg`, `.pdf`, `.psd` (layered Photoshop v1 RLE), `.lottie.json`
- **Video / Audio / NLE Interchange:** `.mp4` (default H.264 P-slice + ISO `fLaC` audio; or MJPEG / PCM16), `.h264`, `.mkv` (lossless FFV1 v3 + PCM16), `.ffv1`, `.wav`, `.flac`, `.otio`, `.edl`, `.fcpxml` (v1.10), `.srt`, `.vtt`
- **3D CAD:** `.glb`, `.stl`, `.obj`, `.3mf`, `.step` (`.stp`)

### Option B — CLI (single-shot pipelines & hardware `--gpu` acceleration)
```bash
zstudio new <commercial|cad|poster|reel|visualizer> <dir>
zstudio spec [--topic 2d|3d|motion|shaders|recipes|audio|color | --gbnf]
zstudio recipes --json
zstudio lint --strict --json scene.zs
zstudio audit scene.zs --at 0.95 --strict --json
zstudio bench scene.zs --frames 0..12 --gpu --json
zstudio diff a.png b.png --heatmap hm.png --threshold 0.98 --json
zstudio eval --strict --out preview.png --out part.glb --export-textures out/maps --texture-preset gltf --view iso --channel final scene.zs
zstudio render scene.zs --comp main --frames 0..30 --gpu --codec h264 --audio-codec flac --gop 24 --qp 24 --out clip.mp4
zstudio render scene.zs --part flange --view iso --mode pathtrace --gpu --dof 0.8 --dof-focus 36 --samples 32 --out flange.png
zstudio inspect scene.zs --part flange --clearance flange,pin --section flange,0
zstudio tx checkpoint baseline
```

### Option C — Native Desktop Studio & Player (`zstudio-ui`)
```bash
zstudio-ui scene.zs                               # Live-reloading desktop Studio (Vulkan VK-PT v5 + Comp2D GPU + live audio waveform)
zstudio-ui scene.zs --gizmo sculpt                # Interactive 7-brush 3D Sculpt (`Shift+S`: Clay, Smooth, Inflate, Crease, Grab, Pinch, ClayStrips + Symmetry X)
zstudio-ui scene.zs --gizmo paint                 # Interactive 3D Surface Paint Brush & Smart Material Sliders (`Shift+P`)
zstudio-ui scene.zs --view iso --channel curvature # Diagnostic Baked Channel Inspector (`Shift+C`)
zstudio-ui scene.zs --color --curve r --dopesheet # Interactive GPU Post-Grade, R/G/B Curves, Levels & NLE Markers/Trim
zstudio-ui scene.zs --gizmo warp --layer ribbon   # Interactive MLS Puppet Warp Pin Handles (`Shift+W`)
zstudio-ui scene.zs --mixer --at 0.95             # Broadcast Audio Mixer, Timeline Waveform Ribbon & Live BS.1770-4 LUFS/dBTP Meter (`A`)
zstudio-ui --watch --bridge scene.zs              # Live hot-reload & agent co-edit sync
zstudio-ui --player scene.zs                      # Read-only viewer mode
zstudio-ui scene.zs --scope vectorscope --gizmo pen --layer curve --graph-track 0
zstudio-ui scene.zs --view iso --at 0 --screenshot out/preview.png
```
`zstudio-ui` watches the `.zs` file via `pkg/watch`, live-reloads external agent edits automatically, and keeps human visual/mixer tweaks non-destructively in `.zs.overrides.json`.

---

## 2. Token-Efficient Workflow

1. **Batch each scene into 1–2 `eval` calls.** Share dimensions as top-level parameters, reuse geometry with `def` macros, `[expr for i in range(n)]` comprehensions, and `import "lib/brand.zs"`. Prefix helper cutters with `_` so they stay excluded from exported solids.
2. **Use `out: [...]` on `eval` for 1-turn build + verify.** Evaluate `.zs` and write `["preview.png", "part.glb"]` in one MCP call. Keep `scene: true` (default) so all named parts export with intact materials.
3. **Skip routine checkpoints.** `eval` with `strict: true` (default) rolls back both memory and `.zstudio/tx.journal` on any DSL error, non-manifold solid, or `Severity.Error` lint finding.
4. **Verify numbers first, pixels once.** Check `WT=ok NM=0`, `genus`, `vol`, `bbox`, `clearance`, `section`, and `audit` metrics (`mean_luma`, `lufs`, `peak_dbtp`, `audio_clips`) before exporting a high-sample volumetric path-traced render.
5. **Fast preview vs final path trace.** Iterate with `mode="shaded"` or `mode="pathtrace", samples=4` (fast preview automatically caps `samples <= 4`), then export final frames with `--mode pathtrace --samples 48 --bounces 4` (denoising enabled by default; disable with `--no-denoise` / `denoise=false`).
6. **Iterate non-destructively with overrides.** Keep copy, color, camera, layout, path, curve, and per-track audio mixer tweaks in `.zs.overrides.json`; `lint` flags `STALE_OVERRIDE_PATH` after structural renames.

---

## 3. `.zs` Language Quick Reference (`v0.9.4`)

Matches `zstudio.dsl.core_spec()` (`<= 2,400` chars; full details via `inspect(topic="2d"|"3d"|"motion"|"shaders"|"recipes"|"audio"|"color"|"gbnf")`):

- **Comments, modules & statements:** `//` or `#`, `;` separator, `import "lib/brand.zs"` / `import("lib/brand.zs")`, `units("mm")`, `del("name")`, `_local` prefix.
- **Macros, math & comprehensions:** `def f(p, q=0) = expr`, `[expr for i in range(n) if cond]`, trig/clamp/rand/deg/rad.
- **2D Vector+, Sketch & Compositing:**
  - `rect2d`, `circle2d`, `ellipse2d`, `slot2d`, `regpoly2d`, `bezier`, `nurbs`, `fillet2d`, `chamfer2d`, `offset2d`, `union2d`, `cut2d`, `intersect2d`.
  - Layers: `rect`, `circle`, `ellipse`, `star`, `polygon`, `line`, `path`, `image`, `svg`, `svg_trace`, `trace`, `text`, `text_on_path`.
  - EffectCraft & FilmCraft layers: `precomp("comp", offset=, speed=, loop=)`, `multicam(["cam_a", "cam_b"], cuts=[[0s, 0], [1.5s, 1]])`, `adjust(preset=, exposure=, blur=, displace=)`, `particles(preset="sparks"|"confetti"|"bokeh"|"snow"|"smoke"|"embers", count=, burst="beat")`, `fractal_noise(kind="fbm"|"ridged"|"turbulent", scale=, evo_speed=)`, `video("clip.mp4|mkv|gif|apng", trim_in=, trim_out=, speed=, interp="optical_flow", stabilize=4, loop=)`, `captions(file="subs.srt|vtt", cues=, style=)`, `timecode(mode="nondrop"|"drop"|"frames", size=)`, `marker(at=, label=, color=, dur=, kind=)`, `temporal_denoise(strength=0.6)`.
  - PhotoCraft compositing, styles & retouch kwargs: all 27 ISO/PSD `blend` modes (`color_dodge`, `color_burn`, `vivid_light`, `hue`, `saturation`, `color`, `luminosity`, etc.), `bevel_emboss=true` (`bevel_depth`, `bevel_size`, `bevel_angle`, `bevel_altitude`), `inner_shadow`, `puppet_pins=[[sx,sy,dx,dy],...]` (animatable `pin_0_x`/`pin_0_y`), `liquify=[["push"|"bloat"|"pinch"|"twirl", x, y, radius, strength]]`, `inpaint=[x,y,w,h]`, `color_match="layer"`, `sharpen`, `bilateral`, `high_pass`, `chroma_key`, `displace`, `corner_pin`, `matte`, `matte_mode`, `clip`, `shadow`, `glow`, `blur`, `backdrop_blur`.
- **3D Parametric CAD, Procedural Worlds & Volumetric Path Tracing:**
  - Prims & Worlds: `box`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `sweep`, `arc_tube`, `tube`, `sheet`, `text3d`, `terrain(w, d, h, res=30, scale=0.07, octaves=4, kind="fbm"|"ridged"|"canyon", seed=1)`, `load("f.stl|obj|glb")`.
  - Scene & Volumetrics: `env(...)`, `light(type="dir"|"point"|"spot"|"rect", ...)`, `fog(color=, density=, volumetric=true, anisotropy=0.72, steps=20)` (use dark `color` in volumetric scenes so Shaded mode stays high-contrast while Pathtrace normalizes hue tint).
  - Pipes: `bevel`, `shell`, `solidify`, `extrude`, `inset`, `repair`, `add/cut/intersect`, `smooth_add/cut/intersect`, `remesh`, `bisect`, `scatter(prop, count=, min_dist=, scale_min=, scale_max=, align="normal"|"up", seed=)`, `shatter(pieces=6, seed=1, gap=0.2)`, `move`, `rot`, `scale`, `pivot`, `on`, `align`, `mirror`, `array`, `radial`, `inst`, `group`, `subsurf`, `decimate`, `deform`, `smooth`/`flat`, `unwrap("atlas"|"box", angle=52, margin=4, size=512)`, `pbr_mat(preset, size=256, scale=4, blend_preset=, blend_contrast=)`, `bake(size=256, ao_samples=16, thickness_samples=12, curvature=1.0, dilation=8, high=)`, `smart_mat(preset, size=256, wear=, dirt=, dust=, thin_glow=, ao_samples=12)`, `paint3d(pos=, dir=, radius=, color=, opacity=, roughness=, metallic=, height=)`, `vcolor`, `mat(..., clearcoat=, anisotropy=, subsurface=, ior=, transmission=, dispersion=)`, `shader` (ZSL nodes), `color`.
  - Stage3D: `stage3d("part"|[...], view="iso"|"front"|"back"|"left"|"right"|"top"|"bottom"|"quad", transparent=false, mode="shaded"|"clay"|"wireframe"|"section"|"pathtrace", channel="final"|"albedo"|"normal"|"ao"|"curvature"|"thickness"|"roughness"|"metallic", samples=32, bounces=4, denoise=true)`.
- **Motion, Color Grading & Tracking:**
  - Timelines: `comp "n" WxH @30fps 4s { ... }`, `seq "a" 1.5s`, `after("a", -0.25s)`, `with("a", 0s)`, `beat(4)`, `at(1s)`.
  - Animation, Rigging & Physics: `anim(layer, prop, from, to, ease=, start=, dur=, yoyo=, repeat=)`, `expr(target, prop, "wiggle(3,12)", seed=1)`, `follow_path(target, points=, closed=, bank=, look_at=)`, `rig(solid, parent=, pivot=[x,y,z])`, `ik(chain, upper=, lower=, end=, root=, len_upper=, len_lower=, target=, pole=)`, `physics_world(gravity=-180, floor_z=0, substeps=240)`, `physics(solid, shape="box"|"sphere", mass=, restitution=, friction=, vel=, ang_vel=, start=, static=)`, `track_point(video, x=, y=, target=)`, `track_quad(video, pin=, target=)`.
  - Temporal & VFX: `motion_blur(shutter=180, samples=5)`, `echo(copies=, delay=, decay=, blend=)`, `vfx(...)`, `transition(...)`, `speed_ramp(...)`.
  - Color grading: `grade(preset="kodak_portra", exposure=, contrast=, highlights=, shadows=, temp=, vibrance=, curve=, curve_r=, curve_g=, curve_b=, levels=[blk,gam,wht], levels_out=[lo,hi], hsl_*=, grain=, vignette=, halation=, lut=)` and `mask_grade(...)`.
- **Polyphonic Music, MIDI, Audio & Broadcast DSP:**
  - `score("Am7:h Fmaj7:h Cmaj7:h", patch="sub"|"saw"|"epiano"|"pad"|"pluck"|"bell"|"808", name=, bpm=120, at=, gain=, pan=, j_cut=, l_cut=, duck_by=, duck_db=)` + `anim("track_name", "gain"|"pan", ...)`
  - `midi("song.mid", patch="epiano", name=, bpm=, at=, gain=, pan=, duck_by=, duck_db=)`
  - `audio("f.wav|flac", duck_by=, duck_db=)`, `sfx(...)`, `tone(...)`, `audio_fx(normalize=-14, denoise=, gate_db=, deess=, reverb=, lowpass=, highpass=, limiter=, comp_db=, eq_low=, eq_mid=, eq_high=)`, `audio_bars(...)`, `react(target, prop, band="bass"|"mid"|"high"|"energy"|"beat", gain=, base=)`.

---

## 4. Non-Destructive Overrides, `BRAND.md` & `SHOTBOOK`

- `.zs.overrides.json` scopes: `camera.bookmark_{1..4}`, `comp(<c>).<prop>`, `comp(<c>).grade.{lift,gamma,gain,hsl_red..hsl_magenta,mask_cx,mask_cy,mask_rx,mask_ry,mask_feather,mask_invert,mask_exposure,mask_temp,mask_sat,curve_r,curve_g,curve_b,levels_*}`, `comp(<c>).layer(<l>).<prop>` (including `path_d`, `puppet_pins`), `comp(<c>).track(<target>.<prop>)`, `comp(<c>).audio(<name_or_index>).gain|pan|mute|solo`, `comp(<c>).seq(<s>).start|dur`, `comp(<c>).markers`, `solid(<s>).<prop>` (including `pbr_mat`, `ior`, `transmission`, `dispersion`, `anisotropy`, `subsurface`, `wear`, `dirt`, `dust`, `thin_glow`, `paint_strokes`, `sculpt_strokes`, `shell`, `subsurf`, `taper`, `twist`, `bend`, `mirror_axis`, `radial_count`, `radial_radius`, `taubin_iters`, `decimate_ratio`, `smooth_angle`), `param(<k>)`, `brand.<prop>`.
- `BRAND.md`: shared palette, fonts, easings, BPM, and safe margins.
- 16 built-in `SHOTBOOK` recipes via `recipe("<id>", key=val)`:
  `title_kinetic`, `ui_deck_flyin`, `ui_25d_tilt`, `callout_pointer`, `split_compare`, `cad_turntable`, `cad_exploded_view`, `diagram_reveal`, `lower_third`, `outro_cta`, `stagger_grid_reveal`, `svg_line_draw`, `svg_shape_morph`, `beat_flash`, `metric_counter`, `chapter_card`.

---

## 5. Hygiene & Troubleshooting

- Make through-cutters taller than targets (e.g. `12` tall at `z=-6` for a `4` plate).
- Overlap joined parts slightly (`0.05`–`0.2`) before `add()`.
- Apply `bevel(vertical, w)` before `shell(t)`.
- When using `fog(volumetric=true)` with `mode="pathtrace"`, choose a dark saturated `color` (e.g. `"#091828"`) so Shaded mode stays high-contrast while Pathtrace volumetric rays preserve full hue saturation.
- Place volumetric `spot` lights behind and above sculpted occluders with `anisotropy=0.68..0.78` for strong Henyey-Greenstein forward-scattered crepuscular shafts.
- Prefix helpers with `_`, keep `strict: true`, and resolve `STALE_OVERRIDE_PATH` warnings promptly.
- Pure-Blood MP4 defaults to H.264 P-slice video (`gop=24`, `qp=24`) + ISO `fLaC` audio; use `--audio-codec pcm` or `--codec mjpeg` for legacy players.
