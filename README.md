<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]
[![Release v0.0.9][release-shield]][release-url]
[![Blood 0.0.24][blood-shield]][blood-url]

<!-- PROJECT LOGO & HERO -->
<br />
<div align="center">
  <a href="https://github.com/aswin402/zstudio">
    <img src="docs/images/logo.svg" alt="ZStudio Logo" width="84" height="84">
  </a>

  <h3 align="center">ZStudio</h3>

  <p align="center">
    A <strong>100% pure-Blood</strong>, zero-external-binary creative studio engine for both <strong>AI agents</strong> and <strong>humans</strong> — unifying 2D vector graphics, SVG/Lottie animation, kinetic typography, watertight 3D/CAD modeling, audio synthesis, lossless video export, a live native Vulkan desktop UI, and a 5-tool MCP server.
    <br />
    <a href="CHANGELOG.md"><strong>Release Notes (v0.0.9) »</strong></a>
    <br />
    <br />
    <a href="#usage">View Showcases</a>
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

[![ZStudio Native Vulkan Studio — Pure-Blood 16-Core SAH BVH Progressive Path Tracer & À-Trous Denoiser][studio-pathtrace-ui-screenshot]](examples/pathtrace-studio/studio_pt.zs)

<div align="center">
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-pen-ui.png" alt="ZStudio Interactive 2D Vector Pen, 2-Bone IK Robotics & Rigid-Body Physics Studio" /><br />
        <sub><strong>2-Bone IK, 3D Rigid-Body Physics &amp; 2D Vector Pen</strong> — Articulated IK robot arm, hierarchical rigs, PGS/SAT drop physics &amp; interactive Bezier Pen node handles (<a href="examples/robotics-physics-studio/studio_rig.zs"><code>studio_rig.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/showcase-pathtrace.png" alt="ZStudio 64-spp 5-Bounce BVH Path Tracer — Multi-Bounce GI, Glass Dispersion & RectArea Soft Shadows" /><br />
        <sub><strong>64-spp 5-Bounce Pure-Blood Path Tracer</strong> — Multi-bounce GI color bleed, rainbow chromatic glass dispersion, mirror gold &amp; <code>RectArea</code> soft shadows (<a href="examples/pathtrace-studio/studio_pt.zs"><code>studio_pt.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-graph-bezier-ui.png" alt="ZStudio Native Vulkan Studio — Editable Cubic-Bezier Graph Handles, Spline Camera Rails & Live Audio" /><br />
        <sub><strong>Editable Cubic-Bezier Curves &amp; Spline Rails</strong> — Draggable tangent handles, modular <code>import</code>, live audio &amp; pure-Blood H.264 P-slice + <code>fLaC</code> MP4 (<a href="examples/spline-cinema-launch/launch.zs"><code>launch.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-scopes-vectorscope-ui.png" alt="ZStudio Broadcast Commercial — 4-Point Corner-Pin Precomp, Karaoke SRT & Rec.709 YUV Vectorscope" /><br />
        <sub><strong>Broadcast Scopes &amp; EffectCraft Compositor</strong> — Rec.709 YUV Vectorscope + skin-tone line, 4-point <code>corner_pin</code> nested <code>precomp</code>, shutter blur &amp; karaoke <code>.srt</code> (<a href="examples/broadcast-commercial/commercial.zs"><code>commercial.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-photo-split-ui.png" alt="ZStudio LightCraft Color Lab — Kodak Portra 400 & Before/After Split Compare" /><br />
        <sub><strong>LightCraft Linear + OkLCh Color Lab</strong> — Live Histogram/Scopes, Kodak Portra grade, halation, grain &amp; Before/After split wipe (<a href="examples/photo-color-studio/studio.zs"><code>studio.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/showcase-editorial.png" alt="ZStudio Editorial Vector Poster — Mesh Gradient, Frosted Glass & Pathfinder" /><br />
        <sub><strong>VectorCraft-Class Editorial Poster</strong> — 3×3 linear-light Mesh Gradient, Frosted Backdrop Blur, Pathfinder booleans, curved <code>text_on_path</code>, SVG &amp; PDF 1.7 (<a href="examples/editorial-vector-poster/editorial.zs"><code>editorial.zs</code></a>)</sub>
      </td>
    </tr>
  </table>
</div>

### Why ZStudio

Most creative pipelines split across incompatible stacks — headless Chromium + FFmpeg for motion graphics, heavy C++ kernels for CAD, separate tools for SVG/Lottie, and fragile scripts for AI agents. **ZStudio** builds the entire studio natively from scratch in **Blood `0.0.24`**:

- **Zero External Runtime Binaries:** No FFmpeg, no Chromium, no Node, no Python required at runtime. Every codec, rasterizer, TrueType parser, CAD kernel, STEP exporter, and audio synthesizer is pure native Blood.
- **Dual-Audience Design (Humans + AI Agents):** Humans get a silky-smooth native Vulkan desktop Studio UI (`zstudio-ui`) powered by **16-core parallel 2D, VFX & 3D rendering**, **live progressive SAH BVH Path Tracing (`Pathtrace` mode + À-Trous denoiser)**, **unclamped 360°×360° free orbit** with smooth camera damping, **interactive 2D/3D Move/Rotate/Scale Viewport Transform Gizmos** with **Figma smart snap guides**, an **interactive 2D Vector Pen & Cubic-Bezier Node Editor (`Shift+E` / `--gizmo pen`)**, an interactive **Blender 3D RGB Axis Gizmo**, 5 shading modes (`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`), `Focus`/`Isolate`/`Turntable`, **Sculta live parametric sliders & engineering metrics**, a **LightCraft + FilmCraft Color Lab** (switchable **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope** with skin-tone I-line, 8 grading sliders, draggable Before/After Split Compare `\`), instant 2D canvas Pan & Zoom, **J/K/L shuttle playback**, **B/N work-area In/Out loop**, **Proxy ½× preview (`P`)**, **live synchronized audio playback (`M`)**, **live hot-reload & agent co-edit bridge (`--watch` / `--bridge`)**, an expandable **Blender Dopesheet** with live **Audio Waveform + Beat Markers**, an **editable Visual Bezier Graph Editor (`G`)** with draggable keyframes & cyan/violet cubic-Bezier tangent handles, RAM frame caching, and direct multi-format export (`PNG`/`JPG`/`SVG`/`PDF`/`MP4 (H.264+FLAC)`/`MKV`/`GIF`/`OTIO`/`EDL`/`SRT`/`GLB`/`STEP`/`STL`). AI agents get a compact modular `.zs` pipe DSL (`import`, `<= 2,400` chars core spec + GBNF grammar), a 5-tool transactional MCP server (`<= 4,400` chars schema) with automatic rollback, delta-first spatial diffs, exact 4-state contact verification, **`zstudio audit`** perceptual/broadcast QA, **`zstudio diff`** SSIM regression diffs, and **`zstudio new <template>`** scaffolding.
- **Pure-Blood H.264 P-Slice + ISO `fLaC` Video, H.264 Decoder, FilmCraft NLE & EffectCraft Compositing:** Clean-room pure-Blood **ITU-T H.264 Constrained Baseline CAVLC** encoder with **inter-frame P-slices (`3.99×` smaller)**, **ISO `fLaC` (`dfLa`) lossless MP4 audio (`4.67×` smaller)**, AND a **pure-Blood H.264 Baseline decoder (`decode_mp4_h264`)** so `video("clip.mp4")` imports real H.264 footage with zero FFmpeg! Plus exact **`254,016,000,000` ticks/sec** broadcast timebase, **3D Catmull-Rom spline camera/object rails (`follow_path` + `look_at`)**, **2D Pyramid NCC + sub-pixel Lucas–Kanade optical point & 4-corner planar tracker (`track_point` / `track_quad`)**, **true shutter-angle linear motion blur (`motion_blur`)**, **nested `precomp()`**, **Adjustment Layers (`adjust()`)**, **Track Mattes**, safe **motion expressions (`expr()`)**, 16-core **`chroma_key`**, **`turbulent_displace`**, **`fractal_noise`**, 4-point **`corner_pin`**, **`echo`**, beat-reactive **`particles`**, 12 transitions, native **`.srt`/`.vtt` karaoke `captions()`** + SMPTE **`timecode()`**, **`.otio` & `.edl`** interchange, 9-voice SFX/drum synth, **sidechain ducking**, **compressor**, **3-band EQ**, `-14 LUFS` mastering, and live FFT `audio_bars()` + `react()` visuals.
- **VectorCraft + LightCraft 2D, SVG & Photo Finishing:** Pure-Blood PNG/JPEG/EXR decoding (`image()` & `svg()`), **linear-light Catmull-Rom Mesh Gradients**, frosted **`BackdropBlur`**, **`OuterGlow`/`InnerGlow`**, **`TextOnPath`**, custom `.ttf` fonts, exact **Pathfinder curve booleans** (`punite`/`psub`/`pintersect`/`pxor`/`poffset`/`pexpand`), **Raster-to-SVG Image Tracing** (`trace()` -> 2D SVG or 3D `extrude2d`), **Vector PDF 1.7 export**, and a **32-bit linear + OkLCh Color Grading** stack (exposure, contrast, highlights/shadows, clarity, 3-way OkLCh wheels, 8-band HSL, 1024-LUT tone curves, `.cube` 3D LUTs, composable local masks, optical halation, and physical film grain).
- **Cycles-Class Pure-Blood Path Tracing, 3D Rigging/IK, Rigid-Body Physics & Watertight CAD:** 16-core **SAH BVH Progressive Path Tracer (`--mode pathtrace`)** with multi-bounce GI color bleed, `RectArea` soft penumbras, Veach MIS HDRI sampling, rainbow chromatic glass dispersion, thin-lens bokeh DoF, and **4-pass AOV-guided À-Trous denoising**; **hierarchical 3D parent-child rigging (`rig()`)**, **analytical 2-bone inverse kinematics (`ik()`)**, and **deterministic 3D rigid-body drop/bounce/tumble physics (`physics_world()` / `physics()`)**; alongside general polyhedral curved bevels, $C^2$ smooth SDF booleans, shared 2D sketch booleans, 3D Bezier/NURBS sweeps, post-boolean analytic B-Rep STEP AP214 lifting, **AgX**, **`MeshPhysical`**, triplanar PBR textures, **5-level PMREM HDRI**, **Dual-Kawase HDR Bloom**, and **ZSL procedural node shaders**.
- **Reusable Pure-Blood Community Packages:** All 9 engine packages under `pkg/` declare `caps: []` (zero host I/O, zero FFI) and can be consumed directly in any Blood project.

### Workspace Architecture

| Layer | Package | Path | Description |
|---|---|---|---|
| **Community (`caps: []`)** | `zlayout` | [`pkg/zlayout`](pkg/zlayout) | Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation |
| **Community (`caps: []`)** | `zfont` | [`pkg/zfont`](pkg/zfont) | TrueType (`glyf`/`loca`/`cmap`) parser, outlines, kinetic `split_text`, fallback glyphs, AA/SDF/MSDF |
| **Community (`caps: []`)** | `zmedia` | [`pkg/zmedia`](pkg/zmedia) | Pure-Blood **ITU-T H.264 CAVLC enc/dec** (P-slices + `avc1`/`avcC` MP4 + `.h264`), **ISO `fLaC`/`dfLa` lossless MP4 audio**, PNG/JPEG/APNG/GIF89a/EXR/WAV/FLAC (enc/dec), MP4-MJPEG & RFC 9043 FFV1 v3 MKV (enc/dec), `.srt`/`.vtt` captions & SMPTE timecode, 9-voice SFX synth, sidechain ducking/compressor/3-band EQ/`-14 LUFS` DSP, FFT spectrum/beats/waveform |
| **Community (`caps: []`)** | `zvector` | [`pkg/zvector`](pkg/zvector) | 16-core parallel 2D AA rasterizer, Mesh Gradients, BackdropBlur, glows, TextOnPath, Pathfinder booleans, **Interactive Bezier Pen editor (`path_edit.blood`)**, Raster-to-SVG tracer, 12 transitions & VFX (`vfx.blood`), EffectCraft compositing (`compositing.blood`), 2D Optical Motion Tracker (`tracker.blood`), SSIM / Visual QA Audit (`audit.blood`), Broadcast Scopes (`scopes.blood`), LightCraft 32-bit linear + OkLCh grading & `.cube` LUTs, SVG, Lottie & Vector PDF 1.7 |
| **Community (`caps: []`)** | `zcad` | [`pkg/zcad`](pkg/zcad) | Watertight polyhedral 3D/CAD kernel, 2D sketch booleans, curves/sweep, smooth SDF, **16-core SAH BVH Progressive Path Tracer + À-Trous Denoiser (`pathtrace.blood`)**, AgX + MeshPhysical + PMREM HDRI + ZSL node shader renderer, STL/OBJ/GLB import & GLB/STL/OBJ/3MF/analytic STEP export |
| **Community (`caps: []`)** | `zmotion` | [`pkg/zmotion`](pkg/zmotion) | Exact `254,016,000,000` ticks/sec broadcast timeline DAG, safe motion expressions (`expr.blood`), interactive Bezier curve editor (`edit.blood`), 3D Catmull-Rom arc-length spline rails (`motion_path.blood`), **hierarchical 3D rigging & 2-bone IK (`rig.blood`)**, **deterministic 3D rigid-body physics (`physics.blood`)**, OpenTimelineIO `.otio` & CMX 3600 `.edl` interchange, springs, stagger grids, `BRAND.md`, 16 `SHOTBOOK` recipes |
| **Engine (`caps: []`)** | `zstudio.ir` | [`pkg/zstudio/ir`](pkg/zstudio/ir) | Unified 2D+3D Scene/Timeline IR, `.zs.overrides.json`, CoW `tx` journal, 4-state static linter, deterministic evaluator |
| **Engine (`caps: []`)** | `zstudio.dsl` | [`pkg/zstudio/dsl`](pkg/zstudio/dsl) | Compact `.zs` pipe & block DSL parser, formatter, `<= 2,400`-char spec emitter, GBNF grammar |
| **Engine (`caps: []`)** | `zstudio.gpu` | [`pkg/zstudio/gpu`](pkg/zstudio/gpu) | 2-pass BatchedMesh WGSL PBR/PMREM/AgX/Bloom render-graph backend over official `pkg/gpu` with deterministic CPU fallback |
| **Host Binaries** | `zstudio`, `zstudio-mcp`, `zstudio-ui` | [`apps/`](apps) | Native CLI (~3.1 MB), 5-tool stdio MCP server (~2.8 MB), and live Vulkan desktop Studio UI (~3.7 MB) |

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
2. Verify checks, lints, and the full 270-test suite:
   ```sh
   blood check && blood lint && blood test
   ```
3. Build the native CLI, MCP server, and desktop Studio UI:
   ```sh
   blood build apps/zstudio-cli -o target/zstudio
   blood build apps/zstudio-mcp -o target/zstudio-mcp
   ./scripts/build-ui-linux.sh    # or: blood build apps/zstudio-ui -o target/zstudio-ui
   ```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- USAGE EXAMPLES -->
## Usage

### `.zs` DSL at a Glance

One compact script models watertight 3D CAD, 2D parametric sketches, vector graphics, motion sequences, and synthesized audio:

```zs
units("mm")

// Scene lighting: PMREM HDRI environment, RectArea + Point lights, and atmospheric fog
env("cyber", intensity=1.1, bg=true, blur=0.35)
light(type="rect", pos=[24, -22, 26], target=[0, 0, 12], color="#22d3ee", intensity=3.2, size=[18, 10])
light(type="point", pos=[-22, -14, 18], color="#e879f9", intensity=3.6)
fog(color="#060914", density=0.006)

// Chamfered woven carbon-fiber plinth seated on z=0
plinth = cyl(18.0, 3.2, 48, z0=0)
  | bevel(top_rim, 0.8, 3)
  | mat("carbon", tex_scale=0.65, clearcoat=0.75, clearcoat_roughness=0.08)

// ZSL procedural node shader orb + liquid-smooth dispersive optical glass outer ring
_cells = voronoi(0.42, edges=true)
_veins = smoothstep(0.05, 0.90, _cells)
_glow = (_veins * (0.65 + 0.35 * wave(z, 0.45, 2.8)) + fresnel(2.6) * 0.50) * "#00f5ff"

orb = sphere(7.5, 36, 24, z0=5.2) | smooth(60)
  | mat("obsidian", color="#070c16", metallic=0.82, roughness=0.22)
  | shader(color=mix(_veins, "#060b14", "#0ea5e9"), emissive=_glow, emissive_strength=4.2, bump=_cells, bump_strength=0.20)

halo_glass = torus(14.6, 0.9, 48, 20) | smooth(55) | rot(x, -14) | rot(y, 12) | move(0, 0, 12.7)
  | mat("glass", transmission=0.92, ior=1.55, dispersion=0.45, roughness=0.04, thickness=1.8)

// Unified 2D + animated 3D camera & per-part flythrough composition + audio
comp "hero_reel" 1280x720 @24fps 2s {
  bg("#050811")
  motion_blur(shutter=180, samples=5)
  seq "orbit" 2s {
    stage3d(["plinth", "orb", "halo_glass"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    follow_path("hero3d", points=[[-36, -42, 24], [0, -50, 26], [36, -34, 22]], look_at="orb", bank=4.0)
    anim("halo_glass", "rot_y", 0, -180, ease="bezier(0.22, 0.90, 0.36, 1.00)")
    anim("orb", "move_z", 0.0, 1.4, ease="in_out_sine", yoyo=true)
    particles(name="sparks", preset="sparks", count=90, color="#f59e0b", color2="#38bdf8", burst="beat", x=0, y=0, w=1280, h=720, blend="add", z=5)
    text("ZSTUDIO 0.0.9", name="title", split="words", enter="slide_up", stagger=0.06s, enter_dur=0.35s, size=42, x=64, y=54, w=640, h=56, color="#f8fafc", z=10)
    sfx("chord", name="bed", at=0.0s, dur=1.9s, freq=220.0, gain=0.45, duck_by="lead", duck_db=-9.0)
    sfx("chime", name="lead", at=0.25s, dur=0.75s, freq=528.0, gain=0.65)
    audio_fx(normalize=-14.0, comp_db=-12.0, eq_low=2.0, reverb=0.15)
    vfx(flare=0.28, flare_x=0.64, flare_y=0.36, flare_color="#38bdf8")
    grade(preset="cinematic", exposure=0.06, saturation=-0.12, halation=0.16, vignette=0.22, grain=0.05)
  }
  timecode(x=1088, y=646, mode="nondrop", size=16, z=12)
  captions(cues=[[0.0, 2.0, "Pure Blood H.264 with spline rails and direct gizmos"]], style="karaoke", size=28, z=12)
}
```

### CLI Workflows

```sh
# Strict static lint across solids, 4-state contacts, layout, text, timeline, and audio loudness
./target/zstudio lint --strict examples/mechanical-watch/watch.zs

# Inspect manifold metrics, exact volumes, and 4-state contact pairs (CONTACT / NEAR_GAP / INTERSECTING)
./target/zstudio inspect examples/mechanical-watch/watch.zs

# Export editorial posters to PNG, SVG, and pure-Blood Vector PDF 1.7
./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.png
./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.svg
./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.pdf

# Render HD 1280x720 studio PNG, Kodak Portra graded stills, Clay MatCap, custom HDRI, or Section cutaways
./target/zstudio render examples/photo-color-studio/studio.zs --out out/photo_portra.png
./target/zstudio render examples/cyber-shader-studio/cyber.zs --at 1.0 --out out/cyber_1.png
./target/zstudio render examples/mechanical-watch/watch.zs --env lighttent --out out/watch_lighttent.png
./target/zstudio render examples/mechanical-watch/watch.zs --view iso --mode clay --out out/watch_clay.png
./target/zstudio render examples/drone-frame-cad/drone.zs --view iso --mode section --size 1920x1080 --out out/drone_cut.png

# Export CAD (GLB, binary STL, OBJ, 3MF, post-boolean analytic STEP AP214) & 4-view blueprint SVG in one turn
./target/zstudio eval --strict \
  --out out/watch.png --out out/watch.glb --out out/watch.step --out out/watch_blueprint.svg \
  examples/mechanical-watch/watch.zs

# Render Cycles-class 64-spp 5-bounce BVH Path Traced beauty stills (with À-Trous denoiser)
./target/zstudio render examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64 --bounces 5 --out out/pathtrace_beauty.png

# Scaffold a starter project, run AI perceptual/broadcast QA audit, or SSIM visual regression diff
./target/zstudio new commercial my-commercial
./target/zstudio audit --strict examples/spline-cinema-launch/launch.zs --at 1.65
./target/zstudio diff out/before.png out/after.png --heatmap out/diff.png --threshold 0.98

# Render pure-Blood ITU-T H.264 P-slice + ISO fLaC lossless MP4, lossless FFV1-in-MKV, OTIO/EDL & SRT/VTT
./target/zstudio eval --strict --out out/launch.mp4 examples/spline-cinema-launch/launch.zs
./target/zstudio eval --strict --out out/commercial.mkv --out out/commercial.otio --out out/commercial.edl --out out/commercial.srt examples/broadcast-commercial/commercial.zs
./target/zstudio eval --strict --out out/reel.mkv --out out/reel.mp4 --out out/reel.wav examples/motion-vfx-reel/reel.zs
```

### Native Desktop Studio UI

```sh
./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --gizmo pen --layer ik_arc_curve --at 0.95
./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64
./target/zstudio-ui examples/spline-cinema-launch/launch.zs --graph --graph-track 0 --at 1.65
./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope vectorscope --at 1.90
./target/zstudio-ui examples/photo-color-studio/studio.zs --color --split
./target/zstudio-ui examples/mechanical-watch/watch.zs --view iso
./target/zstudio-ui --player examples/product-launch-video/launch.zs
```

- **3D Viewport, Progressive Path Tracing, Transform Gizmos & 2D Vector Pen:** Left-drag (or gizmo drag) for unclamped **360°×360° free orbit** with smooth camera damping · **`Z`** Cycle 5 Shading Modes (**`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`** — live progressive 4-spp idle accumulation with À-Trous denoiser up to `--samples N`) · **`Shift+G` / `Shift+R` / `Shift+S` / `Shift+E`** toggle interactive **2D/3D Move / Rotate / Scale Viewport Gizmos** (with **Figma center/thirds smart snap guides**) and **2D Vector Pen / Bezier Node Editor** (drag anchors & cyan/violet cubic handles, `+ Node` / `Curve` / `− Node` / `Smooth|Corner`; `Q`/`Esc` off) · Click any 3D part to select & inspect · Double-click or `F` Focus selected · `/` Isolate (Local View) · `T` 360° Turntable auto-spin · Shift-drag / right-drag to pan · Scroll to zoom (`0.15×–12×`) · Click top-right RGB Axis Gizmo to snap views · `W` Wireframe · `X` Section cutaway · `E` Cycle HDRI · `H` Toggle Telemetry HUD · `R` / `Home` Reset view · `1`–`7` Camera presets.
- **Broadcast Scopes, Editable Bezier Curves, Live Audio & Agent Bridge:** `C` Open **Color Lab** (`V` cycle **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope**, 9 presets, 8 non-destructive sliders) · `\` Toggle draggable **Before/After Split Compare** · Scroll/drag in pure 2D files for instant 2D canvas Pan & Zoom (`R` reset) · `Space` Play/Pause (**with live synchronized audio**, `M` mute/unmute) · **`J` / `K` / `L` Shuttle** (`±1×/2×/4×`) · **`B` / `N` Work-Area In/Out Loop** (`Shift+B` reset) · **`P` Proxy ½× Preview** · `--watch` / `--bridge` **Live Hot-Reload & Agent Co-Edit Sync** · `←`/`→` Frame step · `[`/`]` or `,`/`.` Prev/Next keyframe · `D` Toggle **Dopesheet + Audio Waveform** · `G` Toggle **Editable Visual Bezier Graph Editor** (drag keyframes & cyan/violet Bezier tangent handles, `+ Key`/`− Key`) · `I` Toggle Inspector · `Ctrl+Z` / `Ctrl+Shift+Z` Undo/Redo · `Ctrl+S` Save `.zs.overrides.json` · `Ctrl+E` Export (`PNG` / `JPG` / `SVG` / `PDF` / `MP4 (H.264)` / `MKV` / `GIF` / `OTIO` / `EDL` / `SRT` / `GLB` / `STEP` / `STL`).

### MCP Server for AI Agents

Run the pure-Blood stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export` — schema `<= 4,400` chars):

```sh
./target/zstudio-mcp --journal .zstudio/tx.journal
```

See the bundled agent skill at [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md) and pull compact `.zs` docs on demand via `./target/zstudio spec --topic 3d` or `inspect(topic="core")`.

### Standalone Community Packages

Install any of the 6 foundational pure-Blood (`caps: []`) libraries into your own Blood `0.0.24` project:

```sh
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.0.9 --path pkg/zmotion
```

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

_For deeper architecture and specifications, see [`docs/`](docs), [`CHANGELOG.md`](CHANGELOG.md), and [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md)._

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ROADMAP -->
## Roadmap

- [x] **v0.0.1** — Complete pure-Blood creative studio foundation
    - [x] 6 standalone `caps: []` community packages (`zlayout`, `zfont`, `zmedia`, `zvector`, `zcad`, `zmotion`)
    - [x] Unified Scene/Timeline IR, `.zs` DSL, CoW transactions, static linter, and 16 pure-Blood export formats
    - [x] Watertight polyhedral CAD kernel: general curved `bevel`, `repair`, batch CSG, $C^2$ smooth SDF booleans, 2D sketch booleans, Bezier/NURBS `sweep`, STL/OBJ/GLB import, post-boolean analytic STEP AP214 lifting, and 4-state contact graph
    - [x] Studio PBR 3D renderer: linear HDR `2×2` SSAA, bilateral SSAO, `768×768` Vogel-disk PCF soft shadows, split softbox IBL, diagnostic Wireframe/Section modes, and tight bbox framing
    - [x] Native CLI (`zstudio`), 5-tool delta-first MCP server (`zstudio-mcp`), and shadcn Zinc Dark Vulkan desktop Studio (`zstudio-ui`)
- [x] **v0.0.2** — Three.js+-class 3D graphics, PMREM HDRI, ZSL node shaders & interactive Studio UI
    - [x] AgX tone mapping, `MeshPhysical` BSDF (`clearcoat`, `anisotropy`, `iridescence`, `sheen`, smooth refractive/dispersive glass), procedural triplanar PBR textures (`brushed`, `carbon`, `knurled`, `grain`, `marble`), Dual-Kawase HDR Bloom, glossy floor reflections, and Macro DoF
    - [x] 5-level mipmapped PMREM HDRI environments (`studio`, `lighttent`, `showroom`, `sunset`, `cyber`) + pure-Blood `.hdr`/`.exr` decoders, `Directional`/`Point`/`Spot`/`RectArea` lights, and linear-HDR atmospheric fog
    - [x] 2-pass BatchedMesh WGSL PBR/PMREM/AgX/Bloom render graph (`zstudio.gpu`), `fast_preview` interactive orbiting, click-to-select 3D part picking, live HDRI switcher (`E`), and `Clearcoat` slider
    - [x] ZSL composable procedural node shaders (`voronoi`, `noise3d`, `fresnel`, `wave`, bump + `zsl_to_wgsl`), `anim(...)` 3D camera/scene flythroughs, and Showcase 6 (`cyber-shader-studio`)
- [x] **v0.0.3** — 16-core 60 FPS parallel rendering, 360°×360° orbit, Blender/Sculta UX & Dopesheet animation
    - [x] Lock-free multi-core parallel PBR/SSAO/Glass/AgX rasterizer (`9–17 ms` interactive preview, `4.2×–7.6×` full-HD speedup), O(1) cached UI telemetry/PMREM/scene, input coalescing, smooth camera damping, and debounced HD settle
    - [x] True unclamped 360°×360° free orbit (including inside hybrid `Comp2D` scenes & unobstructed under-floor viewing), interactive Blender 3D RGB Axis Gizmo, `Clay` MatCap mode, `Focus`/`Isolate`/`Turntable`, Sculta live parametric sliders & engineering metrics, and multi-format export (`PNG`/`GLB`/`STEP`/`STL`/`SVG`)
    - [x] Per-part 3D transform/material animation (`anim("solid", "rot_z", ...)`, `yoyo`, `repeat`, `keys`), Penner/spring/bezier easings, and an expandable Blender Dopesheet timeline with amber keyframe diamonds & RAM playback cache
- [x] **v0.0.4** — VectorCraft + LightCraft 2D vector, photo grading, tracing, parallel 2D & Vector PDF 1.7
    - [x] Pure-Blood JPEG decoder, `image()` / `svg()` layers, linear-light Catmull-Rom Mesh Gradients, frosted `BackdropBlur`, `OuterGlow`/`InnerGlow`, `TextOnPath`, custom `.ttf` fonts, and exact 2D Pathfinder booleans (`punite`/`psub`/`pintersect`/`pxor`/`poffset`/`pexpand`/`prepeat_*`)
    - [x] LightCraft 32-bit scene-referred linear + OkLCh color grading (`exposure`, `contrast`, `highlights`/`shadows`, `clarity`, 3-way OkLCh wheels, 8-band HSL, 1024-LUT tone curves, `.cube` 3D LUTs, 9 presets, composable local masks, optical halation, physical film grain)
    - [x] Pure-Blood Raster-to-SVG tracer (`trace()` -> 2D SVG or 3D `extrude2d`), 16-core parallel `zvector` & color grading (`2.5×–4.5×` speedup), Vector PDF 1.7 export, and live Studio UI RGB+Luma Histogram, `Color` lab tab, Before/After split wipe (`\`), and 2D Pan & Zoom
- [x] **v0.0.5** — Motion VFX, cinematic transitions, synthesized audio DSP, beat-reactive visuals & Visual Graph Studio
    - [x] 16-core parallel cinematic transitions (`zoom_blur`, `glitch`, `luma_wipe`, `iris`, `slide_*`, `wipe_*`, `crossfade`), `camera_shake`, `radial_blur`, `dir_blur`, anamorphic `lens_flare`, kinetic staggered typography, self-drawing SVG paths (`draw_end`), and `speed_ramp`
    - [x] Pure-Blood 9-voice SFX/drum synthesizer (`sfx()`), `.wav`/`.flac` audio import (`audio()`), biquad/reverb/limiter/`-14 LUFS` DSP mastering (`audio_fx()`), and live FFT `audio_bars()` + `react()` audio-reactive visuals
    - [x] Interactive Visual Bezier Graph Editor (`G` / `--graph`), live mirrored Audio Waveform + Beat Markers lane, direct 16-core `MP4` / `MKV` / `GIF` video export from Studio UI, and Showcase 9 (`motion-vfx-reel`)
- [x] **v0.0.6** — FilmCraft + EffectCraft pro compositing, NLE video import, captions, broadcast scopes & live agent bridge
    - [x] Exact `254,016,000,000` ticks/sec broadcast timebase, pure-Blood motion expressions (`expr()`, `wiggle`, `loop_cycle`, `@layer.prop`), true shutter-angle linear `motion_blur()`, `echo()`, nested `precomp()`, `adjust()` layers, and Track Mattes (`alpha`/`luma`/inv)
    - [x] 16-core parallel `chroma_key` (YCbCr + spill suppression), `turbulent_displace`, `fractal_noise`, exact 4-point `corner_pin` homography, and beat-reactive `particles` (`sparks`/`confetti`/`bokeh`/`snow`/`smoke`/`embers`)
    - [x] Pure-Blood video decoders (`video()` for MJPEG-MP4, bit-exact FFV1-MKV, animated GIF, APNG), `.srt`/`.vtt` karaoke `captions()`, SMPTE `timecode()`, sidechain audio ducking (`duck_by`), compressor, 3-band EQ, and `.otio`/`.edl` interchange (22 pure-Blood formats)
    - [x] Studio UI Broadcast Video Scopes (**RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope** with skin-tone I-line), `J`/`K`/`L` shuttle, `B`/`N` work-area In/Out loop, `P` Proxy ½× toggle, live `--watch` / `--bridge` hot-reload, and Showcase 10 (`broadcast-commercial`)
- [x] **v0.0.7** — Pure-Blood H.264 universal MP4, direct-manipulation viewport gizmos, editable Bezier curves, live audio, optical tracking, 3D spline rails & AI visual QA
    - [x] Clean-room pure-Blood **ITU-T H.264 Constrained Baseline CAVLC** encoder (`.mp4` `avc1`/`avcC` default within 1.5% of `libx264` + raw `.h264`, 23 pure-Blood export formats, 16-core parallel)
    - [x] Interactive **2D/3D Move/Rotate/Scale Viewport Transform Gizmos** with Figma smart snap guides, **editable Visual Bezier Graph Editor** (drag keyframes & cyan/violet Bezier tangent handles, `+ Key`/`− Key`), and **live synchronized audio playback (`M`)**
    - [x] 2D Pyramid NCC + sub-pixel **Lucas–Kanade optical motion tracker** (`track_point` / `track_quad`), **3D Catmull-Rom spline camera/object rails** (`follow_path` + `look_at`), and modular multi-file `.zs` **`import`**
    - [x] AI-agent perceptual/broadcast QA (**`zstudio audit`**), SSIM regression diff + heatmaps (**`zstudio diff`**), project scaffolder (**`zstudio new <template>`**), MCP `audit`/`diff`, and Showcase 11 (`spline-cinema-launch`)
- [x] **v0.0.8** — Pure-Blood 16-core BVH Progressive Path Tracer + À-Trous denoiser & complete H.264/FLAC codec independence
    - [x] 16-core pure-Blood SAH BVH Progressive Path Tracer (`--mode pathtrace`, `Pathtrace` UI mode) with multi-bounce GI color bleeding, physical `RectArea` soft penumbras, Veach MIS HDRI sampling, dispersive crystal glass, thin-lens bokeh DoF, and 4-pass AOV-guided edge-preserving À-Trous denoiser
    - [x] H.264 Inter-Frame P-Slices (`3.99×` smaller video), ISO `fLaC`/`dfLa` lossless MP4 audio (`4.67×` smaller audio), and clean-room pure-Blood ITU-T H.264 Constrained Baseline decoder (`decode_mp4_h264` wired into `video()`)
    - [x] Updated `skills/zstudio/SKILL.md` AI-agent reference & Showcase 12 (`pathtrace-studio`)
- [x] **v0.0.9** — Hierarchical 3D rigging, analytical 2-bone IK, deterministic 3D rigid-body physics & interactive 2D Vector Pen editor
    - [x] Hierarchical parent-child 3D rigging (`rig()`), analytical Law-of-Cosines 2-bone inverse kinematics (`ik()` with animated targets & tip end-effectors), and deterministic PGS/SAT rigid-body drop/bounce/tumble physics (`physics_world()` / `physics()`)
    - [x] Interactive 2D Vector Pen & cubic-Bezier node editor (`Shift+E` / `--gizmo pen` / `--layer`, draggable anchors & cyan/violet handles, `+ Node` / `Curve` / `− Node` / `Smooth|Corner`, non-destructive `path_d` override + single-step undo/redo) & Showcase 13 (`robotics-physics-studio`)
- [ ] **v0.1.0** — Public Ecosystem Launch: Cross-Platform CI/CD, Community Crate Release & Audio/World-Building Expansion
    - [ ] Automated GitHub Actions Linux/macOS/Windows prebuilt release binaries & standalone Blood crate quickstart guides
    - [ ] Volumetric god rays in path tracer, procedural 3D terrain/scatter & watertight Voronoi fracture
    - [ ] Pure-Blood polyphonic music/MIDI sequencer & multi-track live LUFS audio mixer panel in `zstudio-ui`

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
[release-shield]: https://img.shields.io/badge/version-0.0.9-f59e0b?style=for-the-badge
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
[studio-pathtrace-ui-screenshot]: docs/images/studio-pathtrace-ui.png
