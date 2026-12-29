<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![CI][ci-shield]][ci-url]
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]
[![Release v0.2.0][release-shield]][release-url]
[![Blood 0.0.24][blood-shield]][blood-url]

<!-- PROJECT LOGO & HERO -->
<br />
<div align="center">
  <a href="https://github.com/aswin402/zstudio">
    <img src="docs/images/logo.svg" alt="ZStudio Logo" width="84" height="84">
  </a>

  <h3 align="center">ZStudio</h3>

  <p align="center">
    A <strong>100% pure-Blood</strong>, zero-external-binary creative studio engine for both <strong>AI agents</strong> and <strong>humans</strong> — unifying PhotoCraft-class raster retouching &amp; layered PSD, FilmCraft-class optical-flow NLE &amp; FCPXML, 2D vector graphics, watertight 3D CAD &amp; procedural worlds, volumetric path tracing, polyphonic music/MIDI synthesis, pure-Blood H.264/FLAC/FFV1 export, a native Vulkan desktop Studio UI, and a 5-tool MCP server.
    <br />
    <a href="CHANGELOG.md"><strong>Release Notes (v0.2.0) »</strong></a>
    <br />
    <br />
    <a href="docs/SHOWCASE.md">Showcase Book (15 Scenes)</a>
    &middot;
    <a href="docs/MCP_SETUP.md">MCP &amp; AI Agent Setup</a>
    &middot;
    <a href="https://github.com/aswin402/zstudio/issues/new?labels=bug">Report Bug</a>
    &middot;
    <a href="https://github.com/aswin402/zstudio/issues/new?labels=enhancement">Request Feature</a>
  </p>
</div>

<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#about-the-project">About The Project</a>
      <ul>
        <li><a href="#why-zstudio">Why ZStudio</a></li>
        <li><a href="#workspace-architecture">Workspace Architecture</a></li>
        <li><a href="#built-with">Built With</a></li>
      </ul>
    </li>
    <li>
      <a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
      </ul>
    </li>
    <li>
      <a href="#usage">Usage</a>
      <ul>
        <li><a href="#zs-dsl-at-a-glance"><code>.zs</code> DSL at a Glance</a></li>
        <li><a href="#cli-workflows">CLI Workflows</a></li>
        <li><a href="#native-desktop-studio-ui">Native Desktop Studio UI</a></li>
        <li><a href="#mcp-server-for-ai-agents">MCP Server for AI Agents</a></li>
        <li><a href="#standalone-community-packages">Standalone Community Packages</a></li>
        <li><a href="#supported-export-formats">Supported Export Formats (25 Pure-Blood Formats)</a></li>
      </ul>
    </li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#contributing">Contributing</a></li>
    <li><a href="#license">License</a></li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>

<!-- ABOUT THE PROJECT -->
## About The Project

[![ZStudio Native Vulkan Studio — PhotoCraft R/G/B Curves & Levels, 27 Blend Modes, SDF Bevel & Emboss, FilmCraft NLE Markers, Multicam & Dopesheet Clip Trimming][studio-curves-markers-ui-screenshot]](examples/photocraft-filmcraft-studio/studio_pro.zs)

