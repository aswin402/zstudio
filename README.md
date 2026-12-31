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
      <h3>Hardware Vulkan <code>VK-PT</code> v5, Grade v2, <code>CompFx2D</code> v3 &amp; CLI <code>--gpu</code></h3>
      <p>Real-time 3-pass <code>wgpu-native v29</code> 3D PBR viewport paired with <code>VK-PT</code> v5 (GPU UV PBR arrays, <code>O(N)</code> bottom-up BVH refit, zero-race Temporal SVGF, Clearcoat GGX, Anisotropic GGX + Heitz VNDF, backlit Subsurface Scattering, Shirley–Chiu thin-lens DOF bokeh, hero-wavelength glass dispersion, Emissive CDF NEE, Volumetric God Rays, live ZSL), 9-pass Vulkan Grade v2 (8 presets + <code>.cube</code> 3D LUTs + composable <code>local_masks</code>), and 22-entrypoint Vulkan <code>GpuCompFx2D</code> v3 (Blur, 12 Transitions, 5 VFX passes, 29 PSD Blends, Bilateral, Richardson–Lucy Smart Sharpen, Turbulent Displace, MLS Puppet Warp, Liquify, Corner Pin &amp; Chroma Key — <code>3.63x–4.82x</code> faster 1080p MP4s at <code>SSIM &gt;= 0.99986</code>).</p>
    </td>
    <td width="50%" valign="top">
      <h3>Native Studio UI: 7-Brush Sculpt, 11 CAD Modifiers, Local Mask Overlay &amp; Camera Views</h3>
      <p>Native Vulkan desktop Studio UI (<code>zstudio-ui</code>) with live <code>VK</code> / <code>VK-PT</code> / <code>VK-G</code> / <code>CPU</code> HUD, interactive 2D Polar OkLCh Color Wheels (<code>Lift | Gamma | Gain</code>), 8-Band <code>HSL Mixer</code> (<code>R O Y G A B P M</code>), and draggable radial <code>Local Mask</code> viewport overlay with cached GPU re-grading, Click-to-Focus Camera DOF (<code>Alt+Click</code>) + 4 Camera Bookmarks (<code>Alt+1..4</code>), Optics &amp; Surface sliders (<code>Transmission</code>, <code>IOR</code>, <code>Dispersion</code>, <code>Anisotropy</code>, <code>Subsurface</code>), 7-brush 3D Sculpt (<code>Shift+S</code>), 11 CAD Modifiers, ZSL Node Graph, Piano Roll, and PulseAudio <code>Scrub</code>.</p>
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
        <img src="docs/images/studio-vk-pt-forge-ui.png" alt="ZStudio VK-PT v3 Live Hardware Vulkan UV PBR Texture Arrays and 3D Surface Paint Path Tracing" width="100%" /><br />
        <sub><strong>Live Vulkan UV PBR &amp; 3D Paint Path Tracing (<code>VK-PT</code> v3)</strong> — Full UV PBR <code>texture_2d_array</code> + analytic triangle tangents + 3D surface paint live in <code>zstudio-ui</code> (<code>24 spp</code>, <code>3.0 s</code>) with slope-aware SVGF (<a href="examples/material-texture-studio/forge.zs"><code>forge.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-sculpt-brush-ui.png" alt="ZStudio 7-Brush Interactive 3D Sculpt Gizmo with Inflate Flatten Smooth Crease Grab Pinch Clay and Symmetry X" width="100%" /><br />
        <sub><strong>7-Brush Interactive 3D Sculpt &amp; CAD Modifiers (<code>Shift+S</code> / <code>--gizmo sculpt</code>)</strong> — Manifold-preserving Inflate / Flatten / Smooth / Crease / Grab / Pinch / Clay + Symmetry X live on Vulkan (<code>31.3k tris</code> in <code>173.5 ms</code>, <a href="examples/organic-sculpt-studio/sculpt.zs"><code>sculpt.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-vk-pt-volumetric-ui.png" alt="ZStudio VK-PT v3 Live Hardware Vulkan Volumetric God Rays and Audio Scrub UI" width="100%" /><br />
        <sub><strong>Live Vulkan Volumetric God Rays &amp; Multi-Frame BVH Refit (<code>VK-PT</code> v3)</strong> — Twin cyan + golden-amber Equi-Angular god-ray shafts (<code>4.50x</code> faster 4-frame PT MP4 via <code>--gpu</code> + BVH refit) &amp; PulseAudio <code>Scrub</code> (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/showcase-sculpt-v2-cad-mods.png" alt="ZStudio Non-Destructive CAD Modifiers Taper Twist Taubin and Grab Pinch ClayStrips Sculpt Rendered on Vulkan PT" width="100%" /><br />
        <sub><strong>Non-Destructive CAD Modifiers &amp; Sculpt v2 (<code>zstudio render --gpu</code>)</strong> — Tapered + Twisted + Taubin-faired bronze tower beside Grab / Pinch / Clay-sculpted cobalt orb persisted via <code>.zs.overrides.json</code></sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-vk-pt32-restir16.png" alt="ZStudio Hardware Vulkan Compute Path Trace 16-Light and Emissive Triangle CDF NEE with 3-Pass SVGF" width="100%" /><br />
        <sub><strong>16-Light + Emissive CDF NEE &amp; 3-Pass SVGF (<code>zstudio render --gpu</code>)</strong> — <code>2.30 s</code> at 32 spp (<code>2.94 s</code> @ 64 spp, <code>6.41x</code> vs CPU) with zero-extra-buffer Emissive MIS &amp; AOV SVGF</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-piano-roll-ui.png" alt="ZStudio Interactive Multi-Track Piano-Roll MIDI Composer with Drag Resize and Key Audition" width="100%" /><br />
        <sub><strong>Interactive Multi-Track Piano-Roll MIDI Composer (<code>Shift+K</code> / <code>--piano</code>)</strong> — Click-drag move/resize, keyboard pitch audition, <code>1/4</code>–<code>1/16</code> quantize, multi-track ghosts &amp; <code>.mid</code> export (<a href="examples/all-features-demo/master_studio.zs"><code>master_studio.zs</code></a>)</sub>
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

# Hardware Vulkan path-traced CLI render & multi-frame GPU video (UV PBR, volumetric god rays, or CAD)
./target/zstudio render --gpu --view iso --mode pathtrace --samples 32 --out out/forge.png examples/material-texture-studio/forge.zs
./target/zstudio eval --gpu --mode pathtrace --samples 8 --frames 0..12 --out out/world.mp4 examples/volumetric-music-world/world.zs

# Launch the native Vulkan Studio UI with live GPU 3D, 3D Sculpt Brush, ZSL Node Graph, or Piano Roll
./target/zstudio-ui examples/organic-sculpt-studio/sculpt.zs --gpu --gizmo sculpt --view iso
./target/zstudio-ui examples/material-texture-studio/forge.zs --gpu --mode pathtrace --view iso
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

Measured end-to-end on [`examples/all-features-demo/`](examples/all-features-demo/) &amp; 16-light path-tracing scenes (16-core Linux x86-64 + Vulkan GPU host, pure native Blood `--release`, verified byte-for-byte / SSIM parity via `zstudio bench`):

### 12-Frame Full Studio Video (`master_studio.zs`, 1080p H.264 + FLAC MP4)

```text
v0.7.0 (Parallel DSL + Synth + Hoisted H.264 + LUTs) ████                                      3,522.2 ms  (9.32x faster)
v0.5.0 (Parallel GOP ME + SeqCache + Parallel FLAC)  █████                                     3,787.3 ms  (8.66x faster)
v0.3.1 (Baseline)                                    ████████████████████████████████████████ 32,815.3 ms  (1.00x)
```

### 2D Poster (`poster_2d.zs`) &amp; 3D+2D Shaded Studio (`master_studio.zs`, Parallel DSL Eval)

```text
poster_2d.zs       v0.7.0 (CSR Y-Buckets + Solid FP) ████                                       129.1 ms  (10.02x faster)
poster_2d.zs       v0.3.1 Baseline                   ████████████████████████████████████████ 1,293.1 ms  (1.00x)

master_studio      v0.7.0 (Parallel PBR/Bake/Synth)  ████                                       594.7 ms  (9.83x faster)
master_studio      v0.6.0 (4-Tap Shadow + f32 SSAO)  █████                                      684.2 ms  (8.55x faster)
master_studio      v0.3.1 Baseline                   ████████████████████████████████████████ 5,848.0 ms  (1.00x)
```

### Polyphonic Music + STFT Mastering + FLAC (`master_studio.zs`, 3s 4-track, byte-exact 803,527 B)

```text
v0.7.0 (Parallel Poly-Synth + DSP + BS.1770-4 FLAC)  ██████████                                395.0 ms  (3.97x faster)
v0.5.0 (Cycle 5 Parallel Audio)                      ██████████████                            558.6 ms  (2.81x faster)
v0.3.1 (Baseline)                                    ████████████████████████████████████████ 1,567.0 ms  (1.00x)
```

### Hardware Vulkan Compute Path Tracer (`VK-PT` v3) &amp; Multi-Frame `--gpu` Video vs 16-Core CPU

```text
16-Light PT (1280x720, 64 spp)    Vulkan GPU (VK-PT)  ██████                                    2,935.8 ms  (6.41x vs CPU)
16-Light PT (1280x720, 64 spp)    16-Core CPU         ████████████████████████████████████████ 18,804.8 ms  (1.00x)

world.zs PT MP4 (4f, 8 spp)       CLI --gpu + Refit   █████████                                 8,201.2 ms  (4.50x vs CPU)
world.zs PT MP4 (4f, 8 spp)       16-Core CPU         ████████████████████████████████████████ 36,914.9 ms  (1.00x)

cyber.zs ZSL PT MP4 (4f, 8 spp)   CLI --gpu + Refit   █████████████                             4,862.9 ms  (3.03x vs CPU)
cyber.zs ZSL PT MP4 (4f, 8 spp)   16-Core CPU         ████████████████████████████████████████ 14,747.2 ms  (1.00x)

watch.zs Crystal (1280x720, 16)   Vulkan GPU (VK-PT)  ████████████████                          1,790.9 ms  (2.45x vs CPU)
watch.zs Crystal (1280x720, 16)   16-Core CPU         ████████████████████████████████████████  4,380.3 ms  (1.00x)

forge.zs UV-PBR (1280x720, 16)    Vulkan GPU (VK-PT)  ██████████████████████████                4,567.9 ms  (1.56x vs CPU)
forge.zs UV-PBR (1280x720, 16)    16-Core CPU         ████████████████████████████████████████  7,105.9 ms  (1.00x)

forge.zs Shaded MP4 (12f)         CLI --gpu Cached    ███████████████████████████████████       2,564.8 ms  (1.15x vs CPU)
forge.zs Shaded MP4 (12f)         16-Core CPU         ████████████████████████████████████████  2,943.0 ms  (1.00x)

1080p Full-FX MP4 (24f, VFX+Mask) CLI --gpu Grade+FX  ████████                                  6,068.0 ms  (4.82x vs CPU, SSIM 0.9999)
1080p Full-FX MP4 (24f, VFX+Mask) 16-Core CPU         ████████████████████████████████████████ 29,234.0 ms  (1.00x)

1080p Retouch MP4 (24f, RL+Bilat) CLI --gpu FX v2     ███████████                               3,853.0 ms  (3.63x vs CPU, SSIM 0.999996)
1080p Retouch MP4 (24f, RL+Bilat) 16-Core CPU         ████████████████████████████████████████ 13,979.9 ms  (1.00x)

1080p CyberGrade MP4 (30f)        CLI --gpu Grade     █████████████████                         3,440.1 ms  (2.31x vs CPU, SSIM 0.999)
1080p CyberGrade MP4 (30f)        16-Core CPU         ████████████████████████████████████████  7,962.6 ms  (1.00x)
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
| `--gpu` / `--cpu` | `flag` | UI `--gpu` / CLI `--cpu` | No | Enables live Vulkan `wgpu-native v29` 3D, `VK-PT` v5 compute path tracing, Grade v2 &amp; `CompFx2D` v3 acceleration |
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
| `./target/zstudio render --gpu <file.zs> --mode pathtrace --samples 32 --out out.png` | Hardware Vulkan `VK-PT` v5 compute path trace (UV PBR arrays, Clearcoat, Anisotropy, SSS, DOF, Dispersion, SVGF, volumetrics, ZSL, Emissive NEE) with CPU fallback |
| `./target/zstudio eval --gpu --frames 0..12 --out out.mp4 <file.zs>` | Multi-frame GPU-accelerated `.Stage3D` + 2D H.264/FLAC MP4 export |
| `./target/zstudio bench [--gpu] <file.zs> [--view iso] [--mode pathtrace] [--frames 0..12] [--json]` | Measure per-stage `dsl_eval_ms`, `render_ms`, `encode_ms`, `total_ms` &amp; active backend |
| `./target/zstudio audit --strict <file.zs>` | Perceptual framing, contrast, manifold &amp; LUFS quality audit |
| `./target/zstudio diff a.png b.png --heatmap diff.png --threshold 0.98` | SSIM visual regression diff with heatmap output |
| `./target/zstudio new commercial my-project` | Scaffold a turnkey `.zs` project from built-in templates |
| `./target/zstudio-ui <file.zs> --nodes` | Open Visual ZSL Shader Node-Graph Editor (`Shift+N`) |
| `./target/zstudio-ui <file.zs> --piano` | Open Multi-Track Piano-Roll MIDI Composer (`Shift+K`) |
| `./target/zstudio-ui <file.zs> --gpu --view iso` | Open live hardware Vulkan `wgpu-native v29` 3D PBR viewport (`Shift+V`) |
| `./target/zstudio-ui <file.zs> --gizmo sculpt` | Open 7-Brush Interactive 3D Sculpt (`Shift+S`: Inflate, Flatten, Smooth, Crease, Grab, Pinch, Clay + Symmetry X) live on Vulkan |
| `./target/zstudio-ui <file.zs> --gizmo paint` | Open interactive 3D Surface Paint Brush (`Shift+P`) &amp; Channel Inspector (`Shift+C`) |
| `./target/zstudio-ui <file.zs> --color --curve r --dopesheet` | Open PhotoCraft R/G/B Curves, Levels, Scopes &amp; NLE Dopesheet |
| `./target/zstudio-ui <file.zs> --mixer` | Open Broadcast Audio Mixer (`A`) with live BS.1770-4 LUFS/dBTP meter |

</details>

<details>
<summary><strong>Workspace Architecture &amp; 6 Standalone Community Packages</strong></summary>
<br />

Install any of the 6 zero-capability (`caps: []`) pure-Blood libraries directly into your own Blood `0.0.24` project:

```sh
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.9.4 --path pkg/zmotion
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
<summary><strong>Brand Emblem &amp; Visual Identity Assets</strong></summary>
<br />

<div align="center">
  <img src="./assets/logo.png" alt="ZStudio Japanese Neo-Traditional Ink and Watercolor Emblem Logo" width="240" />
  <br />
  <sub>Official ZStudio Emblem (<a href="./assets/logo.png"><code>assets/logo.png</code></a>, 1024x1024) — Sculptural faceted Sumi-e <strong>Z</strong> monogram with dual precision vertex anchor medallions, optical prism burst, CAD gear / aperture / polyhedron / audio-waveform crest, and Ukiyo-e waves.</sub>
</div>

| Asset | Purpose | Dimensions |
| :--- | :--- | :---: |
| [`assets/logo.png`](./assets/logo.png) | Standalone Japanese Neo-Traditional ZStudio emblem logo | `1024x1024` |
| [`docs/images/logo.png`](./docs/images/logo.png) | Compact documentation &amp; showcase logo mark | `512x512` |
| [`assets/hero-dark.jpg`](./assets/hero-dark.jpg) | Kurohi Obsidian dark-mode README hero banner | `1280x488` |
| [`assets/hero-light.jpg`](./assets/hero-light.jpg) | Kurohi Washi light-mode README hero banner | `1280x488` |
| [`assets/footer-kurohi-sumie-waves-dark.png`](./assets/footer-kurohi-sumie-waves-dark.png) | Transparent-top Sumi-e wave dark footer | Adaptive |
| [`assets/footer-kurohi-sumie-waves-light.png`](./assets/footer-kurohi-sumie-waves-light.png) | Transparent-top Sumi-e wave light footer | Adaptive |

</details>

<details>
<summary><strong>Roadmap, Contributing &amp; Acknowledgments</strong></summary>
<br />

#### Release Roadmap

- [x] **v0.0.1 – v0.0.9** — Pure-Blood foundation, Three.js+-class PBR/ZSL, 16-core 360° Studio UI, VectorCraft/LightCraft, Motion VFX/Audio DSP, FilmCraft/EffectCraft, pure-Blood H.264/FLAC MP4, SAH-BVH Path Tracer, 3D Rigging/IK &amp; Physics, 2D Vector Pen
- [x] **v0.1.0 – v0.3.1** — Volumetric god rays, terrain/scatter/Voronoi shatter, polyphonic music synth, PhotoCraft 27 blends/PatchMatch/Poisson/Puppet Warp/PSD, FilmCraft Optical Flow/NLE Algebra/FCPXML, MaterialCraft PBR graphs, TextureCraft UV Atlas/BVH Baker/Smart Materials/3D Paint/Textured GLB &amp; full-engine hardening (`370/370` tests)
- [x] **v0.4.0** — SOTA rendering, geometry, codec &amp; audio algorithms delivering `1.85x–8.48x` studio-wide speedups (`407/407` tests)
- [x] **v0.5.0** — Live hardware Vulkan `wgpu-native v29` 3D PBR viewport (`gpu_shim.c`), Bitterli ReSTIR-DI + Power-Weighted Emissive Triangle CDF NEE, 16-core parallel audio mastering DSP &amp; frame-parallel FLAC, Visual ZSL Shader Node-Graph Editor (`Shift+N`), and Multi-Track Piano-Roll MIDI Composer (`Shift+K`) (`415/415` tests)
- [x] **v0.6.0** — Hardware Vulkan WebGPU Compute SAH-BVH Path Tracer + GPU HDR Bilateral Denoiser (`6.41x` faster than 16-core CPU at 64 spp), 3-pass Vulkan `1024x1024` PCF Shadow Maps + live 19-node ZSL-to-WGSL compiler + UV PBR `texture_2d_array`, live `VK`/`VK-PT`/`CPU` HUD toggle, interactive Piano-Roll drag/resize/key-audition &amp; Node-Graph port-to-port wiring/PBR-out routing, plus pure-CPU BVH/Raster3D/ZVector/H.264 speedups (`10.02x` 2D poster, `9.32x` MP4, `3.97x` FLAC, `427/427` tests)
- [x] **v0.7.0** — `VK-PT` v2 hardware Vulkan compute path tracer (3-pass AOV-guided À-Trous SVGF + through-glass opaque AOVs, zero-extra-buffer Emissive Triangle CDF NEE + MIS, Kulla–Fajardo Equi-Angular Volumetric God Rays with cone clamping, and compute-safe live ZSL-to-WGSL), CLI `--gpu` Vulkan acceleration (`2.57x–2.58x` faster on `watch.zs`/`world.zs`), multi-core parallel DSL/polyphonic synth/PBR/bake/atlas/terrain (`1.71x` faster `master_studio.zs` DSL), MCP `TexOps.Parallel`, non-destructive 2x4 MaterialCraft PBR Inspector card, and low-latency PulseAudio timeline audio scrubbing (`439/439` tests)
- [x] **v0.8.0** — `VK-PT` v3 GPU UV PBR `texture_2d_array<f32>` + analytic triangle tangents + grazing-angle SVGF slope depth scaling (`forge.zs` `1.56x` vs CPU), zero-race `3x` `denoise_buf` Temporal SVGF reprojection &amp; live Vulkan path-traced orbiting, CLI `--gpu` multi-frame `.Stage3D` video acceleration (`3.97x` faster volumetric PT MP4 on `world.zs`, `1.13x` faster shaded UV-PBR MP4 on `forge.zs`), Interactive 3D Sculpt Brush (`Shift+S`: Inflate/Flatten/Smooth/Crease + Symmetry X) with non-destructive `sculpt_strokes` IR &amp; CLI/MCP export parity, and `sample_preset_env_base` + flat-CSR fast paths (`453/453` tests)
- [x] **v0.9.0** — Kopta/Wald `O(N)` bottom-up SAH-BVH refit with scale-invariant `1.35x` drift guard, zero-realloc Vulkan SSBO &amp; bind-group retention + env-hash caching (`gpu_shim.c`), persistent `Mutex<CliGpuCache>` inside `CliGpu.Vulkan` (`4.50x` faster volumetric PT MP4 on `world.zs`, `3.03x` faster ZSL+glass PT MP4 on `cyber.zs`), 7-brush Sculpt v2 (`Grab`, `Pinch`, `ClayStrips` + Symmetry X), centered `deform(.Twist)`, non-destructive CAD Modifiers (`smooth_angle`, `taubin_iters`, `taper`, `twist`) across IR/UI/CLI/MCP, and live Vulkan Temporal SVGF orbit + BVH refit tests (`465/465` tests)
- [x] **v0.9.1** — Hardware Vulkan 2D Film Grade &amp; Post-FX compute pipeline (`GRADE_POST_COMPUTE_WGSL` + `zstudio_gpu_grade_rgba` covering all 8 presets, `SSIM 0.99988`, `2.31x` faster 1080p 30f CyberGrade MP4), live Vulkan `Comp2D` rendering &amp; cached ungraded-frame interactive Color Tab re-grading, 96-bar mirrored timeline audio waveform ribbon, non-destructive CAD Modifiers v2 (`bend`, `mirror_axis`) across IR/UI/CLI/MCP, updated `skills/zstudio/SKILL.md`, and `22/22` flagship examples strictly lint-clean (`477/477` tests)
- [x] **v0.9.2** — Hardware Vulkan `GpuPostGrade` v2 (`.cube` 3D LUT + composable `local_masks` + per-mask curves, `7/8` storage buffers, unlocking `studio.zs` at `SSIM 0.99961`), Vulkan `GpuCompFx2D` compute (Gaussian Blur, 12 Transitions, 5 VFX passes, 29 PSD Blends — `4.82x` faster 1080p full-FX MP4 at `SSIM 0.99985`), non-destructive CAD Modifiers v3 (`shell`, `subsurf`, `radial_count`, `radial_radius`), interactive 2D Polar OkLCh Color Wheels (`Lift | Gamma | Gain`), and `Comp2D` `VK-G` HUD fixes (`491/491` tests)
- [x] **v0.9.3** — Hardware Vulkan `GpuCompFx2D` v2 (bit-exact `0.0` MAE Bilateral Blur, 7-stage damped Richardson–Lucy Smart Sharpen &amp; 3D fBM Turbulent Displace — `3.63x` faster 1080p retouch MP4 at `SSIM 0.999996`, `1.25x` faster `studio_pro.zs`), `VK-PT` v4 (Shirley–Chiu thin-lens DOF bokeh + hero-wavelength Cauchy glass dispersion + TDR-safe glass batching + `--dof-focus`), interactive 8-Band `HSL Mixer` (`hsl_red..hsl_magenta`), Click-to-Focus Camera DOF (`Alt+Click` 3D raycast), and non-destructive `decimate_ratio` + `dispersion` overrides (`503/503` tests)
- [x] **v0.9.4** — Hardware Vulkan `GpuCompFx2D` v3 (22 compute entry points in `7/8` SSBOs: Schaefer MLS `Puppet Warp`, `Liquify`, Jacobian-AA `Corner Pin` &amp; Rec.709 `Chroma Key` — `warp_1080p.zs` `SSIM 0.99999993` / `83.31 dB`, `studio_pro.zs` `SSIM 0.99986`), `VK-PT` v5 (Clearcoat GGX, glTF Anisotropic GGX + Heitz VNDF &amp; backlit thin-slab `Subsurface Scattering` in unchanged `96 B` `PtMat`), collapsible Optics &amp; Surface sliders (`ior`, `transmission`, `anisotropy`, `subsurface`), interactive draggable radial `Local Mask` viewport overlay (`mask_cx..mask_sat`, `studio.zs` `SSIM 0.99961`), and 4-slot Camera View Bookmarks (`camera.bookmark_1..4`, `Alt+1..4`) (`516/516` tests)
- [ ] **v1.0.0** — Zero-copy GPU viewport presentation, hardware GPU H.264 acceleration, cross-platform macOS/Windows `zstudio-ui` release builds, and stabilized 1.0 `.zs` DSL &amp; community crate APIs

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
[release-shield]: https://img.shields.io/badge/RELEASE-v0.9.4-ff2414?style=for-the-badge&labelColor=0d090a
[release-url]: ./CHANGELOG.md
[runtime-shield]: https://img.shields.io/badge/BLOOD-0.0.24-ff8c42?style=for-the-badge&labelColor=0d090a
[quickstart-url]: #quick-start
[tests-shield]: https://img.shields.io/badge/TESTS-516%2F516%20PASS-ffd07b?style=for-the-badge&labelColor=0d090a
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
