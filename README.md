<a id="readme-top"></a>

<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="./assets/hero-dark.jpg">
  <source media="(prefers-color-scheme: light)" srcset="./assets/hero-light.jpg">
  <img alt="ZStudio — Pure Blood Creative Studio Engine" src="./assets/hero-dark.jpg" width="100%">
</picture>

<br /><br />

[![Release][release-shield]][release-url]
[![Blood][runtime-shield]][quickstart-url]
[![Tests][tests-shield]][ci-url]
[![CI][ci-shield]][ci-url]
[![License][license-shield]][license-url]

</div>

---

### One Pure-Blood Studio Engine for 2D, 3D CAD, Video, Audio, and AI Agents

> *Creative pipelines should not require gluing together Blender, Photoshop, Substance, Premiere, FFmpeg, a DAW, and Chromium just to ship a single scene.*

**ZStudio** is a **100% pure native Blood (`0.0.24`)**, zero-external-binary creative studio engine built from scratch for both **humans** and **AI coding agents**. Every subsystem — watertight 3D CAD & analytic STEP AP214, MaterialCraft PBR graphs & TextureCraft BVH mesh baking, ReSTIR-DI volumetric path tracing, hardware Vulkan `wgpu-native v29` 3D PBR rendering, PhotoCraft retouching & layered PSD, FilmCraft optical-flow NLE & FCPXML, 7-patch polyphonic music & BS.1770-4 mastering, ITU-T H.264/FLAC/FFV1 codecs, a native desktop Studio UI, and a 5-tool transactional MCP server — compiles into standalone native binaries with `caps: []` across all 9 engine libraries.

---

## Highlights

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>Live Hardware Vulkan 3D &amp; ReSTIR-DI Path Tracing</h3>
      <p>Real-time offscreen <code>wgpu-native v29</code> 3D PBR viewport (<code>MESH_PHYSICAL_PMREM_WGSL</code> + <code>Depth32Float</code> + <code>BLOOM_AGX_POST_WGSL</code>) paired with a 16-core SAH-BVH path tracer featuring Owen-Sobol QMC, Bounded VNDF, Kulla-Conty Multi-Scattering GGX, Bitterli ReSTIR-DI <code>O(1)</code> multi-light sampling, Emissive CDF NEE, Equi-Angular god rays, and Schied SVGF denoising.</p>
    </td>
    <td width="50%" valign="top">
      <h3>Visual ZSL Node Graph, Piano Roll &amp; Native Studio UI</h3>
      <p>Native Vulkan desktop Studio UI (<code>zstudio-ui</code>) with an interactive Visual ZSL Shader Node-Graph Editor (<code>Shift+N</code>), multi-track Piano-Roll MIDI Composer with live audition &amp; <code>.mid</code> export (<code>Shift+K</code>), 3D Surface Paint Brush (<code>Shift+P</code>), 8-mode PBR/Baked Channel Inspector (<code>Shift+C</code>), R/G/B Curves, Puppet Warp, Broadcast Audio Mixer, Dopesheet, and Bezier Graph Editor.</p>
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>MaterialCraft PBR, PhotoCraft, FilmCraft &amp; 25 Native Formats</h3>
      <p>Seamless procedural PBR texture graphs, watertight LSCM/Atlas UV unwrapping, 16-core BVH AO/Curvature/Thickness baking, Smart Materials, all 27 ISO/PSD blend modes, Multigrid Poisson &amp; Pyramid PatchMatch retouching, dense optical flow, formal NLE edit algebra, and pure-Blood encoding to 25 formats (H.264+FLAC MP4, FFV1 MKV, textured GLB, STEP, PSD, FCPXML, PDF, SVG, Lottie, FLAC).</p>
    </td>
    <td width="50%" valign="top">
      <h3>Zero-Cap Community Crates &amp; Agent-Native MCP</h3>
      <p>All 9 libraries under <code>pkg/</code> declare <code>caps: []</code> (zero host I/O, zero FFI, zero runtime binaries) and ship as 6 standalone Blood community packages. AI agents drive the entire studio deterministically via a compact <code>.zs</code> DSL (<code>&lt;= 2,400</code>-char core spec + GBNF), a 5-tool transactional stdio MCP server (<code>zstudio-mcp</code>), exact 4-state CAD verification, <code>zstudio audit</code>, and <code>zstudio diff</code>.</p>
    </td>
  </tr>