<div align="center">
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-puppet-warp-ui.png" alt="ZStudio Interactive MLS Puppet Warp Pin Handles, SDF Bevel & Emboss & Multicam Feed" /><br />
        <sub><strong>Interactive MLS Puppet Warp &amp; PhotoCraft Finishing</strong> — Live draggable Puppet Warp pins (<code>Shift+W</code>), SDF <code>bevel_emboss</code>, 27 PSD blend modes &amp; layered <code>.psd</code> + <code>.fcpxml</code> export (<a href="examples/photocraft-filmcraft-studio/studio_pro.zs"><code>studio_pro.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/showcase-volumetric-world.png" alt="ZStudio Volumetric God Rays, Procedural Canyon Terrain, Voronoi Shatter & Polyphonic Music Synth" /><br />
        <sub><strong>Volumetric God Rays, Terrain, Voronoi Shatter &amp; Music</strong> — 48-spp BVH volumetric shafts, canyon terrain, Poisson crystal scatter, 6 shattered shards &amp; 4-track polyphonic synth (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-mixer-ui.png" alt="ZStudio Native Vulkan Studio — Multi-Track Broadcast Audio Mixer & Live BS.1770-4 LUFS/dBTP Meter" /><br />
        <sub><strong>Broadcast Audio Mixer &amp; Live LUFS Meter</strong> — BS.1770-4 LUFS &amp; 4× True Peak <code>dBTP</code> metering, per-track Mute/Solo/Gain, sidechain badges &amp; STFT voice polish (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-pen-ui.png" alt="ZStudio Interactive 2D Vector Pen, 2-Bone IK Robotics & Rigid-Body Physics Studio" /><br />
        <sub><strong>2-Bone IK, 3D Rigid-Body Physics &amp; 2D Vector Pen</strong> — Articulated IK robot arm, hierarchical rigs, PGS/SAT drop physics &amp; interactive Bezier Pen node handles (<a href="examples/robotics-physics-studio/studio_rig.zs"><code>studio_rig.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-pathtrace.png" alt="ZStudio 64-spp 5-Bounce BVH Path Tracer — Multi-Bounce GI, Glass Dispersion & RectArea Soft Shadows" /><br />
        <sub><strong>64-spp 5-Bounce Pure-Blood Path Tracer</strong> — Multi-bounce GI color bleed, rainbow chromatic glass dispersion, mirror gold &amp; <code>RectArea</code> soft shadows (<a href="examples/pathtrace-studio/studio_pt.zs"><code>studio_pt.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-scopes-vectorscope-ui.png" alt="ZStudio Broadcast Commercial — 4-Point Corner-Pin Precomp, Karaoke SRT & Rec.709 YUV Vectorscope" /><br />
        <sub><strong>Broadcast Scopes &amp; EffectCraft Compositor</strong> — Rec.709 YUV Vectorscope + skin-tone line, 4-point <code>corner_pin</code> nested <code>precomp</code>, shutter blur &amp; karaoke <code>.srt</code> (<a href="examples/broadcast-commercial/commercial.zs"><code>commercial.zs</code></a>)</sub>
      </td>
    </tr>
  </table>
  <p><em>Browse all 15 visual showcases &amp; copy-paste commands in the <a href="docs/SHOWCASE.md"><strong>ZStudio Showcase Book »</strong></a></em></p>
</div>

### Why ZStudio

Most creative pipelines split across incompatible stacks — Photoshop for retouching, Premiere/Resolve for video, After Effects for motion, Blender/CAD for 3D, a DAW for music, and fragile scripts for AI agents. **ZStudio** unifies the entire studio natively from scratch in **Blood `0.0.24`**:

- **Zero External Runtime Binaries:** No FFmpeg, no Chromium, no Blender, no Node, no Python required at runtime. Every codec, rasterizer, optical-flow solver, TrueType parser, CAD kernel, volumetric path tracer, STEP/PSD/FCPXML exporter, and polyphonic synthesizer is pure native Blood.
- **Dual-Audience Design (Humans + AI Agents):** Humans get a silky-smooth native Vulkan desktop Studio UI (`zstudio-ui`) with **16-core parallel 2D/VFX/3D rendering**, **live progressive SAH BVH Path Tracing (`Pathtrace` + volumetric god rays + À-Trous denoiser)**, **unclamped 360°×360° free orbit**, **interactive 2D/3D Move/Rotate/Scale Gizmos** with Figma snap guides, **2D Vector Pen (`Shift+E`)**, **interactive MLS Puppet Warp Pin Handles (`Shift+W` / `--gizmo warp`)**, **Interactive R/G/B Curves & Levels Editor (`C` / `--curve`)**, **Broadcast Video Scopes** (Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope) + Before/After Split Compare (`\`), **Multi-Track Broadcast Audio Mixer (`A` / `--mixer`) with live BS.1770-4 LUFS & 4× True Peak `dBTP`**, **Color-Coded Timeline Markers (`Shift+M`)**, **Dopesheet Clip Trim Bars (`D`)**, **Editable Visual Bezier Graph Editor (`G`)**, **J/K/L shuttle**, **B/N loop**, **Proxy ½× (`P`)**, **live synchronized audio (`M`)**, **live hot-reload & agent bridge (`--watch` / `--bridge`)**, and direct **25-format export** (including `.psd` & `.fcpxml`). AI agents get a compact modular `.zs` DSL (`<= 2,400` chars core spec + GBNF), a 5-tool transactional MCP server (`<= 4,400` chars schema; see [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)), exact 4-state CAD contact verification, **`zstudio audit`**, **`zstudio diff`**, and **`zstudio new`**.
- **PhotoCraft-Class Raster, Retouching, Warps & Layered `.psd`:** **All 27 ISO 32000-1 / Photoshop blend modes** (including `ColorDodge`, `ColorBurn`, `VividLight`, `Hue`, `Saturation`, `Color`, `Luminosity`), **SDF `Bevel & Emboss` & `InnerShadow`**, **Pérez Poisson seamless clone/heal**, deterministic **Barnes PatchMatch content-aware inpainting (`inpaint`)**, **OkLab Color Range** & **Magic Wand** selection + **He et al. Guided-Filter Refine Edge** matting, 16-core **Schaefer MLS Puppet Warp (`puppet_pins`)** & **Liquify**, **per-channel R/G/B Fritsch-Carlson curves & Levels**, **Bilateral Surface Blur**, **Smart Sharpen (Richardson–Lucy + Unsharp Mask)**, **High-Pass**, **OkLab Shot Color Match**, exact **Pathfinder curve booleans**, **Raster-to-SVG tracing**, **Vector PDF 1.7**, and **clean-room layered `.psd` v1 import & export**.
- **FilmCraft-Class Dense Optical Flow, NLE Edit Algebra, Multicam & Pure-Blood H.264/FLAC/FCPXML:** **16-core coarse-to-fine dense optical flow** powering **optical-flow slow-mo (`interp="optical_flow"`)**, **motion-compensated temporal denoising (`temporal_denoise` — cleans noisy footage AND 3D path-traced animations)**, and **2D warp video stabilization (`stabilize`)**; formal tick-exact **NLE Edit Algebra** (`Razor`, `Ripple`, `Roll`, `Slip`, `Slide`, `Rate Stretch`, `Lift`, `J/L-Cut`), **`marker(...)`**, **`multicam(...)`** + audio-envelope auto-sync, **FCPXML v1.10 / `.otio` / `.edl`** interchange, **7-patch polyphonic music synth (`score`) & `.mid` sequencer (`midi`)**, **STFT Wiener spectral voice denoise / noise gate / LR4 de-esser / automated mixer gain & pan curves**, clean-room **ITU-T H.264 P-slice enc/dec** + **ISO `fLaC` lossless MP4 audio**, **shutter-angle `motion_blur`**, nested **`precomp()`**, **4-point `corner_pin`**, **karaoke `.srt`/`.vtt`**, and **`254,016,000,000` ticks/sec** timebase.
- **Volumetric Path Tracing, Procedural 3D Worlds, Rigging/IK, Rigid-Body Physics & Watertight CAD:** 16-core **SAH BVH Progressive Path Tracer** with **volumetric god rays (`fog(volumetric=true)`)**, multi-bounce GI, `RectArea` soft shadows, rainbow glass dispersion & À-Trous denoising; watertight **procedural 3D `terrain`**, **Poisson surface `scatter`**, and **watertight 3D Voronoi `shatter`**; **hierarchical `rig()`**, **analytical 2-bone `ik()`**, and **deterministic PGS/SAT rigid-body `physics()`**; general curved bevels, $C^2$ smooth SDF booleans, 2D sketch booleans, Bezier/NURBS sweeps, post-boolean analytic STEP AP214 lifting, **AgX**, **`MeshPhysical`**, **PMREM HDRI**, and **ZSL node shaders**.
- **Reusable Pure-Blood Community Packages:** All 9 engine packages under `pkg/` declare `caps: []` (zero host I/O, zero FFI) and install cleanly into any Blood project.

### Workspace Architecture

| Layer | Package | Path | Description |
|---|---|---|---|
| **Community (`caps: []`)** | `zlayout` | [`pkg/zlayout`](pkg/zlayout) | Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation |
| **Community (`caps: []`)** | `zfont` | [`pkg/zfont`](pkg/zfont) | TrueType (`glyf`/`loca`/`cmap`) parser, outlines, kinetic `split_text`, fallback glyphs, AA/SDF/MSDF |
| **Community (`caps: []`)** | `zmedia` | [`pkg/zmedia`](pkg/zmedia) | Pure-Blood **ITU-T H.264 CAVLC enc/dec** (P-slices + `avc1`/`avcC` MP4 + `.h264`), **ISO `fLaC`/`dfLa` lossless MP4 audio**, **layered `.psd` v1 enc/dec (`psd.blood`)**, **7-patch polyphonic music synth & SMF `.mid` (`music.blood`)**, **STFT spectral voice denoise / noise gate / LR4 de-esser / gain-pan automation (`channel_strip.blood`)**, PNG/JPEG/APNG/GIF89a/EXR/WAV/FLAC/FFV1-MKV, `.srt`/`.vtt`, 9-voice SFX synth, BS.1770-4 LUFS DSP, FFT |
| **Community (`caps: []`)** | `zvector` | [`pkg/zvector`](pkg/zvector) | 16-core 2D AA rasterizer, **all 27 ISO/PSD blend modes**, **SDF `BevelEmboss` & `InnerShadow`**, **PatchMatch inpainting / Poisson clone / Guided-Filter matting / MLS Puppet Warp & Liquify (`retouch.blood`)**, **16-core Dense Optical Flow slow-mo / temporal denoiser / warp stabilizer (`flow.blood`)**, **R/G/B Curves, Levels, Bilateral, Smart Sharpen, High-Pass & OkLab Color Match (`grade.blood`)**, Mesh Gradients, Pathfinder booleans, Bezier Pen editor, EffectCraft VFX, sparse tracker, Broadcast Scopes, SSIM audit, SVG, Lottie & Vector PDF 1.7 |
| **Community (`caps: []`)** | `zcad` | [`pkg/zcad`](pkg/zcad) | Watertight polyhedral 3D/CAD kernel, 2D sketch booleans, curves/sweep, smooth SDF, **procedural watertight terrain/scatter/Voronoi shatter (`world.blood`)**, **16-core SAH BVH Progressive Path Tracer with Volumetric God Rays + À-Trous Denoiser (`pathtrace.blood`)**, AgX + MeshPhysical + PMREM HDRI + ZSL node shaders, STL/OBJ/GLB import & GLB/STL/OBJ/3MF/analytic STEP export |
| **Community (`caps: []`)** | `zmotion` | [`pkg/zmotion`](pkg/zmotion) | Exact `254,016,000,000` ticks/sec broadcast timeline, **FilmCraft NLE edit algebra (Razor/Ripple/Roll/Slip/Slide/J-L cuts), markers & multicam sync (`nle_edit.blood`)**, **FCPXML v1.10 / `.otio` / `.edl` interchange (`interchange.blood`)**, safe expressions, interactive Bezier editor, 3D spline rails, hierarchical 3D rigging & 2-bone IK, rigid-body physics, springs, stagger grids, `BRAND.md`, 16 `SHOTBOOK` recipes |
| **Engine (`caps: []`)** | `zstudio.ir` | [`pkg/zstudio/ir`](pkg/zstudio/ir) | Unified 2D+3D Scene/Timeline IR, `.zs.overrides.json` (curves, pins, markers, seq trims, audio mixer), CoW `tx` journal, 4-state static linter, deterministic evaluator |
| **Engine (`caps: []`)** | `zstudio.dsl` | [`pkg/zstudio/dsl`](pkg/zstudio/dsl) | Compact `.zs` pipe & block DSL parser, formatter, `<= 2,400`-char spec emitter, GBNF grammar |
| **Engine (`caps: []`)** | `zstudio.gpu` | [`pkg/zstudio/gpu`](pkg/zstudio/gpu) | 2-pass BatchedMesh WGSL PBR/PMREM/AgX/Bloom render-graph backend over official `pkg/gpu` with deterministic CPU fallback |
| **Host Binaries** | `zstudio`, `zstudio-mcp`, `zstudio-ui` | [`apps/`](apps) | Native CLI, 5-tool stdio MCP server, and live Vulkan desktop Studio UI (`wgpu-native v29`) |

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### Built With

* [![Blood][blood-shield]][blood-url]
* [![Vulkan / wgpu-native][wgpu-shield]][wgpu-url]
* [![Model Context Protocol][mcp-shield]][mcp-url]
* [![ISO 10303 STEP AP214][step-shield]][step-url]
* [![glTF 2.0][gltf-shield]][gltf-url]

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- GETTING STARTED -->
## Getting Started

### Prerequisites

* **Blood `0.0.24`** toolchain installed and on your `PATH`:
  ```sh
  blood --version
  ```
* **Optional (Linux live desktop window for `zstudio-ui`):** `wgpu-native` v29 headers & library in `/usr/local/{include/webgpu,lib}` plus standard Linux Wayland/XCB/FreeType/HarfBuzz/Fontconfig/Vulkan dev packages. The bundled helper script [`scripts/build-ui-linux.sh`](scripts/build-ui-linux.sh) downloads and checks this automatically. (Headless CLI, MCP, and `zstudio-ui --screenshot` work without `wgpu-native`.)

### Installation

1. Clone the repository:
   ```sh
   git clone https://github.com/aswin402/zstudio.git
   cd zstudio
   ```
2. Verify checks, lints, and the full **309-test** pure-Blood suite:
   ```sh
   blood check && blood lint && blood test
   ```
3. Build the native CLI, MCP server, and desktop Studio UI:
   ```sh
   blood build apps/zstudio-cli --release -o target/zstudio
   blood build apps/zstudio-mcp --release -o target/zstudio-mcp
   ./scripts/build-ui-linux.sh    # or: blood build apps/zstudio-ui -o target/zstudio-ui
   ```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- USAGE EXAMPLES -->
## Usage

### `.zs` DSL at a Glance

One compact script models watertight 3D CAD, PhotoCraft retouching/warps/layer styles, FilmCraft NLE markers/multicam, and automated polyphonic music — exporting to PNG, layered `.psd`, `.fcpxml`, and H.264+FLAC `.mp4`:

```zs
units("mm")

env("showroom", intensity=0.82, rot=28, bg=false, blur=0.25)
light(type="rect", pos=[-20, -24, 24], target=[0, 0, 10], color="#38bdf8", intensity=4.2, size=[18, 10])
light(type="rect", pos=[22, -16, 22], target=[0, 0, 10], color="#f59e0b", intensity=3.8, size=[16, 9])

plinth = cyl(15.5, 2.8, 56, z0=0) | bevel(top_rim, 0.7, 3)
  | mat("carbon", color="#111620", metallic=0.25, roughness=0.34, texture="carbon", clearcoat=0.72)
prism = icosphere(4.6, 2) | smooth(60) | move(0, 0, 10.0)
  | mat("glass", color="#7dd3fc", transmission=0.90, ior=1.58, dispersion=0.45, roughness=0.04)

comp "studio_pro" 1280x720 @24fps 3s {
  bg("#070a12")
  marker(at=0.0s, label="Intro", color="#38bdf8", kind="chapter")
  marker(at=0.85s, label="Warp Peak", color="#f59e0b", kind="point")
  audio_fx(normalize=-14.0, denoise=0.20, gate_db=-52.0, deess=0.25, comp_db=-12.0, limiter=-1.0)
  grade(curve_r=[[0,0],[0.55,0.59],[1,1]], curve_b=[[0,0],[0.25,0.29],[1,0.95]], levels=[0.0, 1.04, 0.98], levels_out=[0.025, 0.98])

  stage3d(["plinth", "prism"], name="hero3d", view="iso", transparent=true, x=160, y=10, w=960, h=640, z=2, sharpen=0.35)
  circle(name="flare", cx=640, cy=255, r=140, z=3, fill="#244d8f", opacity=0.32, blur=36, blend="color_dodge")
  rect(
    name="warp_ribbon", x=180, y=496, w=920, h=48, rx=24, z=4,
    fill="#2484b5", fill_to="#cf8630", grad_dir="h",
    bevel_emboss=true, bevel_depth=4, bevel_size=6,
    puppet_pins=[[260, 520, 260, 496], [510, 520, 510, 558], [770, 520, 770, 482], [1020, 520, 1020, 536]]
  )
  anim("warp_ribbon", "pin_1_y", 558, 488, start=0s, dur=3s, ease="in_out_sine", yoyo=true)
  score("Dm9:h Bbmaj7:h C6:h", patch="pad", name="warm_pad", gain=0.48, j_cut=-0.04s, l_cut=0.08s)
  anim("warm_pad", "gain", 0.34, 0.62, start=0s, dur=3s, ease="in_out_sine")
  text("ZSTUDIO V0.2.0", name="title", size=36, x=52, y=54, w=760, h=48, color="#f8fafc", z=10)
}
```

### CLI Workflows

```sh
# Strict lint, broadcast QA audit, and multi-format PNG + layered PSD + FCPXML v1.10 export on Showcase 15
./target/zstudio lint --strict examples/photocraft-filmcraft-studio/studio_pro.zs
./target/zstudio audit --strict examples/photocraft-filmcraft-studio/studio_pro.zs --at 0.85
./target/zstudio eval --strict --at 0.85 \
  --out out/studio_pro.png --out out/studio_pro.psd --out out/studio_pro.fcpxml \
  examples/photocraft-filmcraft-studio/studio_pro.zs

# Render 48-spp volumetric god-ray path-traced beauty still & universal H.264 + fLaC MP4 (Showcase 14)
./target/zstudio render examples/volumetric-music-world/world.zs --mode pathtrace --samples 48 --bounces 4 --at 0.95 --out out/volumetric_world.png
./target/zstudio eval --strict --out out/world.mp4 examples/volumetric-music-world/world.zs

# Export editorial posters to PNG, SVG, Vector PDF 1.7, and layered PSD
./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.pdf

# Inspect CAD manifold metrics & export GLB, analytic STEP AP214, and 4-view blueprint SVG in one turn
./target/zstudio inspect examples/mechanical-watch/watch.zs
./target/zstudio eval --strict \
  --out out/watch.png --out out/watch.glb --out out/watch.step --out out/watch_blueprint.svg \
  examples/mechanical-watch/watch.zs

# Scaffold a starter project or run SSIM perceptual regression diff
./target/zstudio new commercial my-commercial
./target/zstudio diff out/before.png out/after.png --heatmap out/diff.png --threshold 0.98
```

### Native Desktop Studio UI

```sh
./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --color --curve r --dopesheet --at 0.85
./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --gizmo warp --layer warp_ribbon --at 0.85
./target/zstudio-ui examples/volumetric-music-world/world.zs --mixer --at 0.95
./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --gizmo pen --layer ik_arc_curve --at 0.95
./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64
./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope vectorscope --at 1.90
```

- **PhotoCraft Color Curves, Levels & Puppet Warp (`C`, `--curve`, `Shift+W`, `--gizmo warp`):** Interactive **R/G/B/Master Fritsch-Carlson spline Curves** & **`Blk`/`Gam`/`Wht` Levels** inside Color Lab alongside live Broadcast Scopes (`V` cycle **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope**) and Before/After Split Compare (`\`); interactive **MLS Puppet Warp Pin Handles** (`Shift+W` / 5th Gizmo icon) with draggable cyan handles, amber anchors, dashed vectors, and `+ Pin / − Pin / Reset Pins`.
- **FilmCraft NLE Markers, Clip Trim & Broadcast Audio Mixer (`Shift+M`, `Alt+,`/`.`, `D`, `A` / `--mixer`):** Color-coded downward **Timeline Marker flags** & active marker badge on the ruler, **Dopesheet `clips · trim` bars** with draggable in/out handles, **Broadcast Audio Mixer (`A`)** with live BS.1770-4 LUFS (`-14` target tick) + 4× True Peak `dBTP` (`-1.0` ceiling tick) + per-track Mute/Solo/Gain/sidechain strips, **`J` / `K` / `L` Shuttle**, **`B` / `N` Work-Area Loop**, **`P` Proxy ½×**, and live synchronized audio (`M`).
- **3D Viewport, Progressive Path Tracing, Vector Pen, Curves & Live Agent Bridge:** Unclamped **360°×360° orbit** · **`Z`** Cycle 5 Shading Modes (`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`) · **`Shift+G`/`R`/`S`/`E`/`W`** Transform Gizmos, 2D Vector Pen & Puppet Warp · **`G`** Editable Visual Bezier Graph Editor · `--watch` / `--bridge` Live Hot-Reload & Agent Co-Edit Sync · `Ctrl+Z` / `Ctrl+Shift+Z` Undo/Redo · `Ctrl+S` Save `.zs.overrides.json` · `Ctrl+E` Export (`PNG` / `JPG` / `SVG` / `PDF` / **`PSD`** / `MP4` / `MKV` / `GIF` / `OTIO` / `EDL` / **`FCPXML`** / `SRT` / `GLB` / `STEP` / `STL`).

### MCP Server for AI Agents

Run the pure-Blood stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export` — schema `<= 4,400` chars):

```sh
./target/zstudio-mcp --journal .zstudio/tx.journal
```

See **[`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)** for drop-in Claude Code, Cursor, Claude Desktop, and Antigravity configs, and [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md) for the bundled AI agent skill.

### Standalone Community Packages

Install any of the 6 foundational pure-Blood (`caps: []`) libraries into your own Blood `0.0.24` project (click any crate for API highlights & quickstarts):

```sh
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zmotion
```

- [`pkg/zcad/README.md`](pkg/zcad/README.md) — Watertight CAD, procedural terrain/scatter/Voronoi shatter, PBR rasterizer & volumetric BVH path tracer
- [`pkg/zvector/README.md`](pkg/zvector/README.md) — 16-core 2D vector rasterizer, 27 PSD blend modes, SDF Bevel & Emboss, PatchMatch/Poisson retouching, MLS Puppet Warp/Liquify, 16-core Dense Optical Flow (slow-mo/temporal denoise/stabilizer), R/G/B Curves/Levels/OkLab Color Match, Pathfinder booleans, Bezier Pen editor, scopes & Vector PDF 1.7
- [`pkg/zmedia/README.md`](pkg/zmedia/README.md) — Pure-Blood H.264 CAVLC enc/dec, ISO `fLaC` MP4 audio, layered `.psd` v1 enc/dec, 7-patch polyphonic music synth & SMF `.mid` sequencer, STFT voice denoise/gate/de-esser/automation, FFV1-MKV, PNG/JPEG/EXR/GIF & BS.1770-4 DSP
- [`pkg/zfont/README.md`](pkg/zfont/README.md) — Pure-Blood TrueType parser, Bezier outlines, embedded fallback sans, kinetic `split_text`, AA/SDF/MSDF
- [`pkg/zlayout/README.md`](pkg/zlayout/README.md) — Deterministic Flexbox & CSS Grid layout engine with overflow diagnostics
- [`pkg/zmotion/README.md`](pkg/zmotion/README.md) — `254,016,000,000` ticks/sec broadcast timeline, FilmCraft NLE edit algebra (Razor/Ripple/Roll/Slip/Slide/J-L cuts), markers, multicam audio sync, FCPXML v1.10 / `.otio` / `.edl`, expressions, 3D spline rails, 2-bone IK rigging & rigid-body physics

### Supported Export Formats

All **25 export formats** are encoded and muxed in 100% pure native Blood:

| Category | Formats |
|---|---|
| **2D Raster & Layered** | `.png`, `.jpg` (baseline DCT), `.apng`, `.gif`, `.exr` (linear HDR), **`.psd` (layered Adobe Photoshop v1 + PackBits RLE + 27 blend keys)** |
| **Vector & Print** | `.svg` (2D & 4-view dimensioned 3D blueprints), `.pdf` (Vector PDF 1.7), `.lottie.json` |
| **Audio** | `.wav` (PCM16), `.flac` (lossless RFC 9639 FIXED+Rice) |
| **Video** | **`.mp4` (ITU-T H.264 P-slice `avc1` + ISO `fLaC`/`dfLa` lossless audio, or `--codec mjpeg` / `--audio-codec pcm`)**, `.h264` (Annex-B), `.mkv` (RFC 9043 lossless **FFV1 v3** + PCM16 audio), `.ffv1` |
| **NLE & Captions** | **`.fcpxml` (Apple Final Cut Pro / DaVinci Resolve v1.10)**, `.otio` (OpenTimelineIO JSON + `Marker.1`), `.edl` (CMX 3600), `.srt` (SubRip), `.vtt` (WebVTT) |
| **3D & CAD** | `.glb` (glTF 2.0 PBR + UVs + vcolors), `.stl` (binary), `.obj`, `.3mf` (pure-Blood ZIP), `.step` / `.stp` (analytic B-Rep AP214/AP242) |

_Explore the full visual gallery in [`docs/SHOWCASE.md`](docs/SHOWCASE.md), agent setup in [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md), release history in [`CHANGELOG.md`](CHANGELOG.md), and the AI skill in [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md)._

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ROADMAP -->
## Roadmap

- [x] **v0.0.1** — Pure-Blood foundation: 6 standalone `caps: []` community packages, unified IR/DSL/linter, watertight CAD + analytic STEP AP214, studio PBR rasterizer, CLI, 5-tool MCP & Vulkan Studio UI
- [x] **v0.0.2** — Three.js+-class 3D graphics: AgX, `MeshPhysical`, triplanar PBR textures, 5-level PMREM HDRI, Dual-Kawase Bloom, ZSL procedural node shaders & `zstudio.gpu` WGSL render graph
- [x] **v0.0.3** — 16-core 60 FPS parallel rendering, unclamped 360°×360° free orbit, Blender RGB Axis Gizmo, `Clay` mode, Sculta parametric sliders & expandable Dopesheet
- [x] **v0.0.4** — VectorCraft + LightCraft: Mesh Gradients, BackdropBlur, Pathfinder booleans, Raster-to-SVG tracing, Vector PDF 1.7, 32-bit linear + OkLCh Color Lab & Before/After Split Compare
- [x] **v0.0.5** — Motion VFX & Audio DSP: 12 parallel transitions, anamorphic lens flare, 9-voice SFX synth, `-14 LUFS` mastering, FFT `audio_bars()` + `react()` & Visual Graph Editor
- [x] **v0.0.6** — FilmCraft + EffectCraft: `254,016,000,000` ticks/sec timebase, safe expressions, shutter-angle motion blur, nested `precomp()`, 4-point `corner_pin`, pure-Blood video decoders, karaoke `.srt`/`.vtt`, `.otio`/`.edl`, Broadcast Scopes, J/K/L shuttle & `--watch`/`--bridge`
- [x] **v0.0.7** — Pure-Blood ITU-T H.264 CAVLC `.mp4`, direct-manipulation 2D/3D viewport gizmos + Figma snap guides, editable cubic-Bezier graph handles, live PulseAudio playback, 2D optical tracking, 3D Catmull-Rom spline rails, modular `.zs` `import`, `zstudio audit`, `zstudio diff` & `zstudio new`
- [x] **v0.0.8** — 16-core SAH BVH Progressive Path Tracer + 4-pass À-Trous denoiser, H.264 inter-frame P-slices (`3.99×` smaller), ISO `fLaC`/`dfLa` lossless MP4 audio & pure-Blood H.264 Baseline decoder
- [x] **v0.0.9** — Hierarchical 3D rigging (`rig`), analytical 2-bone IK (`ik`), deterministic PGS/SAT 3D rigid-body physics (`physics_world`/`physics`) & interactive 2D Vector Pen / Bezier node editor (`Shift+E` / `--gizmo pen`)
- [x] **v0.1.0** — Flagship Public Milestone: 7-patch polyphonic music synth (`score`) & `.mid` sequencer (`midi`), volumetric god rays in path tracer, watertight terrain/scatter/Voronoi shatter, Broadcast Audio Mixer (`A`) with live BS.1770-4 LUFS/dBTP meter, CI/CD, 6 crate quickstarts, Showcase Book & MCP Guide
- [x] **v0.2.0** — **PhotoCraft + FilmCraft Pro Finishing & NLE Suite:**
    - [x] All 27 ISO/PSD blend modes, SDF `bevel_emboss` & `inner_shadow`, PatchMatch inpainting, Poisson seamless cloning, Guided-Filter Refine Edge, MLS Liquify & animated Puppet Warp (`Shift+W`), R/G/B Curves + Levels + Bilateral/SmartSharpen/HighPass + OkLab Shot Color Match, and layered `.psd` enc/dec (24th format)
    - [x] 16-core Dense Optical Flow (slow-mo synthesis, motion-compensated temporal denoiser, 2D warp stabilizer), formal NLE Edit Algebra (Razor/Ripple/Roll/Slip/Slide/Rate Stretch/J-L cuts), Timeline Markers (`Shift+M`), Multicam + audio cross-correlation sync, STFT spectral voice denoise/gate/LR4 de-esser, automated mixer gain/pan curves, and Apple/Resolve `.fcpxml` v1.10 interchange (25th format)
    - [x] Interactive R/G/B Curves & Levels UI, Puppet Warp pin handles, Timeline Marker flags & Dopesheet clip trim bars in `zstudio-ui` + Showcase 15 (`photocraft-filmcraft-studio`)
- [ ] **v0.3.0** — Next-Gen GPU Compute & Interactive Studio
    - [ ] Hardware-accelerated WebGPU compute path tracer & real-time volumetric viewport pass in `zstudio.gpu`
    - [ ] Sparse `256×256` CoW raster paint & mask brush engine in `zstudio-ui`
    - [ ] macOS (Apple Silicon) & Windows native `zstudio-ui` builds, visual ZSL shader-node graph & multi-track piano-roll MIDI composer

See the [open issues](https://github.com/aswin402/zstudio/issues) for a full list of proposed features and known issues.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTRIBUTING -->
## Contributing

Contributions make the open-source Blood ecosystem stronger. Any contributions you make are **greatly appreciated**.

1. Fork the Project
2. Create your Feature Branch (`git checkout -b feat/amazing-feature`)
3. Run checks and tests (`blood check && blood lint && blood test`)
4. Commit your Changes (`git commit -m 'feat: add amazing feature'`)
5. Push to the Branch (`git push origin feat/amazing-feature`)
6. Open a Pull Request

### Top Contributors

<a href="https://github.com/aswin402/zstudio/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=aswin402/zstudio" alt="ZStudio contributors" />
</a>

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- LICENSE -->
## License

Distributed under the **MIT License**. See [`LICENSE`](LICENSE) for more information.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTACT -->
## Contact

Aswin — [@aswin402](https://github.com/aswin402)

Project Link: [https://github.com/aswin402/zstudio](https://github.com/aswin402/zstudio)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ACKNOWLEDGMENTS -->
## Acknowledgments

ZStudio was inspired by and designed in conversation with great open-source creative & engineering tools:

* [Blood Programming Language](https://github.com/blood-lang) — native systems language powering 100% of ZStudio
* [Sculta](https://github.com/wrong-nebula/sculta) — headless watertight CAD, semantic selectors, analytic STEP lifting, and delta-first MCP ergonomics
* [Remotion](https://github.com/remotion-dev/remotion) & [HyperFrames](https://github.com/heygen-com/hyperframes) — programmatic video compositions & timeline workflows
* [Anime.js](https://github.com/juliangarnier/anime) & [Three.js](https://github.com/mrdoob/three.js) — expressive motion choreography & 3D studio scene design
* [PhotoCraft](https://github.com/storytold/photocraft), [VectorCraft](https://github.com/storytold/vectorcraft) & [LightCraft](https://github.com/storytold/lightcraft) — 27 ISO/PSD blend modes, PatchMatch/Poisson retouching, MLS warps, layered PSD, Pathfinder booleans, mesh gradients, and 32-bit linear OkLCh color grading inspiration
* [FilmCraft](https://github.com/storytold/filmcraft) & [EffectCraft](https://github.com/storytold/effectcraft) — `254,016,000,000` ticks/sec broadcast timebase, dense optical flow, formal NLE edit algebra, video scopes, `.fcpxml`/`.otio`/`.edl`/`.srt` interchange, nested precomps, expressions, shutter-angle motion blur, and live MCP bridge inspiration
* [OpenMotion](https://github.com/nexu-io/openmotion) & [Video-ShotCraft](https://github.com/Vincentwei1021/video-shotcraft) — motion grammar and shotbook choreography ideas
* [wgpu-native](https://github.com/gfx-rs/wgpu-native) — Vulkan/WebGPU desktop rendering backend via Blood `pkg/ui`
* [Best-README-Template](https://github.com/othneildrew/Best-README-Template) — README structure and layout

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- MARKDOWN LINKS & IMAGES -->
[ci-shield]: https://img.shields.io/github/actions/workflow/status/aswin402/zstudio/ci.yml?branch=main&style=for-the-badge&label=CI
[ci-url]: https://github.com/aswin402/zstudio/actions/workflows/ci.yml
[contributors-shield]: https://img.shields.io/github/contributors/aswin402/zstudio.svg?style=for-the-badge
[contributors-url]: https://github.com/aswin402/zstudio/graphs/contributors
[forks-shield]: https://img.shields.io/github/forks/aswin402/zstudio.svg?style=for-the-badge
[forks-url]: https://github.com/aswin402/zstudio/network/members
[stars-shield]: https://img.shields.io/github/stars/aswin402/zstudio.svg?style=for-the-badge
[stars-url]: https://github.com/aswin402/zstudio/stargazers
[issues-shield]: https://img.shields.io/github/issues/aswin402/zstudio.svg?style=for-the-badge
[issues-url]: https://github.com/aswin402/zstudio/issues
[license-shield]: https://img.shields.io/github/license/aswin402/zstudio.svg?style=for-the-badge
[license-url]: https://github.com/aswin402/zstudio/blob/main/LICENSE
[release-shield]: https://img.shields.io/badge/version-0.2.0-f59e0b?style=for-the-badge
[release-url]: https://github.com/aswin402/zstudio/blob/main/CHANGELOG.md
[blood-shield]: https://img.shields.io/badge/Blood-0.0.24-dc2626?style=for-the-badge
[blood-url]: https://github.com/blood-lang
[wgpu-shield]: https://img.shields.io/badge/Vulkan%20%2F%20wgpu--native-v29-18181b?style=for-the-badge&logo=vulkan&logoColor=white
[wgpu-url]: https://github.com/gfx-rs/wgpu-native
[mcp-shield]: https://img.shields.io/badge/MCP-5--Tool%20Stdio-0284c7?style=for-the-badge
[mcp-url]: https://modelcontextprotocol.io/
[step-shield]: https://img.shields.io/badge/CAD-STEP%20AP214%2F242-059669?style=for-the-badge
[step-url]: https://www.iso.org/standard/63141.html
[gltf-shield]: https://img.shields.io/badge/3D-glTF%202.0%20GLB-7c3aed?style=for-the-badge
[gltf-url]: https://www.khronos.org/gltf/
[studio-curves-markers-ui-screenshot]: docs/images/studio-curves-markers-ui.png
