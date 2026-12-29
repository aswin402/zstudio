<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![CI][ci-shield]][ci-url]
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]
[![Release v0.1.0][release-shield]][release-url]
[![Blood 0.0.24][blood-shield]][blood-url]

<!-- PROJECT LOGO & HERO -->
<br />
<div align="center">
  <a href="https://github.com/aswin402/zstudio">
    <img src="docs/images/logo.svg" alt="ZStudio Logo" width="84" height="84">
  </a>

  <h3 align="center">ZStudio</h3>

  <p align="center">
    A <strong>100% pure-Blood</strong>, zero-external-binary creative studio engine for both <strong>AI agents</strong> and <strong>humans</strong> — unifying 2D vector graphics, SVG/Lottie/PDF design, kinetic video &amp; VFX, watertight 3D CAD &amp; procedural worlds, volumetric path tracing, polyphonic music/MIDI synthesis, pure-Blood H.264/FLAC/FFV1 export, a native Vulkan desktop Studio UI, and a 5-tool MCP server.
    <br />
    <a href="CHANGELOG.md"><strong>Release Notes (v0.1.0) »</strong></a>
    <br />
    <br />
    <a href="docs/SHOWCASE.md">Showcase Book (14 Scenes)</a>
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
        <li><a href="#supported-export-formats">Supported Export Formats (23 Pure-Blood Formats)</a></li>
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

[![ZStudio Native Vulkan Studio — Volumetric Music World, Procedural Terrain, Voronoi Shatter & Broadcast Audio Mixer with Live BS.1770-4 LUFS/dBTP Meter][studio-mixer-ui-screenshot]](examples/volumetric-music-world/world.zs)