</table>

<div align="center">
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-node-graph-ui.png" alt="ZStudio Interactive Visual ZSL Shader Node-Graph Editor on 22-node Voronoi Shader Orb" width="100%" /><br />
        <sub><strong>Visual ZSL Shader Node-Graph Editor (<code>Shift+N</code> / <code>--nodes</code>)</strong> — Live 22-node procedural Voronoi/Fresnel/Wave DAG, cubic-Bezier wires, circular ports &amp; live Param A/B/C inspector (<a href="examples/cyber-shader-studio/cyber.zs"><code>cyber.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-piano-roll-ui.png" alt="ZStudio Multi-Track Piano-Roll MIDI Composer with Ghost Tracks and Live Playhead" width="100%" /><br />
        <sub><strong>Multi-Track Piano-Roll MIDI Composer (<code>Shift+K</code> / <code>--piano</code>)</strong> — 4-track polyphonic score with multi-track ghost bars, 7 synth patches, live audition &amp; SMF <code>.mid</code> export (<a href="examples/all-features-demo/master_studio.zs"><code>master_studio.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-vulkan-3d-ui.png" alt="ZStudio Live Hardware Vulkan wgpu-native v29 3D PBR Viewport" width="100%" /><br />
        <sub><strong>Live Hardware Vulkan 3D PBR Viewport (<code>Shift+V</code> / <code>--gpu</code>)</strong> — Offscreen <code>wgpu-native v29</code> <code>MESH_PHYSICAL_PMREM_WGSL</code> + <code>Depth32Float</code> + AgX/Bloom pass (<a href="examples/cad-gearbox/gearbox.zs"><code>gearbox.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/showcase-restir-16lights.png" alt="ZStudio ReSTIR-DI 16-Light and Emissive Mesh Triangle CDF NEE Path Trace" width="100%" /><br />
        <sub><strong>ReSTIR-DI + Emissive CDF NEE Path Tracing</strong> — 16 colored point lights (<code>O(1)</code> shadow rays) + cyan neon emissive bar with Power Heuristic MIS &amp; SVGF in <code>2.38 s</code></sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-material-forge.png" alt="ZStudio Material and Texture Forge with Smart Materials and Baked AO/Curvature" width="100%" /><br />
        <sub><strong>MaterialCraft + TextureCraft Forge</strong> — Seamless PBR height blends, 16-core BVH AO/Curvature/Thickness baking, Smart Wear/Dirt, 3D Paint &amp; 24-texture <code>.glb</code> (<a href="examples/material-texture-studio/forge.zs"><code>forge.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-3d-paint-ui.png" alt="ZStudio Interactive 3D Surface Paint Brush and Smart Material Sliders" width="100%" /><br />
        <sub><strong>3D Surface Paint Brush &amp; Channel Inspector (<code>Shift+P</code> / <code>Shift+C</code>)</strong> — Seam-free world-space 3D painting, 8 diagnostic channels &amp; live Wear/Dirt/Dust sliders (<a href="examples/material-texture-studio/forge.zs"><code>forge.zs</code></a>)</sub>
      </td>
    </tr>
  </table>
  <sub>Browse all 17 flagship showcases &amp; copy-paste render commands in the <a href="docs/SHOWCASE.md"><strong>ZStudio Showcase Book</strong></a>.</sub>
</div>

---

## Quick Start

### Human Quick Start (30 Seconds)

```sh
git clone https://github.com/aswin402/zstudio.git && cd zstudio
blood check && blood lint && blood test
blood build apps/zstudio-cli --release -o target/zstudio
blood build apps/zstudio-mcp --release -o target/zstudio-mcp
./scripts/build-ui-linux.sh

# Launch the native Vulkan Studio UI with live GPU 3D, ZSL Node Graph, or Piano Roll
./target/zstudio-ui examples/cad-gearbox/gearbox.zs --gpu --view iso
./target/zstudio-ui examples/cyber-shader-studio/cyber.zs --nodes --view iso
./target/zstudio-ui examples/all-features-demo/master_studio.zs --piano
```

> [!TIP]
> Requires **Blood `0.0.24`** on `PATH`. Headless CLI rendering, 25-format export, MCP, and `zstudio-ui --screenshot` require zero external libraries; Linux desktop windows use `wgpu-native v29` (checked automatically by [`scripts/build-ui-linux.sh`](scripts/build-ui-linux.sh)).

### For AI Coding Agents & LLMs

> [!NOTE]
> **Agent Entrypoint:** Before modifying or driving this repository, read [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md) (compact `.zs` DSL & verification workflow), [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md) (5-tool MCP protocol), [`workspace.blood`](workspace.blood) (12 workspace packages), and [`docs/SHOWCASE.md`](docs/SHOWCASE.md) (17 verified reference scenes).

**One-Line Setup Prompt** *(paste into Claude Code, Antigravity, or Cursor)*:

```text
Inspect workspace.blood and skills/zstudio/SKILL.md, build target/zstudio and target/zstudio-mcp, then author and strictly lint+render a .zs scene verifying watertight CAD, PBR maps, and perceptual audit.
```

**Connect as an MCP Server** *(5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export` — schema `<= 4,400` chars)*:

```json
{
  "mcpServers": {
    "zstudio": {
      "command": "/path/to/zstudio/target/zstudio-mcp",
      "args": ["--journal", ".zstudio/tx.journal"]
    }
  }
}
```

---

## Visual Benchmark Breakdown

Measured end-to-end on [`examples/all-features-demo/`](examples/all-features-demo/) (16-core Linux x86-64 host, pure native Blood `--release`, verified byte-for-byte / SSIM parity against `v0.3.1` baseline via `zstudio bench`):

### 12-Frame Full Studio Video (`master_studio.zs`, 1080p H.264 + FLAC MP4)

```text
v0.5.0 (Parallel GOP ME + SeqCache + Parallel FLAC)  █████                                     3,787.3 ms  (8.66x faster)
v0.4.0 (Cycle 4 SOTA Parallel Pipeline)              █████                                     3,975.3 ms  (8.25x faster)
v0.3.1 (Baseline)                                    ████████████████████████████████████████ 32,815.3 ms  (1.00x)
```

### 2D Poster (`poster_2d.zs`, 1080p PNG) &amp; 3D+2D Shaded Studio (`master_studio.zs`)

```text
poster_2d.zs       v0.5.0 / v0.4.0   █████                                      152.5 ms  (8.48x faster, 9.8 ms PNG)
poster_2d.zs       v0.3.1 Baseline   ████████████████████████████████████████ 1,293.1 ms  (1.00x)

master_shaded      v0.5.0 / v0.4.0   ██████                                     830.7 ms  (7.04x faster)
master_shaded      v0.3.1 Baseline   ████████████████████████████████████████ 5,848.0 ms  (1.00x)
```

### Polyphonic Music + STFT Mastering + FLAC (`master_studio.zs`, 3s 4-track, byte-exact 803,527 B)

```text
v0.5.0 (16-Core Parallel DSP + BS.1770-4 + FLAC)     ██████████████                            558.6 ms  (2.81x faster)
v0.4.0 (PolyBLEP + Block-Rate ZDF SVF)               ██████████████████████                    846.5 ms  (1.85x faster)
v0.3.1 (Baseline)                                    ████████████████████████████████████████ 1,567.0 ms  (1.00x)
```

### Volumetric 16-spp Path Tracing &amp; Multi-Light ReSTIR-DI

```text
master_pt16 (1080p, SVGF)   v0.4.0+   █████████                                 6,545.9 ms  (4.62x faster)
master_pt16 (1080p, SVGF)   v0.3.1    ████████████████████████████████████████ 30,234.4 ms  (1.00x)
restir16_pt16 (640p, 16 L)  v0.5.0    ███                                       2,386.2 ms  (O(1) shadow rays + Emissive NEE)
cad_glb_step_bp (3 formats) v0.5.0    ████████████████████                        869.1 ms  (2.02x faster vs 1,753.0 ms)
```

---

## Architecture &amp; Execution Pipeline

```mermaid
flowchart LR
    A[".zs DSL / Overrides / MCP"] --> B["zstudio.dsl + zstudio.ir (CoW Tx + 4-State Lint)"]
    B --> C["zcad / zvector / zfont / zmotion (16-Core Parallel Eval)"]
    C --> D["Vulkan wgpu-native v29 3D PBR or ReSTIR-DI SVGF PT"]
    C --> E["zmedia Parallel Audio DSP + H.264 / FLAC / FFV1 / PNG"]
    D --> F[("Native Studio UI or 25 Export Formats")]
    E --> F
```

| Stage | Complexity | Strategy |
| :--- | :---: | :--- |
| DSL Parse, Macro Eval &amp; IR Tx | `O(N)` | Zero-AST-clone macro dispatch, copy-on-write transactional journal (`tx`), deterministic 4-state CAD/broadcast linter |
| 3D Geometry, CSG &amp; UV/Baking | `O(E) / O(F log F)` | 3D spatial-grid T-junction resolution, shared 8-bin SAH-BVH (`bvh.blood`), Shewchuk exact `orient3d`, Lévy LSCM UVs, single-pass BFS dilation |
| Real-Time 3D &amp; Path Tracing | `O(1)` lights / `O(log T)` ray | Live Vulkan `wgpu-native v29` PBR/PMREM/AgX pass (`gpu_shim.c`), or 16-core ReSTIR-DI + Owen-Sobol + Bounded VNDF + SVGF path tracer |
| 2D Vector, PhotoCraft &amp; NLE | `O(W·H)` sparse | Sparse vertical-band AA coverage, `O(1)` 3-pass sliding box blur, 4-level Multigrid Poisson, Pyramid PatchMatch, `SequenceFrameCache` |
| Video, Image &amp; Audio Codecs | `O(N / P)` parallel | 16-core GOP-parallel H.264 HEX/Wiener ME, peeled-edge parallel PNG deflate, parallel mastering DSP, prefix-sum BS.1770-4, frame-parallel FLAC |

---

## Configuration &amp; Secrets Contract

> [!CAUTION]
> All 9 core libraries under `pkg/` enforce `caps: []` (compile-time guarantee of zero network access, zero filesystem access, and zero subprocess execution). `zstudio-mcp` enforces path-traversal rejection (`..`), strict dimension/sample/bounce caps, and a 16 MiB stdin line limit. Never expose untrusted local paths when running `zstudio-mcp --journal`.

| Variable / Flag | Type | Default | Sensitive | Validation / Notes |
| :--- | :---: | :--- | :---: | :--- |
| `BLOOD_CC` | `path` | system `clang` | No | Optional C11 compiler wrapper (Clang 16+) for building `apps/zstudio-ui` |
| `BLOOD_DB` | `path` | user cache | No | Optional Blood store directory override (`blood --db DIR`) |
| `BLOOD_TEST_ALL_REACHING` | `bool` | `0` | No | Set `1` or pass `--all-reaching` when running `>500` tests |
| `XDG_RUNTIME_DIR` | `path` | OS session | No | Wayland/PulseAudio runtime socket directory for live desktop audio &amp; windowing |
| `--journal <path>` | `path` | in-memory | No | Persistent transactional JSON journal path for `zstudio-mcp` |
| `--gpu` / `--cpu` | `flag` | `--gpu` | No | Selects live Vulkan `wgpu-native v29` 3D viewport or deterministic CPU `zcad` fallback |
| `--strict` | `flag` | `false` | No | Fails CLI/MCP evaluation on any static lint warning or CAD manifold error |

---

## Deep-Dive Accordion

<details>
<summary><strong>Commands, .zs DSL &amp; Studio UI Workflows</strong></summary>
<br />

#### Compact `.zs` DSL Example

```zs
units("mm")
env("showroom", intensity=0.88, rot=32, bg=false, blur=0.22)
light(type="rect", pos=[-22, -24, 26], target=[0, 0, 10], color="#f8fafc", intensity=4.6, size=[18, 10])

_slot = box(16.0, 4.6, 3.6) | move(0, 0, 7.4)
armor_core = box(13.2, 13.2, 8.6) | move(0, 0, 7.9)
  | bevel(vertical, 1.5, 3) | bevel(top_rim, 0.75, 2) | cut(_slot)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | bake(size=256, ao_samples=16, thickness_samples=12, curvature=1.25, dilation=8)
  | smart_mat("worn_titanium", size=256, scale=4, wear=0.76, dirt=0.62, dust=0.14)
  | paint3d(pos=[5.2, -6.4, 9.2], dir=[-0.4, 0.9, -0.1], radius=2.6, color="#f59e0b", opacity=0.92)
```

#### CLI &amp; Studio UI Commands

| Command | Purpose |
| :--- | :--- |
| `./target/zstudio lint --strict <file.zs>` | Run 4-state CAD manifold, broadcast-safe &amp; audio-loudness static checks |
| `./target/zstudio eval --strict --out a.png --out a.glb --out a.step <file.zs>` | Multi-format pure-Blood render &amp; CAD/video/audio export in one pass |
| `./target/zstudio render <file.zs> --mode pathtrace --samples 32 --out out.png` | 16-core ReSTIR-DI + SVGF volumetric path trace |
| `./target/zstudio bench <file.zs> [--json]` | Measure per-stage `dsl_eval_ms`, `render_ms`, `encode_ms`, `total_ms` |
| `./target/zstudio audit --strict <file.zs>` | Perceptual framing, contrast, manifold &amp; LUFS quality audit |
| `./target/zstudio diff a.png b.png --heatmap diff.png --threshold 0.98` | SSIM visual regression diff with heatmap output |
| `./target/zstudio new commercial my-project` | Scaffold a turnkey `.zs` project from built-in templates |
| `./target/zstudio-ui <file.zs> --nodes` | Open Visual ZSL Shader Node-Graph Editor (`Shift+N`) |
| `./target/zstudio-ui <file.zs> --piano` | Open Multi-Track Piano-Roll MIDI Composer (`Shift+K`) |
| `./target/zstudio-ui <file.zs> --gpu --view iso` | Open live hardware Vulkan `wgpu-native v29` 3D PBR viewport (`Shift+V`) |
| `./target/zstudio-ui <file.zs> --gizmo paint` | Open interactive 3D Surface Paint Brush (`Shift+P`) &amp; Channel Inspector (`Shift+C`) |
| `./target/zstudio-ui <file.zs> --color --curve r --dopesheet` | Open PhotoCraft R/G/B Curves, Levels, Scopes &amp; NLE Dopesheet |
| `./target/zstudio-ui <file.zs> --mixer` | Open Broadcast Audio Mixer (`A`) with live BS.1770-4 LUFS/dBTP meter |

</details>

<details>
<summary><strong>Workspace Architecture &amp; 6 Standalone Community Packages</strong></summary>
<br />

Install any of the 6 zero-capability (`caps: []`) pure-Blood libraries directly into your own Blood `0.0.24` project:

```sh
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.5.0 --path pkg/zmotion
```

| Layer | Package | Path | Capabilities | Highlights |
| :--- | :--- | :--- | :---: | :--- |
| **Community** | `zcad` | [`pkg/zcad`](pkg/zcad) | `caps: []` | Watertight CAD, Shewchuk CSG, LSCM/Atlas UV, MikkTSpace, 16-core BVH Baker, Smart Materials, 3D Paint, ReSTIR-DI + Emissive NEE + SVGF Path Tracer, Textured GLB &amp; Analytic STEP |
| **Community** | `zvector` | [`pkg/zvector`](pkg/zvector) | `caps: []` | 16-core 2D AA rasterizer, 27 PSD blends, SDF Bevel/Emboss, Multigrid Poisson, Pyramid PatchMatch, MLS Puppet Warp/Liquify, 16-core Dense Optical Flow, Curves/Levels, Pathfinder, SVG, Lottie &amp; PDF 1.7 |
| **Community** | `zmedia` | [`pkg/zmedia`](pkg/zmedia) | `caps: []` | Pure-Blood GOP-parallel H.264 CAVLC enc/dec, ISO `fLaC` MP4 audio, layered PSD v1, 7-patch PolyBLEP/ZDF synth &amp; SMF `.mid`, 16-core parallel mastering DSP, BS.1770-4 True-Peak, frame-parallel FLAC, FFV1-MKV &amp; parallel PNG |
| **Community** | `zfont` | [`pkg/zfont`](pkg/zfont) | `caps: []` | Pure-Blood TrueType parser, Wang's Formula adaptive outlines, kinetic `split_text`, fallback glyphs, AA/SDF/MSDF |
| **Community** | `zlayout` | [`pkg/zlayout`](pkg/zlayout) | `caps: []` | Deterministic Flexbox &amp; CSS Grid layout engine with overflow diagnostics |
| **Community** | `zmotion` | [`pkg/zmotion`](pkg/zmotion) | `caps: []` | `254,016,000,000` ticks/sec timeline, FilmCraft NLE edit algebra, markers, multicam audio sync, FCPXML v1.10 / OTIO / EDL, 3D splines, 2-bone IK rigging &amp; PGS rigid-body physics |
| **Engine** | `zstudio.ir` | [`pkg/zstudio/ir`](pkg/zstudio/ir) | `caps: []` | Unified 2D+3D IR, `.zs.overrides.json` (ZSL shaders, MIDI notes/patches, paint strokes, curves, pins, trims, mixer), CoW `tx` journal, 4-state linter |
| **Engine** | `zstudio.dsl` | [`pkg/zstudio/dsl`](pkg/zstudio/dsl) | `caps: []` | Modular `.zs` pipe &amp; block DSL parser, formatter, `<= 2,400`-char spec emitter, GBNF grammar, zero-cap `TexOps` parallel bridge |
| **Engine** | `zstudio.gpu` | [`pkg/zstudio/gpu`](pkg/zstudio/gpu) | `caps: []` | SOTA Vulkan WGSL PBR/PMREM/GTAO/Karis-Bloom/AgX-Punchy render graph &amp; packed uniform/buffer builders |
| **Host Apps** | `zstudio`, `zstudio-mcp`, `zstudio-ui` | [`apps/`](apps) | Host | Native CLI, 5-tool stdio MCP server, and live Vulkan desktop Studio UI (`wgpu-native v29`) |

</details>

<details>
<summary><strong>Supported Export Formats (25 Pure-Blood Formats)</strong></summary>
<br />

| Category | Formats |
| :--- | :--- |
| **2D Raster &amp; Layered** | `.png` (parallel deflate), `.jpg` (baseline DCT), `.apng`, `.gif`, `.exr` (linear HDR), `.psd` (layered Adobe Photoshop v1 + PackBits RLE + 27 blend keys) |
| **Vector &amp; Print** | `.svg` (2D &amp; 4-view dimensioned 3D blueprints), `.pdf` (Vector PDF 1.7), `.lottie.json` |
| **Audio &amp; MIDI** | `.wav` (PCM16), `.flac` (frame-parallel lossless RFC 9639 FIXED+Rice), `.mid` (Standard MIDI File export from Piano Roll) |
| **Video** | `.mp4` (ITU-T H.264 P-slice `avc1` + ISO `fLaC`/`dfLa` lossless audio, or `--codec mjpeg` / `--audio-codec pcm`), `.h264` (Annex-B), `.mkv` (RFC 9043 lossless FFV1 v3 + PCM16), `.ffv1` |
| **NLE &amp; Captions** | `.fcpxml` (Final Cut Pro / DaVinci Resolve v1.10), `.otio` (OpenTimelineIO JSON + `Marker.1`), `.edl` (CMX 3600), `.srt`, `.vtt` |
| **3D &amp; CAD** | `.glb` (glTF 2.0 Textured PBR with embedded PNG `baseColor`/`normal`/`ORM`/`emissive` + `TANGENT` + UVs), `.stl` (binary), `.obj`, `.3mf` (pure-Blood ZIP), `.step`/`.stp` (analytic B-Rep AP214/AP242), plus `--export-textures` (`gltf`/`unreal`/`unity`) |

</details>

<details>
<summary><strong>Roadmap, Contributing &amp; Acknowledgments</strong></summary>
<br />

#### Release Roadmap

- [x] **v0.0.1 – v0.0.9** — Pure-Blood foundation, Three.js+-class PBR/ZSL, 16-core 360° Studio UI, VectorCraft/LightCraft, Motion VFX/Audio DSP, FilmCraft/EffectCraft, pure-Blood H.264/FLAC MP4, SAH-BVH Path Tracer, 3D Rigging/IK &amp; Physics, 2D Vector Pen
- [x] **v0.1.0 – v0.3.1** — Volumetric god rays, terrain/scatter/Voronoi shatter, polyphonic music synth, PhotoCraft 27 blends/PatchMatch/Poisson/Puppet Warp/PSD, FilmCraft Optical Flow/NLE Algebra/FCPXML, MaterialCraft PBR graphs, TextureCraft UV Atlas/BVH Baker/Smart Materials/3D Paint/Textured GLB &amp; full-engine hardening (`370/370` tests)
- [x] **v0.4.0** — SOTA rendering, geometry, codec &amp; audio algorithms delivering `1.85x–8.48x` studio-wide speedups (`407/407` tests)
- [x] **v0.5.0** — Live hardware Vulkan `wgpu-native v29` 3D PBR viewport (`gpu_shim.c`), Bitterli ReSTIR-DI + Power-Weighted Emissive Triangle CDF NEE, 16-core parallel audio mastering DSP &amp; frame-parallel FLAC (`2.81x` faster audio, `8.66x` faster MP4), Interactive Visual ZSL Shader Node-Graph Editor (`Shift+N`), and Multi-Track Piano-Roll MIDI Composer (`Shift+K`) (`415/415` tests)
- [ ] **v0.6.0** — Vulkan GPU shadow maps &amp; live ZSL-to-WGSL shader compilation, WebGPU compute path tracer, live audio scrubbing, and macOS/Windows native `zstudio-ui` release builds

Full release notes live in [`CHANGELOG.md`](CHANGELOG.md).

#### Contributing

1. Fork the repository and create a branch (`git checkout -b feat/your-feature`).
2. Keep all 9 `pkg/` libraries `caps: []` and pure native Blood.
3. Verify `blood check --all-errors && blood lint && blood test --all-reaching`.
4. Open a Pull Request.

#### Acknowledgments

Inspired by [Blood](https://github.com/blood-lang), [Sculta](https://github.com/wrong-nebula/sculta), [MaterialCraft](https://github.com/storytold/materialcraft), [TextureCraft](https://github.com/storytold/texturecraft), [PhotoCraft](https://github.com/storytold/photocraft), [VectorCraft](https://github.com/storytold/vectorcraft), [LightCraft](https://github.com/storytold/lightcraft), [FilmCraft](https://github.com/storytold/filmcraft), [EffectCraft](https://github.com/storytold/effectcraft), [Remotion](https://github.com/remotion-dev/remotion), [HyperFrames](https://github.com/heygen-com/hyperframes), [Anime.js](https://github.com/juliangarnier/anime), [Three.js](https://github.com/mrdoob/three.js), [OpenMotion](https://github.com/nexu-io/openmotion), [Video-ShotCraft](https://github.com/Vincentwei1021/video-shotcraft), and [wgpu-native](https://github.com/gfx-rs/wgpu-native).

</details>

---

<div align="center">

[![Blood 0.0.24][stack-blood]][blood-url]
[![Vulkan wgpu-native v29][stack-wgpu]][wgpu-url]
[![MCP 5-Tool Stdio][stack-mcp]][mcp-url]
[![STEP AP214/242][stack-step]][step-url]
[![glTF 2.0 Textured GLB][stack-gltf]][gltf-url]
[![H.264 / FLAC / FFV1][stack-codecs]][codecs-url]

<br />

<sub>Built by <a href="https://github.com/aswin402">@aswin402</a> in 100% pure Blood &middot; Distributed under the <strong>MIT License</strong> &middot; <a href="#readme-top">Back to top ↑</a></sub>

<br /><br />
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="./assets/footer-kurohi-sumie-waves-dark.png">
  <source media="(prefers-color-scheme: light)" srcset="./assets/footer-kurohi-sumie-waves-light.png">
  <img alt="Kurohi Sumi-e Ink &amp; Watercolor Waves Footer" src="./assets/footer-kurohi-sumie-waves-dark.png" width="100%">
</picture>

</div>

<!-- MARKDOWN LINKS & IMAGES -->
[release-shield]: https://img.shields.io/badge/RELEASE-v0.5.0-ff2414?style=for-the-badge&labelColor=0d090a
[release-url]: ./CHANGELOG.md
[runtime-shield]: https://img.shields.io/badge/BLOOD-0.0.24-ff8c42?style=for-the-badge&labelColor=0d090a
[quickstart-url]: #quick-start
[tests-shield]: https://img.shields.io/badge/TESTS-415%2F415%20PASS-ffd07b?style=for-the-badge&labelColor=0d090a
[ci-shield]: https://img.shields.io/github/actions/workflow/status/aswin402/zstudio/ci.yml?branch=main&style=for-the-badge&labelColor=0d090a&color=5ee6b0&label=CI
[ci-url]: https://github.com/aswin402/zstudio/actions/workflows/ci.yml
[license-shield]: https://img.shields.io/github/license/aswin402/zstudio?style=for-the-badge&labelColor=0d090a&color=78dcff
[license-url]: ./LICENSE
[stack-blood]: https://img.shields.io/badge/Blood-0.0.24-0d090a?style=for-the-badge&logoColor=ff2414&color=ff2414&labelColor=0d090a
[blood-url]: https://github.com/blood-lang
[stack-wgpu]: https://img.shields.io/badge/Vulkan-wgpu--native%20v29-ff8c42?style=for-the-badge&logo=vulkan&logoColor=ff8c42&labelColor=0d090a
[wgpu-url]: https://github.com/gfx-rs/wgpu-native
[stack-mcp]: https://img.shields.io/badge/MCP-5--Tool%20Stdio-ffd07b?style=for-the-badge&labelColor=0d090a
[mcp-url]: ./docs/MCP_SETUP.md
[stack-step]: https://img.shields.io/badge/CAD-STEP%20AP214%2F242-5ee6b0?style=for-the-badge&labelColor=0d090a
[step-url]: https://www.iso.org/standard/63141.html
[stack-gltf]: https://img.shields.io/badge/3D-glTF%202.0%20GLB-78dcff?style=for-the-badge&labelColor=0d090a
[gltf-url]: https://www.khronos.org/gltf/
[stack-codecs]: https://img.shields.io/badge/Codecs-H.264%20%7C%20FLAC%20%7C%20FFV1-c482ff?style=for-the-badge&labelColor=0d090a
[codecs-url]: ./pkg/zmedia/README.md
