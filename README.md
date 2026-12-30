<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![CI][ci-shield]][ci-url]
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![MIT License][license-shield]][license-url]
[![Release v0.4.0][release-shield]][release-url]
[![Blood 0.0.24][blood-shield]][blood-url]

<!-- PROJECT LOGO & HERO -->
<br />
<div align="center">
  <a href="https://github.com/aswin402/zstudio">
    <img src="docs/images/logo.svg" alt="ZStudio Logo" width="84" height="84">
  </a>

  <h3 align="center">ZStudio</h3>

  <p align="center">
    A <strong>100% pure-Blood</strong>, zero-external-binary creative studio engine for both <strong>AI agents</strong> and <strong>humans</strong> — unifying MaterialCraft PBR graphs &amp; TextureCraft BVH mesh baking/3D painting, PhotoCraft retouching &amp; layered PSD, FilmCraft optical-flow NLE &amp; FCPXML, watertight 3D CAD, volumetric path tracing, polyphonic music/MIDI synthesis, textured glTF 2.0 GLB &amp; H.264/FLAC/FFV1 export, a native Vulkan desktop Studio UI, and a 5-tool MCP server.
    <br />
    <a href="CHANGELOG.md"><strong>Release Notes (v0.4.0) »</strong></a>
    <br />
    <br />
    <a href="docs/SHOWCASE.md">Showcase Book (17 Scenes)</a>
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

[![ZStudio Native Vulkan Studio — MaterialCraft Seamless PBR Graphs, TextureCraft 16-Core BVH Baking, Smart Material Weathering Sliders & Interactive 3D Surface Paint Brush][studio-3d-paint-ui-screenshot]](examples/material-texture-studio/forge.zs)