<div align="center">
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-volumetric-world.png" alt="ZStudio v0.1.0 Flagship — Volumetric God Rays, Procedural Canyon Terrain, Voronoi Shatter & Polyphonic Music Synth" /><br />
        <sub><strong>Volumetric God Rays, Terrain, Voronoi Shatter &amp; Music</strong> — 48-spp BVH volumetric shafts, canyon terrain, Poisson crystal scatter, 6 shattered shards &amp; 4-track polyphonic synth (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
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
        <img src="docs/images/studio-graph-bezier-ui.png" alt="ZStudio Native Vulkan Studio — Editable Cubic-Bezier Graph Handles, Spline Camera Rails & Live Audio" /><br />
        <sub><strong>Editable Cubic-Bezier Curves &amp; Spline Rails</strong> — Draggable tangent handles, modular <code>import</code>, live audio &amp; pure-Blood H.264 P-slice + <code>fLaC</code> MP4 (<a href="examples/spline-cinema-launch/launch.zs"><code>launch.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-scopes-vectorscope-ui.png" alt="ZStudio Broadcast Commercial — 4-Point Corner-Pin Precomp, Karaoke SRT & Rec.709 YUV Vectorscope" /><br />
        <sub><strong>Broadcast Scopes &amp; EffectCraft Compositor</strong> — Rec.709 YUV Vectorscope + skin-tone line, 4-point <code>corner_pin</code> nested <code>precomp</code>, shutter blur &amp; karaoke <code>.srt</code> (<a href="examples/broadcast-commercial/commercial.zs"><code>commercial.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-photo-split-ui.png" alt="ZStudio LightCraft Color Lab — Kodak Portra 400 & Before/After Split Compare" /><br />
        <sub><strong>LightCraft Linear + OkLCh Color Lab</strong> — Live Histogram/Scopes, Kodak Portra grade, halation, grain &amp; Before/After split wipe (<a href="examples/photo-color-studio/studio.zs"><code>studio.zs</code></a>)</sub>
      </td>
    </tr>
  </table>
  <p><em>Browse all 14 visual showcases &amp; copy-paste commands in the <a href="docs/SHOWCASE.md"><strong>ZStudio Showcase Book »</strong></a></em></p>
</div>

### Why ZStudio

Most creative pipelines split across incompatible stacks — headless Chromium + FFmpeg for motion graphics, heavy C++ kernels for CAD, separate DAWs for music, and fragile scripts for AI agents. **ZStudio** builds the entire studio natively from scratch in **Blood `0.0.24`**:

- **Zero External Runtime Binaries:** No FFmpeg, no Chromium, no Blender, no Node, no Python required at runtime. Every codec, rasterizer, TrueType parser, CAD kernel, path tracer, STEP exporter, and polyphonic music synthesizer is pure native Blood.
- **Dual-Audience Design (Humans + AI Agents):** Humans get a silky-smooth native Vulkan desktop Studio UI (`zstudio-ui`) powered by **16-core parallel 2D, VFX & 3D rendering**, **live progressive SAH BVH Path Tracing (`Pathtrace` mode + volumetric god rays + À-Trous denoiser)**, **unclamped 360°×360° free orbit** with smooth camera damping, **interactive 2D/3D Move/Rotate/Scale Viewport Transform Gizmos** with **Figma smart snap guides**, an **interactive 2D Vector Pen & Cubic-Bezier Node Editor (`Shift+E` / `--gizmo pen`)**, a **Multi-Track Broadcast Audio Mixer (`A` / `--mixer`) with live BS.1770-4 LUFS & 4× True Peak `dBTP` metering**, an interactive **Blender 3D RGB Axis Gizmo**, 5 shading modes (`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`), `Focus`/`Isolate`/`Turntable`, **Sculta live parametric sliders & engineering metrics**, a **LightCraft + FilmCraft Color Lab** (switchable **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope** with skin-tone I-line, 8 grading sliders, draggable Before/After Split Compare `\`), instant 2D canvas Pan & Zoom, **J/K/L shuttle playback**, **B/N work-area In/Out loop**, **Proxy ½× preview (`P`)**, **live synchronized audio playback (`M`)**, **live hot-reload & agent co-edit bridge (`--watch` / `--bridge`)**, an expandable **Blender Dopesheet** with live **Audio Waveform + Beat Markers**, an **editable Visual Bezier Graph Editor (`G`)** with draggable keyframes & cyan/violet cubic-Bezier tangent handles, RAM frame caching, and direct multi-format export. AI agents get a compact modular `.zs` pipe DSL (`import`, `<= 2,400` chars core spec + GBNF grammar), a 5-tool transactional MCP server (`<= 4,400` chars schema; see [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)) with automatic rollback, delta-first spatial diffs, exact 4-state contact verification, **`zstudio audit`** perceptual/broadcast QA, **`zstudio diff`** SSIM regression diffs, and **`zstudio new <template>`** scaffolding.
- **Polyphonic Music/MIDI Synth, Pure-Blood H.264/FLAC Video, FilmCraft NLE & EffectCraft Compositing:** Pure-Blood **7-patch stereo polyphonic music synthesizer (`score(...)`)** (`SubBass`, `SuperSaw`, `ElectricPiano`, `WarmPad`, `Pluck`, `BellFm`, `Bass808`) and **Standard MIDI (`.mid`) SMF 0/1 parser & encoder (`midi(...)`)**, clean-room **ITU-T H.264 Constrained Baseline CAVLC** encoder with **inter-frame P-slices (`3.99×` smaller)**, **ISO `fLaC` (`dfLa`) lossless MP4 audio (`4.67×` smaller)**, AND a **pure-Blood H.264 Baseline decoder (`decode_mp4_h264`)** so `video("clip.mp4")` imports real H.264 footage with zero FFmpeg! Plus exact **`254,016,000,000` ticks/sec** broadcast timebase, **3D Catmull-Rom spline camera/object rails (`follow_path` + `look_at`)**, **2D Pyramid NCC + sub-pixel Lucas–Kanade optical tracker (`track_point` / `track_quad`)**, **shutter-angle linear motion blur (`motion_blur`)**, **nested `precomp()`**, **Adjustment Layers (`adjust()`)**, **Track Mattes**, safe **motion expressions (`expr()`)**, 16-core **`chroma_key`**, **`turbulent_displace`**, **`fractal_noise`**, 4-point **`corner_pin`**, **`echo`**, beat-reactive **`particles`**, 12 transitions, native **`.srt`/`.vtt` karaoke `captions()`** + SMPTE **`timecode()`**, **`.otio` & `.edl`** interchange, 9-voice SFX/drum synth, **sidechain ducking**, **compressor**, **3-band EQ**, `-14 LUFS` mastering, and live FFT `audio_bars()` + `react()` visuals.
- **Volumetric Path Tracing, Procedural 3D Worlds, Rigging/IK, Rigid-Body Physics & Watertight CAD:** 16-core **SAH BVH Progressive Path Tracer (`--mode pathtrace`)** with **volumetric participating media / god rays** (`fog(volumetric=true)`), multi-bounce GI color bleed, `RectArea` soft penumbras, Veach MIS HDRI sampling, rainbow chromatic glass dispersion, thin-lens bokeh DoF, and **4-pass AOV-guided À-Trous denoising**; **watertight procedural 3D `terrain`**, **Poisson-disk surface `scatter`**, and **watertight 3D Voronoi `shatter`**; **hierarchical 3D parent-child rigging (`rig()`)**, **analytical 2-bone inverse kinematics (`ik()`)**, and **deterministic 3D rigid-body drop/bounce/tumble physics (`physics_world()` / `physics()`)**; alongside general polyhedral curved bevels, $C^2$ smooth SDF booleans, 2D sketch booleans, 3D Bezier/NURBS sweeps, post-boolean analytic B-Rep STEP AP214 lifting, **AgX**, **`MeshPhysical`**, triplanar PBR textures, **5-level PMREM HDRI**, **Dual-Kawase HDR Bloom**, and **ZSL procedural node shaders**.
- **VectorCraft + LightCraft 2D, SVG & Photo Finishing:** Pure-Blood PNG/JPEG/EXR decoding (`image()` & `svg()`), **linear-light Catmull-Rom Mesh Gradients**, frosted **`BackdropBlur`**, **`OuterGlow`/`InnerGlow`**, **`TextOnPath`**, custom `.ttf` fonts, exact **Pathfinder curve booleans** (`punite`/`psub`/`pintersect`/`pxor`/`poffset`/`pexpand`), **Raster-to-SVG Image Tracing** (`trace()` -> 2D SVG or 3D `extrude2d`), **Vector PDF 1.7 export**, and a **32-bit linear + OkLCh Color Grading** stack (exposure, contrast, highlights/shadows, clarity, 3-way OkLCh wheels, 8-band HSL, 1024-LUT tone curves, `.cube` 3D LUTs, composable local masks, optical halation, and physical film grain).
- **Reusable Pure-Blood Community Packages:** All 9 engine packages under `pkg/` declare `caps: []` (zero host I/O, zero FFI) and can be consumed directly in any Blood project.

### Workspace Architecture

| Layer | Package | Path | Description |
|---|---|---|---|
| **Community (`caps: []`)** | `zlayout` | [`pkg/zlayout`](pkg/zlayout) | Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation |
| **Community (`caps: []`)** | `zfont` | [`pkg/zfont`](pkg/zfont) | TrueType (`glyf`/`loca`/`cmap`) parser, outlines, kinetic `split_text`, fallback glyphs, AA/SDF/MSDF |
| **Community (`caps: []`)** | `zmedia` | [`pkg/zmedia`](pkg/zmedia) | Pure-Blood **ITU-T H.264 CAVLC enc/dec** (P-slices + `avc1`/`avcC` MP4 + `.h264`), **ISO `fLaC`/`dfLa` lossless MP4 audio**, **7-patch polyphonic music synth & SMF `.mid` sequencer (`music.blood`)**, PNG/JPEG/APNG/GIF89a/EXR/WAV/FLAC (enc/dec), MP4-MJPEG & RFC 9043 FFV1 v3 MKV (enc/dec), `.srt`/`.vtt` captions & SMPTE timecode, 9-voice SFX synth, sidechain ducking/compressor/3-band EQ/`-14 LUFS` DSP, FFT spectrum/beats/waveform |
| **Community (`caps: []`)** | `zvector` | [`pkg/zvector`](pkg/zvector) | 16-core parallel 2D AA rasterizer, Mesh Gradients, BackdropBlur, glows, TextOnPath, Pathfinder booleans, Interactive Bezier Pen editor (`path_edit.blood`), Raster-to-SVG tracer, 12 transitions & VFX (`vfx.blood`), EffectCraft compositing (`compositing.blood`), 2D Optical Motion Tracker (`tracker.blood`), SSIM / Visual QA Audit (`audit.blood`), Broadcast Scopes (`scopes.blood`), LightCraft 32-bit linear + OkLCh grading & `.cube` LUTs, SVG, Lottie & Vector PDF 1.7 |
| **Community (`caps: []`)** | `zcad` | [`pkg/zcad`](pkg/zcad) | Watertight polyhedral 3D/CAD kernel, 2D sketch booleans, curves/sweep, smooth SDF, **procedural watertight terrain/scatter/Voronoi shatter (`world.blood`)**, **16-core SAH BVH Progressive Path Tracer with Volumetric God Rays + À-Trous Denoiser (`pathtrace.blood`)**, AgX + MeshPhysical + PMREM HDRI + ZSL node shader renderer, STL/OBJ/GLB import & GLB/STL/OBJ/3MF/analytic STEP export |
| **Community (`caps: []`)** | `zmotion` | [`pkg/zmotion`](pkg/zmotion) | Exact `254,016,000,000` ticks/sec broadcast timeline DAG, safe motion expressions (`expr.blood`), interactive Bezier curve editor (`edit.blood`), 3D Catmull-Rom arc-length spline rails (`motion_path.blood`), hierarchical 3D rigging & 2-bone IK (`rig.blood`), deterministic 3D rigid-body physics (`physics.blood`), OpenTimelineIO `.otio` & CMX 3600 `.edl` interchange, springs, stagger grids, `BRAND.md`, 16 `SHOTBOOK` recipes |
| **Engine (`caps: []`)** | `zstudio.ir` | [`pkg/zstudio/ir`](pkg/zstudio/ir) | Unified 2D+3D Scene/Timeline IR, `.zs.overrides.json` (including per-track audio mixer overrides), CoW `tx` journal, 4-state static linter, deterministic evaluator |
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
2. Verify checks, lints, and the full **285-test** pure-Blood suite:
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

One compact script models watertight 3D CAD, procedural worlds, volumetric god rays, physics-driven Voronoi fracture, vector HUDs, and polyphonic synthesized music:

```zs
units("mm")

// Backlit twin volumetric spotlights + dark midnight fog for crisp crepuscular shafts
env("cyber", intensity=0.52, rot=22, bg=true, blur=0.35)
light(type="spot", pos=[-12, 18, 36], target=[2, -4, 6], color="#38bdf8", intensity=30.0, angle=32, penumbra=0.32, shadow=true)
light(type="spot", pos=[18, 16, 34], target=[-4, -3, 6], color="#f59e0b", intensity=32.0, angle=30, penumbra=0.34, shadow=true)
fog(color="#091828", density=0.010, volumetric=true, anisotropy=0.74, steps=20)

// Watertight procedural canyon terrain + Poisson-disk scattered glowing quartz crystals
landscape = terrain(42.0, 42.0, 7.2, res=30, scale=0.072, octaves=4, kind="canyon", seed=11)
  | mat("slate_terrain", color="#273244", metallic=0.22, roughness=0.62, texture="grain")

_crystal = cone(0.92, 0.10, 4.6, 6, z0=0) | scale(1.0, 0.78, 1.0)
crystals = landscape | scatter(_crystal, count=16, min_dist=5.2, align="normal", seed=19)
  | move(0, 0, 0.35)
  | mat("crystal", color="#38bdf8", transmission=0.55, ior=1.55, emissive="#0ea5e9", emissive_strength=1.65)

// Watertight 3D Voronoi-shattered relic (6 watertight shards -> shard_0..shard_5)
_relic = box(5.4, 5.4, 5.4) | bevel(all, 0.35, 2) | move(0, -1.5, 15.8)
  | mat("gold", color="#f5b841", metallic=0.92, roughness=0.16, clearcoat=0.75)
group("shard", _relic | shatter(pieces=6, seed=7, gap=0.32))

// Unified 2D HUD + 3D physics burst + 4-track polyphonic music composition
comp "volumetric_world" 1280x720 @24fps 3s {
  bg("#050912")
  audio_fx(normalize=-14.0, comp_db=-12.0, eq_low=1.6, eq_high=1.4, reverb=0.18, limiter=-1.0)
  physics_world(gravity=-34.0, floor_z=6.2, substeps=180)
  physics("shard_0", shape="box", vel=[-6.2, -3.5, 6.2], ang_vel=[1.8, -1.2, 0.9], start=0.25s)
  physics("shard_1", shape="box", vel=[6.5, -2.8, 7.0], ang_vel=[-1.5, 2.0, -1.1], start=0.25s)

  seq "overture" 3s {
    score("Am7:h Fmaj7:h Cmaj7:h", patch="pad", name="warm_pad", gain=0.46, duck_by="lead_keys", duck_db=-7.5)
    score("A4:q C5:q E5:q. G5:e F5:q E5:q", patch="epiano", name="lead_keys", at=0.10s, gain=0.58)
    score("A2:h F2:h C2:h", patch="808", name="bass_808", gain=0.60)
    stage3d(["landscape", "crystals", "shard_0", "shard_1", "shard_2", "shard_3", "shard_4", "shard_5"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    audio_bars(name="spec", x=68, y=590, w=230, h=64, bands=16, mirror=true, fill="#38bdf8", fill_to="#f59e0b", z=8)
    text("ZSTUDIO V0.1.0", name="title", split="words", enter="slide_up", size=38, x=48, y=64, w=700, h=48, color="#f8fafc", z=10)
  }
  grade(preset="cinematic", exposure=0.06, contrast=0.08, saturation=-0.10, halation=0.18, vignette=0.22)
}
```

### CLI Workflows

```sh
# Strict static lint & perceptual/broadcast audio QA audit on Showcase 14
./target/zstudio lint --strict examples/volumetric-music-world/world.zs
./target/zstudio audit --strict examples/volumetric-music-world/world.zs --at 0.95

# Render 48-spp volumetric god-ray path-traced beauty still & universal H.264 + fLaC MP4
./target/zstudio render examples/volumetric-music-world/world.zs --mode pathtrace --samples 48 --bounces 4 --at 0.95 --out out/volumetric_world.png
./target/zstudio eval --strict --out out/world.mp4 examples/volumetric-music-world/world.zs

# Export editorial posters to PNG, SVG, and pure-Blood Vector PDF 1.7
./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.pdf

# Inspect CAD manifold metrics & export GLB, analytic STEP AP214, and 4-view blueprint SVG in one turn
./target/zstudio inspect examples/mechanical-watch/watch.zs
./target/zstudio eval --strict \
  --out out/watch.png --out out/watch.glb --out out/watch.step --out out/watch_blueprint.svg \
  examples/mechanical-watch/watch.zs

# Render Cycles-class 64-spp 5-bounce BVH Path Traced beauty stills (with À-Trous denoiser)
./target/zstudio render examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64 --bounces 5 --out out/pathtrace_beauty.png

# Scaffold a starter project, compare SSIM regression diffs, or export NLE interchange (.mkv/.otio/.edl/.srt)
./target/zstudio new commercial my-commercial
./target/zstudio diff out/before.png out/after.png --heatmap out/diff.png --threshold 0.98
./target/zstudio eval --strict --out out/commercial.mkv --out out/commercial.otio --out out/commercial.edl --out out/commercial.srt examples/broadcast-commercial/commercial.zs
```

### Native Desktop Studio UI

```sh
./target/zstudio-ui examples/volumetric-music-world/world.zs --mixer --at 0.95
./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --gizmo pen --layer ik_arc_curve --at 0.95
./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64
./target/zstudio-ui examples/spline-cinema-launch/launch.zs --graph --graph-track 0 --at 1.65
./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope vectorscope --at 1.90
./target/zstudio-ui examples/photo-color-studio/studio.zs --color --split
./target/zstudio-ui examples/mechanical-watch/watch.zs --view iso
```

- **Broadcast Audio Mixer & Live LUFS Meter (`A` / `--mixer`):** Dedicated Audio Mixer tab displaying an ITU-R BS.1770-4 **LUFS** loudness meter (`-14` target tick), 4× oversampled **True Peak `dBTP`** bar (`-1.0` ceiling tick), clip counter, detected BPM, active Master Bus DSP chips, and per-track `M` (Mute) / `S` (Solo) / Gain fader strips with `← <duck_by>` sidechain badges — saved non-destructively to `.zs.overrides.json` with single-step undo/redo.
- **3D Viewport, Progressive Path Tracing, Transform Gizmos & 2D Vector Pen:** Left-drag for unclamped **360°×360° free orbit** with smooth damping · **`Z`** Cycle 5 Shading Modes (**`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`**) · **`Shift+G` / `Shift+R` / `Shift+S` / `Shift+E`** toggle interactive **2D/3D Move / Rotate / Scale Viewport Gizmos** (with Figma snap guides) and **2D Vector Pen / Bezier Node Editor** · Click any 3D part to select · `F` Focus · `/` Isolate · `T` Turntable · Click top-right RGB Axis Gizmo to snap views · `W` Wireframe · `X` Section · `E` Cycle HDRI · `H` Telemetry HUD · `1`–`7` Camera presets.
- **Broadcast Scopes, Editable Bezier Curves, Live Audio & Agent Bridge:** `C` **Color Lab** (`V` cycle **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope**) · `\` draggable **Before/After Split Compare** · `Space` Play/Pause (**with live synchronized audio**, `M` mute) · **`J` / `K` / `L` Shuttle** · **`B` / `N` Work-Area Loop** · **`P` Proxy ½×** · `--watch` / `--bridge` **Live Hot-Reload & Agent Co-Edit Sync** · `D` **Dopesheet + Audio Waveform** · `G` **Editable Visual Bezier Graph Editor** · `Ctrl+Z` / `Ctrl+Shift+Z` Undo/Redo · `Ctrl+S` Save `.zs.overrides.json` · `Ctrl+E` Export (`PNG` / `JPG` / `SVG` / `PDF` / `MP4` / `MKV` / `GIF` / `OTIO` / `EDL` / `SRT` / `GLB` / `STEP` / `STL`).

### MCP Server for AI Agents

Run the pure-Blood stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export` — schema `<= 4,400` chars):

```sh
./target/zstudio-mcp --journal .zstudio/tx.journal
```

See **[`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)** for drop-in Claude Code, Cursor, Claude Desktop, and Antigravity configs, and [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md) for the bundled AI agent skill.

### Standalone Community Packages

Install any of the 6 foundational pure-Blood (`caps: []`) libraries into your own Blood `0.0.24` project (click any crate for API highlights & quickstarts):

```sh
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/zmotion
```

- [`pkg/zcad/README.md`](pkg/zcad/README.md) — Watertight CAD, procedural terrain/scatter/Voronoi shatter, PBR rasterizer & volumetric BVH path tracer
- [`pkg/zvector/README.md`](pkg/zvector/README.md) — 16-core 2D vector rasterizer, Pathfinder booleans, Bezier Pen editor, LightCraft OkLCh color lab, EffectCraft VFX, scopes & Vector PDF 1.7
- [`pkg/zmedia/README.md`](pkg/zmedia/README.md) — Pure-Blood H.264 CAVLC enc/dec, ISO `fLaC` MP4 audio, 7-patch polyphonic music synth & SMF `.mid` sequencer, FFV1-MKV, PNG/JPEG/EXR/GIF & BS.1770-4 DSP
- [`pkg/zfont/README.md`](pkg/zfont/README.md) — Pure-Blood TrueType parser, Bezier outlines, embedded fallback sans, kinetic `split_text`, AA/SDF/MSDF
- [`pkg/zlayout/README.md`](pkg/zlayout/README.md) — Deterministic Flexbox & CSS Grid layout engine with overflow diagnostics
- [`pkg/zmotion/README.md`](pkg/zmotion/README.md) — `254,016,000,000` ticks/sec broadcast timeline, expressions, 3D spline rails, 2-bone IK rigging, rigid-body physics & `.otio`/`.edl`

### Supported Export Formats

All **23 export formats** are encoded and muxed in 100% pure native Blood:

| Category | Formats |
|---|---|
| **2D Raster** | `.png`, `.jpg` (baseline DCT), `.apng`, `.gif`, `.exr` (linear HDR) |
| **Vector & Print** | `.svg` (2D & 4-view dimensioned 3D blueprints), `.pdf` (Vector PDF 1.7), `.lottie.json` |
| **Audio** | `.wav` (PCM16), `.flac` (lossless RFC 9639 FIXED+Rice) |
| **Video** | **`.mp4` (ITU-T H.264 P-slice `avc1` + ISO `fLaC`/`dfLa` lossless audio, or `--codec mjpeg` / `--audio-codec pcm`)**, `.h264` (Annex-B), `.mkv` (RFC 9043 lossless **FFV1 v3** + PCM16 audio), `.ffv1` |
| **NLE & Captions** | `.otio` (OpenTimelineIO JSON), `.edl` (CMX 3600), `.srt` (SubRip), `.vtt` (WebVTT) |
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
- [x] **v0.1.0** — **Flagship Public Milestone Release:**
    - [x] Pure-Blood 7-patch stereo polyphonic music synthesizer (`score(...)`) & Standard MIDI (`.mid`) SMF 0/1 parser/encoder (`midi(...)`)
    - [x] Volumetric participating media / god rays in the BVH Path Tracer (`fog(volumetric=true)`), watertight procedural 3D `terrain`, Poisson-disk surface `scatter` & watertight 3D Voronoi `shatter`
    - [x] Multi-Track Broadcast Audio Mixer (`A` / `--mixer`) with live BS.1770-4 LUFS & 4× True Peak `dBTP` metering in `zstudio-ui` + Showcase 14 (`volumetric-music-world`)
    - [x] GitHub Actions CI & tag-release workflows, 6 standalone Blood community crate quickstarts, [`docs/SHOWCASE.md`](docs/SHOWCASE.md) & [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)
- [ ] **v0.2.0** — Next-Gen GPU & Collaborative Studio
    - [ ] Full hardware-accelerated WebGPU compute path tracer & real-time volumetric viewport pass in `zstudio.gpu`
    - [ ] macOS (Apple Silicon) & Windows cross-platform `zstudio-ui` release builds
    - [ ] Interactive visual shader-node graph editor & multi-track piano-roll MIDI composer in `zstudio-ui`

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
* [VectorCraft](https://github.com/storytold/vectorcraft) & [LightCraft](https://github.com/storytold/lightcraft) — exact 2D Pathfinder booleans, mesh gradients, raster-to-SVG tracing, and 32-bit linear OkLCh color grading inspiration
* [FilmCraft](https://github.com/storytold/filmcraft) & [EffectCraft](https://github.com/storytold/effectcraft) — `254,016,000,000` ticks/sec broadcast timebase, video scopes, NLE ergonomics, `.otio`/`.edl`/`.srt` interchange, nested precomps, expressions, shutter-angle motion blur, and live MCP bridge inspiration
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
[release-shield]: https://img.shields.io/badge/version-0.1.0-f59e0b?style=for-the-badge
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
[studio-mixer-ui-screenshot]: docs/images/studio-mixer-ui.png