<div align="center">
  <table>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-material-forge.png" alt="ZStudio Material and Texture Forge — Weathered Smart Titanium, Aged Brass Gear, Hammered Copper, Mossy Stone & Live Baked AO/Curvature/Normal Strip" /><br />
        <sub><strong>Material + Texture Forge &amp; Textured GLB</strong> — Seamless PBR graphs, 16-core BVH AO/Curvature/Thickness baking, Smart Wear/Dirt, 3D Paint &amp; 24-texture embedded <code>.glb</code> (<a href="examples/material-texture-studio/forge.zs"><code>forge.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-channel-inspect-ui.png" alt="ZStudio Diagnostic Curvature Channel Inspector in Native Vulkan Studio UI" /><br />
        <sub><strong>8-Mode PBR &amp; Baked Channel Inspector</strong> — Live <code>Final | Albedo | Normal | AO | Curv | Thick | Rough | Metal</code> diagnostics (<code>Shift+C</code>) + live Smart Material sliders (<a href="examples/material-texture-studio/forge.zs"><code>forge.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/studio-curves-markers-ui.png" alt="ZStudio PhotoCraft R/G/B Curves, Levels & FilmCraft NLE Timeline Markers UI" /><br />
        <sub><strong>PhotoCraft Curves &amp; FilmCraft NLE</strong> — Interactive R/G/B Curves + Levels, 27 PSD blend modes, NLE Timeline Markers, Dopesheet Trim &amp; layered <code>.psd</code> + <code>.fcpxml</code> (<a href="examples/photocraft-filmcraft-studio/studio_pro.zs"><code>studio_pro.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-puppet-warp-ui.png" alt="ZStudio Interactive MLS Puppet Warp Pin Handles, SDF Bevel & Emboss & Multicam Feed" /><br />
        <sub><strong>Interactive MLS Puppet Warp &amp; Multicam</strong> — Live draggable Puppet Warp pins (<code>Shift+W</code>), SDF <code>bevel_emboss</code>, 27 blend modes &amp; Multicam A/B switching (<a href="examples/photocraft-filmcraft-studio/studio_pro.zs"><code>studio_pro.zs</code></a>)</sub>
      </td>
    </tr>
    <tr>
      <td align="center" width="50%">
        <img src="docs/images/showcase-volumetric-world.png" alt="ZStudio Volumetric God Rays, Procedural Canyon Terrain, Voronoi Shatter & Polyphonic Music Synth" /><br />
        <sub><strong>Volumetric God Rays, Terrain, Voronoi Shatter &amp; Music</strong> — 48-spp BVH volumetric shafts, canyon terrain, Poisson crystal scatter, 6 shattered shards &amp; 4-track polyphonic synth (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
      </td>
      <td align="center" width="50%">
        <img src="docs/images/studio-mixer-ui.png" alt="ZStudio Native Vulkan Studio — Multi-Track Broadcast Audio Mixer & Live BS.1770-4 LUFS/dBTP Meter" /><br />
        <sub><strong>Broadcast Audio Mixer &amp; Live LUFS Meter</strong> — BS.1770-4 LUFS &amp; 4× True Peak <code>dBTP</code> metering, per-track Mute/Solo/Gain, sidechain badges &amp; STFT voice polish (<a href="examples/volumetric-music-world/world.zs"><code>world.zs</code></a>)</sub>
      </td>
    </tr>
  </table>
  <p><em>Browse all 16 visual showcases &amp; copy-paste commands in the <a href="docs/SHOWCASE.md"><strong>ZStudio Showcase Book »</strong></a></em></p>
</div>

### Why ZStudio

Most creative pipelines split across incompatible stacks — Substance Designer/Painter for 3D materials, Photoshop for retouching, Premiere/Resolve for video, After Effects for motion, Blender/CAD for 3D, a DAW for music, and fragile scripts for AI agents. **ZStudio** unifies the entire studio natively from scratch in **Blood `0.0.24`**:

- **Zero External Runtime Binaries:** No FFmpeg, no Chromium, no Blender, no Node, no Python required at runtime. Every codec, rasterizer, UV atlas packer, BVH mesh baker, optical-flow solver, TrueType parser, CAD kernel, volumetric path tracer, STEP/PSD/FCPXML/textured-GLB exporter, and polyphonic synthesizer is pure native Blood.
- **MaterialCraft + TextureCraft Procedural PBR, BVH Mesh Baking, 3D Painting & Textured `.glb`:** Seamless periodic `f32` generators (**Perlin/fBm**, **Worley**, **Brick**, **HexTile**, **Weave**, **Scratches**, **Tile Splatter**), **Slope Blur**, **Directional Warp**, **Flood Fill**, **Height→Normal/Curvature/Horizon-AO**, physical **Height Blending**, and 8 tileable PBR presets (`pbr_mat`); watertight per-face-corner **Smart UV Atlas (`unwrap("atlas")`)** + **MikkTSpace tangents**; **16-core SAH-BVH Mesh Map Baker (`bake`)** for **Ambient Occlusion**, **Signed Dihedral Curvature**, **Inward Thickness**, **World/Tangent Normal**, **Position**, and **8-neighbor UV Dilation**; 7 procedural **Smart Materials (`smart_mat`)** driving convex edge wear, cavity grime, top dust & thin-edge glow; **seam-free 3D surface painting (`paint3d` & `Shift+P` / `--gizmo paint`)** with backface culling; **8-mode diagnostic channel inspection (`Shift+C` / `--channel`)**; and **real glTF 2.0 PNG-embedded textured `.glb` + `gltf`/`unreal`/`unity` texture-set exports (`--export-textures`)**!
- **Dual-Audience Design (Humans + AI Agents):** Humans get a silky-smooth native Vulkan desktop Studio UI (`zstudio-ui`) with **16-core parallel rendering**, **live progressive SAH BVH Path Tracing**, **unclamped 360°×360° orbit**, **interactive 2D/3D Transform Gizmos + 2D Vector Pen (`Shift+E`) + MLS Puppet Warp (`Shift+W`) + 3D Surface Paint Brush (`Shift+P`)**, **8-mode PBR/Baked Channel Inspector (`Shift+C`)** & live **Smart Material Weathering Sliders (`Wear`/`Dirt`/`Dust`/`Glow`)**, **Interactive R/G/B Curves & Levels (`C` / `--curve`)**, **Broadcast Video Scopes**, **Multi-Track Broadcast Audio Mixer (`A` / `--mixer`)**, **Timeline Markers (`Shift+M`)**, **Dopesheet Clip Trim (`D`)**, **Editable Bezier Graph Editor (`G`)**, **J/K/L shuttle**, **B/N loop**, **Proxy ½× (`P`)**, **live synchronized audio (`M`)**, **live hot-reload & agent bridge (`--watch` / `--bridge`)**, and direct **25-format export**. AI agents get a compact modular `.zs` DSL (`<= 2,400` chars core spec + GBNF), a 5-tool transactional MCP server (`<= 4,400` chars schema; see [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)), exact 4-state CAD verification, **`zstudio audit`**, **`zstudio diff`**, and **`zstudio new`**.
- **PhotoCraft-Class Raster, Retouching, Warps & Layered `.psd`:** **All 27 ISO 32000-1 / Photoshop blend modes**, **SDF `Bevel & Emboss` & `InnerShadow`**, **Pérez Poisson seamless clone/heal**, **Barnes PatchMatch content-aware inpainting (`inpaint`)**, **OkLab Color Range** & **Magic Wand** + **Guided-Filter Refine Edge** matting, 16-core **Schaefer MLS Puppet Warp** & **Liquify**, **per-channel R/G/B Curves & Levels**, **Bilateral Surface Blur**, **Smart Sharpen**, **High-Pass**, **OkLab Shot Color Match**, **Pathfinder booleans**, **Raster-to-SVG tracing**, **Vector PDF 1.7**, and **clean-room layered `.psd` v1 import & export**.
- **FilmCraft-Class Dense Optical Flow, NLE Edit Algebra, Multicam & Pure-Blood H.264/FLAC/FCPXML:** **16-core coarse-to-fine dense optical flow** (**optical-flow slow-mo**, **motion-compensated temporal denoising**, **2D warp video stabilization**); formal tick-exact **NLE Edit Algebra** (`Razor`, `Ripple`, `Roll`, `Slip`, `Slide`, `Rate Stretch`, `Lift`, `J/L-Cut`), **`marker(...)`**, **`multicam(...)`** + audio-envelope auto-sync, **FCPXML v1.10 / `.otio` / `.edl`** interchange, **7-patch polyphonic music synth (`score`) & `.mid` sequencer (`midi`)**, **STFT Wiener spectral voice denoise / noise gate / LR4 de-esser / automated mixer curves**, clean-room **ITU-T H.264 P-slice enc/dec** + **ISO `fLaC` lossless MP4 audio**, **shutter-angle `motion_blur`**, nested **`precomp()`**, **4-point `corner_pin`**, **karaoke `.srt`/`.vtt`**, and **`254,016,000,000` ticks/sec** timebase.
- **Volumetric Path Tracing, Procedural 3D Worlds, Rigging/IK, Rigid-Body Physics & Watertight CAD:** 16-core **SAH BVH Progressive Path Tracer** with **volumetric god rays**, multi-bounce GI, `RectArea` soft shadows, rainbow glass dispersion & À-Trous denoising; watertight **procedural `terrain`**, **Poisson `scatter`**, and **Voronoi `shatter`**; **hierarchical `rig()`**, **2-bone `ik()`**, and **deterministic PGS/SAT `physics()`**; curved bevels, $C^2$ smooth SDF booleans, 2D sketch booleans, Bezier/NURBS sweeps, post-boolean analytic STEP AP214 lifting, **AgX**, **`MeshPhysical`**, **PMREM HDRI**, and **ZSL node shaders**.
- **Reusable Pure-Blood Community Packages:** All 9 engine packages under `pkg/` declare `caps: []` (zero host I/O, zero FFI) and install cleanly into any Blood project.

### Workspace Architecture

| Layer | Package | Path | Description |
|---|---|---|---|
| **Community (`caps: []`)** | `zlayout` | [`pkg/zlayout`](pkg/zlayout) | Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation |
| **Community (`caps: []`)** | `zfont` | [`pkg/zfont`](pkg/zfont) | TrueType (`glyf`/`loca`/`cmap`) parser, outlines, kinetic `split_text`, fallback glyphs, AA/SDF/MSDF |
| **Community (`caps: []`)** | `zmedia` | [`pkg/zmedia`](pkg/zmedia) | Pure-Blood **ITU-T H.264 CAVLC enc/dec**, **ISO `fLaC`/`dfLa` MP4 audio**, **layered `.psd` v1 enc/dec**, **7-patch polyphonic music synth & SMF `.mid`**, **STFT voice denoise / gate / LR4 de-esser / gain-pan automation**, PNG/JPEG/APNG/GIF89a/EXR/WAV/FLAC/FFV1-MKV, `.srt`/`.vtt`, 9-voice SFX synth, BS.1770-4 LUFS DSP, FFT |
| **Community (`caps: []`)** | `zvector` | [`pkg/zvector`](pkg/zvector) | 16-core 2D AA rasterizer, **all 27 ISO/PSD blend modes**, **SDF `BevelEmboss` & `InnerShadow`**, **PatchMatch / Poisson / Guided-Filter / MLS Puppet Warp & Liquify (`retouch.blood`)**, **16-core Dense Optical Flow (`flow.blood`)**, **R/G/B Curves, Levels, Bilateral, Smart Sharpen, High-Pass & OkLab Color Match**, Mesh Gradients, Pathfinder booleans, Bezier Pen editor, EffectCraft VFX, sparse tracker, Broadcast Scopes, SSIM audit, SVG, Lottie & Vector PDF 1.7 |
| **Community (`caps: []`)** | `zcad` | [`pkg/zcad`](pkg/zcad) | Watertight polyhedral 3D/CAD kernel, **MaterialCraft seamless PBR graph & height blending (`pbr_graph.blood`)**, **TextureCraft watertight UV Atlas & MikkTSpace tangents (`atlas.blood`)**, **16-core SAH-BVH Mesh Map Baker (`bake.blood`)**, **Smart Materials & seam-free 3D brush projection (`smart_mat.blood`)**, **8-mode Channel Inspector**, procedural watertight terrain/scatter/Voronoi shatter (`world.blood`), 16-core SAH BVH Path Tracer with Volumetric God Rays + À-Trous Denoiser, AgX + MeshPhysical + PMREM HDRI + ZSL shaders, STL/OBJ/GLB import & **PNG-embedded Textured GLB** / STL / OBJ / 3MF / analytic STEP export |
| **Community (`caps: []`)** | `zmotion` | [`pkg/zmotion`](pkg/zmotion) | Exact `254,016,000,000` ticks/sec broadcast timeline, **FilmCraft NLE edit algebra (Razor/Ripple/Roll/Slip/Slide/J-L cuts), markers & multicam sync (`nle_edit.blood`)**, **FCPXML v1.10 / `.otio` / `.edl` interchange**, safe expressions, interactive Bezier editor, 3D spline rails, hierarchical 3D rigging & 2-bone IK, rigid-body physics, springs, stagger grids, `BRAND.md`, 16 `SHOTBOOK` recipes |
| **Engine (`caps: []`)** | `zstudio.ir` | [`pkg/zstudio/ir`](pkg/zstudio/ir) | Unified 2D+3D Scene/Timeline IR, `.zs.overrides.json` (smart material wear/dirt, 3D paint strokes, curves, pins, markers, seq trims, audio mixer), CoW `tx` journal, 4-state static linter, deterministic evaluator |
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
2. Verify checks, lints, and the full **323-test** pure-Blood suite:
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

One compact script models watertight 3D CAD, auto-unwraps non-overlapping UV atlases, bakes 16-core BVH AO/Curvature/Thickness maps, synthesizes weathered Smart Materials & seamless PBR height-blends, paints seam-free 3D strokes, and exports real PNG-textured `.glb` + packed ORM texture sets:

```zs
units("mm")

env("showroom", intensity=0.88, rot=32, bg=false, blur=0.22)
light(type="rect", pos=[-22, -24, 26], target=[0, 0, 10], color="#f8fafc", intensity=4.6, size=[18, 10])
light(type="rect", pos=[24, -14, 22], target=[0, 0, 10], color="#f59e0b", intensity=3.4, size=[16, 9])

// Watertight housing -> Atlas UV -> 16-core BVH Bake -> Smart Edge Wear/Dirt -> Seam-Free 3D Paint
_slot = box(16.0, 4.6, 3.6) | move(0, 0, 7.4)
armor_core = box(13.2, 13.2, 8.6) | move(0, 0, 7.9)
  | bevel(vertical, 1.5, 3) | bevel(top_rim, 0.75, 2) | cut(_slot)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | bake(size=256, ao_samples=16, thickness_samples=12, curvature=1.25, dilation=8)
  | smart_mat("worn_titanium", size=256, scale=4, wear=0.76, dirt=0.62, dust=0.14)
  | paint3d(pos=[5.2, -6.4, 9.2], dir=[-0.4, 0.9, -0.1], radius=2.6, color="#f59e0b", opacity=0.92)

// MaterialCraft Height-Blended Mossy Stone Pedestal & BVH-Baked Aged Brass Gear
pedestal = cyl(16.8, 3.2, 8, z0=0) | bevel(top_rim, 0.75, 2) | pbr_mat("mossy_stone", size=256, scale=3)
brass_gear = gear(20, 0.85, 2.4, bore=10.0) | move(0, 0, 13.8) | smart_mat("aged_brass", size=256, wear=0.72, dirt=0.58)

comp "material_forge" 1280x720 @24fps 3s {
  bg("#090c12")
  stage3d(["armor_core", "pedestal", "brass_gear"], name="hero3d", view="iso", transparent=true, x=24, y=24, w=940, h=672, z=2)
  stage3d(["armor_core", "brass_gear"], name="diag_ao", view="iso", channel="ao", transparent=true, x=1002, y=98, w=208, h=134, z=8)
  stage3d(["armor_core", "brass_gear"], name="diag_curv", view="iso", channel="curvature", transparent=true, x=1002, y=278, w=208, h=134, z=8)
  text("ZSTUDIO V0.3.0", name="title", size=34, x=52, y=48, w=760, h=46, color="#f8fafc", z=10)
}
```

### CLI Workflows

```sh
# Export beauty PNG + PNG-embedded Textured .glb + packed glTF/Unreal/Unity ORM texture sets (Showcase 16)
./target/zstudio lint --strict examples/material-texture-studio/forge.zs
./target/zstudio eval --strict --at 0.5 \
  --out out/forge.png --out out/forge.glb --export-textures out/forge_maps --texture-preset gltf \
  examples/material-texture-studio/forge.zs
./target/zstudio render examples/material-texture-studio/forge.zs --view iso --channel curvature --out out/forge_curv.png

# Export PNG + Layered Adobe .psd + Apple/DaVinci .fcpxml v1.10 (Showcase 15)
./target/zstudio eval --strict --at 0.85 \
  --out out/studio_pro.png --out out/studio_pro.psd --out out/studio_pro.fcpxml \
  examples/photocraft-filmcraft-studio/studio_pro.zs

# Render 48-spp volumetric god-ray path-traced beauty still & universal H.264 + fLaC MP4 (Showcase 14)
./target/zstudio render examples/volumetric-music-world/world.zs --mode pathtrace --samples 48 --bounces 4 --at 0.95 --out out/volumetric_world.png
./target/zstudio eval --strict --out out/world.mp4 examples/volumetric-music-world/world.zs

# Inspect CAD manifold metrics & export GLB, analytic STEP AP214, and 4-view blueprint SVG in one turn
./target/zstudio inspect examples/mechanical-watch/watch.zs
./target/zstudio eval --strict \
  --out out/watch.png --out out/watch.glb --out out/watch.step --out out/watch_blueprint.svg \
  examples/mechanical-watch/watch.zs

# Scaffold a starter project, run perceptual/broadcast QA audit, or SSIM visual regression diff
./target/zstudio new commercial my-commercial
./target/zstudio audit --strict examples/material-texture-studio/forge.zs --at 0.5
./target/zstudio diff out/before.png out/after.png --heatmap out/diff.png --threshold 0.98
```

### Native Desktop Studio UI

```sh
./target/zstudio-ui examples/material-texture-studio/forge.zs --gizmo paint
./target/zstudio-ui examples/material-texture-studio/forge.zs --view iso --channel curvature
./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --color --curve r --dopesheet --at 0.85
./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --gizmo warp --layer warp_ribbon --at 0.85
./target/zstudio-ui examples/volumetric-music-world/world.zs --mixer --at 0.95
./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64
```

- **TextureCraft 3D Paint Brush, Smart Material Sliders & Channel Inspector (`Shift+P`, `Shift+C`, `--gizmo paint`, `--channel`):** Click/drag directly on any 3D solid in **`Paint`** mode (`Shift+P`) with 5 color swatches, `Radius`/`Opacity` sliders, `Col | Rgh | Met | Hgt` channel toggles, glowing viewport reticle, and non-destructive `solid(<s>).paint_strokes` undo/redo; dial live **`Wear` / `Dirt` / `Dust` / `Glow`** Smart Material sliders in the 3D Inspector; press **`Shift+C`** (or click the top-bar channel pill) to inspect **`Final | Albedo | Normal | AO | Curv | Thick | Rough | Metal`** live!
- **PhotoCraft Color Curves, Levels & Puppet Warp (`C`, `--curve`, `Shift+W`, `--gizmo warp`):** Interactive **R/G/B/Master Fritsch-Carlson spline Curves** & **`Blk`/`Gam`/`Wht` Levels** inside Color Lab alongside live Broadcast Scopes (`V` cycle **Histogram / RGB Parade / Luma Waveform / Rec.709 YUV Vectorscope**) and Before/After Split Compare (`\`); interactive **MLS Puppet Warp Pin Handles** (`Shift+W`) with draggable cyan handles, amber anchors, and `+ Pin / − Pin / Reset Pins`.
- **FilmCraft NLE Markers, Clip Trim & Broadcast Audio Mixer (`Shift+M`, `Alt+,`/`.`, `D`, `A` / `--mixer`):** Color-coded downward **Timeline Marker flags**, **Dopesheet `clips · trim` bars**, **Broadcast Audio Mixer (`A`)** with live BS.1770-4 LUFS + 4× True Peak `dBTP` + per-track Mute/Solo/Gain/sidechain strips, **`J`/`K`/`L` Shuttle**, **`B`/`N` Work-Area Loop**, **`P` Proxy ½×**, and live synchronized audio (`M`).
- **3D Viewport, Progressive Path Tracing, Vector Pen, Curves & Agent Bridge:** Unclamped **360°×360° orbit** · **`Z`** Cycle 5 Shading Modes (`Shaded` / `Clay` / `Wireframe` / `Section` / `Pathtrace`) · **`Shift+G`/`R`/`S`/`E`/`W`/`P`** Transform Gizmos, 2D Vector Pen, Puppet Warp & 3D Paint · **`G`** Editable Visual Bezier Graph Editor · `--watch` / `--bridge` Live Hot-Reload & Agent Co-Edit Sync · `Ctrl+Z` / `Ctrl+Shift+Z` Undo/Redo · `Ctrl+S` Save `.zs.overrides.json` · `Ctrl+E` Export (`PNG` / `JPG` / `SVG` / `PDF` / `PSD` / `MP4` / `MKV` / `GIF` / `OTIO` / `EDL` / `FCPXML` / `SRT` / **`GLB (Textured)`** / `STEP` / `STL`).

### MCP Server for AI Agents

Run the pure-Blood stdio MCP server (5 compact tools: `eval`, `inspect`, `tx`, `lint`, `export` — schema `<= 4,400` chars):

```sh
./target/zstudio-mcp --journal .zstudio/tx.journal
```

See **[`docs/MCP_SETUP.md`](docs/MCP_SETUP.md)** for drop-in Claude Code, Cursor, Claude Desktop, and Antigravity configs, and [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md) for the bundled AI agent skill.

### Standalone Community Packages

Install any of the 6 foundational pure-Blood (`caps: []`) libraries into your own Blood `0.0.24` project (click any crate for API highlights & quickstarts):

```sh
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zcad
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zvector
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zmedia
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zfont
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zlayout
blood pkg add github:aswin402/zstudio@v0.4.0 --path pkg/zmotion
```

- [`pkg/zcad/README.md`](pkg/zcad/README.md) — Watertight CAD, **MaterialCraft seamless PBR graphs & height blending**, **TextureCraft UV Atlas, 16-core BVH mesh baker, Smart Materials & seam-free 3D painting**, procedural terrain/scatter/Voronoi shatter, PBR rasterizer, volumetric BVH path tracer & **PNG-embedded Textured GLB**
- [`pkg/zvector/README.md`](pkg/zvector/README.md) — 16-core 2D vector rasterizer, 27 PSD blend modes, SDF Bevel & Emboss, PatchMatch/Poisson retouching, MLS Puppet Warp/Liquify, 16-core Dense Optical Flow, R/G/B Curves/Levels/OkLab Color Match, Pathfinder booleans, Bezier Pen editor, scopes & Vector PDF 1.7
- [`pkg/zmedia/README.md`](pkg/zmedia/README.md) — Pure-Blood H.264 CAVLC enc/dec, ISO `fLaC` MP4 audio, layered `.psd` v1 enc/dec, 7-patch polyphonic music synth & SMF `.mid` sequencer, STFT voice denoise/gate/de-esser/automation, FFV1-MKV, PNG/JPEG/EXR/GIF & BS.1770-4 DSP
- [`pkg/zfont/README.md`](pkg/zfont/README.md) — Pure-Blood TrueType parser, Bezier outlines, embedded fallback sans, kinetic `split_text`, AA/SDF/MSDF
- [`pkg/zlayout/README.md`](pkg/zlayout/README.md) — Deterministic Flexbox & CSS Grid layout engine with overflow diagnostics
- [`pkg/zmotion/README.md`](pkg/zmotion/README.md) — `254,016,000,000` ticks/sec broadcast timeline, FilmCraft NLE edit algebra, markers, multicam audio sync, FCPXML v1.10 / `.otio` / `.edl`, expressions, 3D spline rails, 2-bone IK rigging & rigid-body physics

### Supported Export Formats

All **25 export formats** are encoded and muxed in 100% pure native Blood:

| Category | Formats |
|---|---|
| **2D Raster & Layered** | `.png`, `.jpg` (baseline DCT), `.apng`, `.gif`, `.exr` (linear HDR), `.psd` (layered Adobe Photoshop v1 + PackBits RLE + 27 blend keys) |
| **Vector & Print** | `.svg` (2D & 4-view dimensioned 3D blueprints), `.pdf` (Vector PDF 1.7), `.lottie.json` |
| **Audio** | `.wav` (PCM16), `.flac` (lossless RFC 9639 FIXED+Rice) |
| **Video** | `.mp4` (ITU-T H.264 P-slice `avc1` + ISO `fLaC`/`dfLa` lossless audio, or `--codec mjpeg` / `--audio-codec pcm`), `.h264` (Annex-B), `.mkv` (RFC 9043 lossless **FFV1 v3** + PCM16 audio), `.ffv1` |
| **NLE & Captions** | `.fcpxml` (Apple Final Cut Pro / DaVinci Resolve v1.10), `.otio` (OpenTimelineIO JSON + `Marker.1`), `.edl` (CMX 3600), `.srt` (SubRip), `.vtt` (WebVTT) |
| **3D & CAD** | **`.glb` (glTF 2.0 Textured PBR with embedded PNG `baseColor`/`normal`/`ORM`/`emissive` + `TANGENT` + UVs + vcolors)**, `.stl` (binary), `.obj`, `.3mf` (pure-Blood ZIP), `.step` / `.stp` (analytic B-Rep AP214/AP242), plus packed PBR Texture-Set directories (`--export-textures`, `gltf`/`unreal`/`unity`) |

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
- [x] **v0.2.0** — PhotoCraft + FilmCraft Pro Finishing & NLE Suite: all 27 ISO/PSD blend modes, SDF `bevel_emboss` & `inner_shadow`, PatchMatch/Poisson retouching, Guided-Filter matting, MLS Liquify & animated Puppet Warp (`Shift+W`), R/G/B Curves + Levels + OkLab Color Match, layered `.psd`, 16-core Dense Optical Flow (slow-mo/temporal denoiser/stabilizer), formal NLE Edit Algebra, Timeline Markers (`Shift+M`), Multicam + audio sync, STFT voice polish & `.fcpxml` v1.10
- [x] **v0.3.0** — **MaterialCraft + TextureCraft 3D PBR, BVH Mesh Baking & 3D Painting Suite:**
    - [x] Seamless periodic PBR texture graph (`Perlin`, `Worley`, `Brick`, `HexTile`, `Weave`, `Scratches`, `Splatter`, `SlopeBlur`, `DirectionalWarp`, `FloodFill`, `HeightBlend`, Height→Normal/Curvature/AO, 8 presets)
    - [x] Watertight dihedral-angle UV Atlas (`unwrap("atlas")`) + MikkTSpace tangents, 16-core SAH-BVH Mesh Map Baker (`bake`: AO, Curvature, Thickness, World/Tangent Normal + UV dilation), 7 Smart Materials (`smart_mat`) & seam-free 3D surface painting (`paint3d`)
    - [x] UV PBR sampling & 8-mode Channel Inspector (`Shift+C` / `--channel`) across both PBR rasterizer & Path Tracer, real PNG-embedded Textured `.glb` + `gltf`/`unreal`/`unity` texture-set export (`--export-textures`), interactive 3D Paint Brush (`Shift+P`) & Smart Material sliders in `zstudio-ui` + Showcase 16 (`material-texture-studio`)
- [x] **v0.3.1** — **Full-Engine Hardening, Algorithmic Upgrades & All-Features Suite (`370/370` tests):**
    - [x] Lossless PBR/baked-map/HDRI journal serialization, spherical solid-angle GGX PMREM convolution, seam/handedness-splitting MikkTSpace tangents, shared `bvh.blood` accelerating CSG/pathtrace/bake/blueprints with live Shewchuk `orient3d` predicates, `O(F log F)` min-heap decimation, and STEP `FACE_OUTER_BOUND` + analytic `Box`
    - [x] H.264 Clause 8.7 in-loop deblocking + multi-slice decode, full FLAC LPC + Left/Right/Mid-Side stereo decoding, He-Sun-Tang 3×3 RGB Color-Covariance Guided Filter, `LineJoin.Miter`/`Bevel`, PDF Transparency Group XObjects, 4-pass PGS rigid-body physics, `.Rgba16Float` HDR GPU pipeline + Karis area lighting, 16-core parallel MCP + `export_textures`, MCP security hardening, Studio UI scrollable inspector & state fixes, and Showcase 17 (`examples/all-features-demo/`)
- [x] **v0.4.0** — **SOTA Algorithms & 1.85×–8.48× Performance Leap (`407/407` tests):**
    - [x] Burley Owen-Scrambled Sobol QMC + Welford Adaptive Sampling, Tokuyoshi–Eto Bounded VNDF GGX, Kulla–Conty/Turquin Multi-Scattering GGX, Kulla–Fajardo Equi-Angular Volumetrics + Haines Last-Occluder Shadow Cache, and Schied et al. SVGF Variance-Guided À-Trous Denoiser
    - [x] Lévy LSCM conformal UV parameterization, Meyer cotangent curvature, Taubin `λ|μ` smoothing, Pineda incremental rasterization + front-to-back early-Z + parallel shadow maps, Jimenez Multi-Bounce AO, Lagarde horizon specular occlusion, single-pass BFS UV dilation, 3D spatial-grid CSG `resolve_tjunctions`, and 16-core parallel DSL `bake`/`smart_mat`/`pbr_mat` (`TexOps`)
    - [x] Sparse vertical-band 2D coverage + direct rect fill, $O(1)$ 3-pass sliding box blur, Multigrid V-Cycle Poisson + Pyramid PatchMatch, Wang's Formula Bézier flattening, `SequenceFrameCache` + `SequenceAudioCache`, parallel `encode_png_parallel` (`10.6×` faster PNG), single-GOP parallel H.264 HEX/Wiener half-pel ME, PolyBLEP + block-rate ZDF SVF + 48-tap BS.1770-4 True-Peak FIR, native `zstudio bench` profiler, and ABI-safe Vulkan WGSL SOTA shader parity (Specular AA, Multi-Scattering GGX, Horizon GTAO, Karis 13-tap bloom, AgX Punchy)
- [ ] **v0.5.0** — Next-Gen GPU Compute & Interactive Studio
    - [ ] Hardware-accelerated WebGPU compute path tracer & live offscreen `wgpu-native v29` 3D viewport pass in `apps/zstudio-ui`
    - [ ] Visual node-graph editor for ZSL shaders & MaterialCraft PBR graphs in `zstudio-ui`
    - [ ] Multi-track piano-roll MIDI composer & macOS/Windows native `zstudio-ui` release builds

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
* [MaterialCraft](https://github.com/storytold/materialcraft) & [TextureCraft](https://github.com/storytold/texturecraft) — seamless lattice procedural PBR graphs, height blending, SAH-BVH mesh map baking, smart edge-wear/dirt masks, seam-free 3D brush projection, and packed game-engine PBR export inspiration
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
[release-shield]: https://img.shields.io/badge/version-0.4.0-f59e0b?style=for-the-badge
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
[studio-3d-paint-ui-screenshot]: docs/images/studio-3d-paint-ui.png
