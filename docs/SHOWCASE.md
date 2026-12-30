# ZStudio Showcase Book (`v0.3.1`)

Every scene in [`examples/`](../examples) is authored in a single declarative `.zs` script and rendered, synthesized, and exported using **100% pure native Blood (`0.0.24`)** — zero FFmpeg, zero Chromium, zero Blender, zero Node/Python runtime dependencies.

> **Tip:** Run strict static linting on any showcase with `./target/zstudio lint --strict <file.zs>`, run perceptual + broadcast audio QA with `./target/zstudio audit --strict <file.zs> --at 0.95`, or launch any scene interactively in the native Vulkan desktop Studio with `./target/zstudio-ui <file.zs>`.

---

## Flagship Showcases (`v0.0.1` – `v0.3.1`)

### 17. All-Features Comparison Suite — *v0.3.1 Flagship* (`examples/all-features-demo/`)

- **Highlights:** One-command end-to-end showcase uniting every ZStudio modality in two strict-linted scenes ([`poster_2d.zs`](../examples/all-features-demo/poster_2d.zs) & [`master_studio.zs`](../examples/all-features-demo/master_studio.zs)) plus [`run_all_comparisons.sh`](../examples/all-features-demo/run_all_comparisons.sh) generating 60 verified outputs across 2D Image/Vector/Print/PSD/Lottie/APNG, 3D Shaded/Volumetric Path-Traced/Clay/Wireframe/Section/Quad/Baked Channels, Watertight CAD/Textured `.glb`/`.step`/Blueprints + Packed PBR Maps, H.264+FLAC `.mp4` / FFV1 `.mkv` / `.gif`, `.wav`/`.flac` music, and `.fcpxml`/`.otio`/`.edl`/`.srt`/`.vtt`.
- **Try it:**
  ```sh
  ./examples/all-features-demo/run_all_comparisons.sh
  ./target/zstudio-ui examples/all-features-demo/master_studio.zs --gizmo paint
  ./target/zstudio-ui examples/all-features-demo/master_studio.zs --mixer --dopesheet
  ./target/zstudio-ui examples/all-features-demo/poster_2d.zs
  ```

---

### 16. Material + Texture Forge — *v0.3.0 Flagship* (`examples/material-texture-studio/forge.zs`)

| Weathered PBR Forge + Live Baked Channel Strip (`showcase-material-forge.png`) | Interactive 3D Surface Paint & Smart Material UI (`--gizmo paint`) |
|---|---|
| ![Material and Texture Forge Render](images/showcase-material-forge.png) | ![ZStudio Interactive 3D Paint Brush & Smart Material UI](images/studio-3d-paint-ui.png) |

| Baked Signed Curvature Diagnostic Channel (`--channel curvature`) |
|---|
| ![ZStudio Curvature Channel Inspector UI](images/studio-channel-inspect-ui.png) |

- **Highlights:** MaterialCraft seamless periodic procedural PBR graphs & physical height blending (`mossy_stone`, `hammered_copper`, `hex_armor`, `forged_carbon`), watertight dihedral-angle UV Atlas (`| unwrap("atlas")`) + MikkTSpace tangents, 16-core SAH-BVH Mesh Map Baking (`| bake(...)`: AO, Curvature, Thickness, World/Tangent Normal + UV dilation), TextureCraft Smart Materials (`worn_titanium`, `aged_brass`) with live `Wear`/`Dirt`/`Dust`/`Glow` sliders, seam-free 3D surface brush painting (`| paint3d(...)` & `Shift+P` / `--gizmo paint`), live 8-mode Diagnostic Channel Inspection (`Shift+C` / `--channel`), and real glTF 2.0 PNG-embedded textured `.glb` + packed ORM/ARM/Unity texture-set export (`--export-textures`).
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/material-texture-studio/forge.zs --gizmo paint
  ./target/zstudio-ui examples/material-texture-studio/forge.zs --view iso --channel curvature
  ./target/zstudio eval --strict --at 0.5 --out out/forge.png --out out/forge.glb --export-textures out/forge_maps --texture-preset gltf examples/material-texture-studio/forge.zs
  ```

---

### 15. PhotoCraft + FilmCraft Pro Finishing & NLE Studio — *v0.2.0 Flagship* (`examples/photocraft-filmcraft-studio/studio_pro.zs`)

| Interactive R/G/B Curves, Levels & NLE Markers (`--color --curve r --dopesheet`) | Interactive Puppet Warp Pin Handles (`--gizmo warp --layer warp_ribbon`) |
|---|---|
| ![ZStudio R/G/B Curves, Levels & NLE Markers UI](images/studio-curves-markers-ui.png) | ![ZStudio Interactive Puppet Warp Pins UI](images/studio-puppet-warp-ui.png) |

- **Highlights:** All **27 ISO/Photoshop blend modes** (`color_dodge`, `screen`, `luminosity`, etc.), SDF **`bevel_emboss`** & **`inner_shadow`**, animated **MLS `puppet_pins`** warp & **`liquify`** twirl, **`smart_sharpen`**, **OkLab `color_match`**, per-channel **`curve_r`/`curve_g`/`curve_b`** + **`levels`**, color-coded **NLE Timeline `marker(...)`** flags, **`multicam(...)`** PiP angle switching, **STFT spectral voice denoise + noise gate + LR4 de-esser**, keyframeable mixer **`gain`/`pan`** automation, J/L-cut offsets, and pure-Blood **layered `.psd`** (24th format) + **`.fcpxml` v1.10** (25th format) export.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --color --curve r --dopesheet --at 0.85
  ./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --gizmo warp --layer warp_ribbon --at 0.85
  ./target/zstudio eval --strict --at 0.85 --out out/studio_pro.png --out out/studio_pro.psd --out out/studio_pro.fcpxml examples/photocraft-filmcraft-studio/studio_pro.zs
  ```

---

### 14. Volumetric Music World — *v0.1.0 Flagship* (`examples/volumetric-music-world/world.zs`)

| Volumetric BVH Path Tracer (`48 spp`, `4 bounces`) | Native Vulkan Broadcast Audio Mixer (`--mixer`) |
|---|---|
| ![Volumetric Music World Path Traced](images/showcase-volumetric-world.png) | ![ZStudio Broadcast Audio Mixer UI](images/studio-mixer-ui.png) |

- **Highlights:** Volumetric God Rays (`fog(volumetric=true, anisotropy=0.74, steps=20)`) with Henyey-Greenstein forward scattering carved by cathedral crown fins, watertight procedural 3D canyon terrain (`terrain(..., kind="canyon")`), Poisson-disk surface scatter (`| scatter(...)`), watertight 3D Voronoi fracture (`| shatter(pieces=6, gap=0.32) | group("shard")`) driven by deterministic rigid-body physics, 4-track pure-Blood polyphonic synth score (`WarmPad` + `ElectricPiano` + `Bass808` + `Pluck` with sidechain ducking & `-14 LUFS` mastering), live FFT spectrum HUD, and Broadcast Audio Mixer (`--mixer` / `A`).
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/volumetric-music-world/world.zs --mixer --at 0.95
  ./target/zstudio render examples/volumetric-music-world/world.zs --mode pathtrace --samples 48 --bounces 4 --at 0.95 --out out/volumetric_world.png
  ./target/zstudio eval --strict --out out/world.mp4 examples/volumetric-music-world/world.zs
  ```

---

### 13. Robotics, 2-Bone IK, Rigid-Body Physics & 2D Vector Pen (`examples/robotics-physics-studio/studio_rig.zs`)

| 2-Bone IK & Rigid-Body Physics Render | Interactive 2D Vector Pen & Bezier Handles (`--gizmo pen`) |
|---|---|
| ![Robotics and Physics Studio](images/showcase-robotics.png) | ![ZStudio Interactive 2D Vector Pen UI](images/studio-pen-ui.png) |

- **Highlights:** Analytical Law-of-Cosines 2-bone IK (`ik(...)`) with animated target, hierarchical parent-child rigging (`rig(...)`), deterministic PGS/SAT rigid-body drop/bounce/tumble physics (`physics_world()` / `physics()`), and Figma/Illustrator-style interactive 2D cubic-Bezier Pen editing (`Shift+E` / `--gizmo pen`).
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --gizmo pen --layer ik_arc_curve --at 0.95
  ./target/zstudio render examples/robotics-physics-studio/studio_rig.zs --at 0.95 --out out/robotics.png
  ```

---

### 12. Cycles-Class BVH Progressive Path Tracing Studio (`examples/pathtrace-studio/studio_pt.zs`)

| 64-spp 5-Bounce BVH Path Traced Beauty Still | Live Progressive Path Tracing in `zstudio-ui` (`--mode pathtrace`) |
|---|---|
| ![64-spp 5-Bounce Pure-Blood Path Tracer](images/showcase-pathtrace.png) | ![Progressive Path Tracing Studio UI](images/studio-pathtrace-ui.png) |

- **Highlights:** 16-core SAH BVH progressive path tracer with multi-bounce GI color bleed, physical `RectArea` softbox penumbras, Veach MIS HDRI sampling, rainbow chromatic glass dispersion, glowing ZSL Voronoi core, and 4-pass AOV-guided À-Trous denoising.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64
  ./target/zstudio render examples/pathtrace-studio/studio_pt.zs --view front --mode pathtrace --samples 64 --bounces 5 --out out/pathtrace_beauty.png
  ```

---

### 11. Modular Spline Cinema Launch & Direct-Manipulation Studio (`examples/spline-cinema-launch/launch.zs`)

| Editable Cubic-Bezier Graph Handles (`--graph`) | Direct-Manipulation Gizmos & Figma Snap Guides (`--gizmo move`) |
|---|---|
| ![Editable Cubic-Bezier Graph UI](images/studio-graph-bezier-ui.png) | ![Direct-Manipulation Gizmo UI](images/studio-gizmo-ui.png) |

- **Highlights:** Multi-file `.zs` `import "lib/studio_theme.zs"`, 3D Catmull-Rom arc-length camera rail (`follow_path(..., look_at="core", bank=6.0)`), draggable cubic-Bezier curve tangents, direct 2D/3D viewport gizmos, karaoke `.srt` captions, and universal pure-Blood ITU-T H.264 P-slice + ISO `fLaC` `.mp4` export.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/spline-cinema-launch/launch.zs --graph --graph-track 0 --at 1.65
  ./target/zstudio eval --strict --out out/launch.mp4 examples/spline-cinema-launch/launch.zs
  ```

---

### 10. Broadcast Commercial & EffectCraft VFX Composite (`examples/broadcast-commercial/commercial.zs`)

| Rec.709 YUV Vectorscope & Skin-Tone Line (`--scope vectorscope`) | RGB Parade & Nested 4-Point Corner-Pin Precomp (`--scope parade`) |
|---|---|
| ![Broadcast Commercial Vectorscope](images/studio-scopes-vectorscope-ui.png) | ![Broadcast Commercial RGB Parade](images/studio-scopes-parade-ui.png) |

- **Highlights:** Exact `254,016,000,000` ticks/sec broadcast timebase, nested `precomp()` perspective-warped via 4-point `corner_pin`, true shutter-angle `motion_blur(shutter=180)`, `wiggle` + `@layer.prop` pick-whip motion expressions, beat-reactive particles, sidechain-ducked 3-band EQ/compressed audio, SMPTE timecode, karaoke `.srt` subtitles, and `.otio`/`.edl` NLE interchange.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope vectorscope --at 1.90
  ./target/zstudio eval --strict --out out/commercial.mkv --out out/commercial.otio --out out/commercial.edl examples/broadcast-commercial/commercial.zs
  ```

---

### 9. Motion VFX & Audio-Reactive Product Reel (`examples/motion-vfx-reel/reel.zs`)

| Dopesheet & Mirrored Audio Waveform (`--dopesheet`) | Visual Bezier Curve Graph (`--graph`) |
|---|---|
| ![Motion VFX Dopesheet and Audio Waveform](images/studio-dopesheet-audio-ui.png) | ![Motion VFX Visual Graph](images/studio-graph-ui.png) |

- **Highlights:** 120 BPM synthesized 9-voice trailer soundtrack mastered to `-14 LUFS`, `zoom_blur` sequence transition, anamorphic lens flare, camera shake, kinetic staggered typography, self-drawing SVG path (`draw_end`), and 16-band FFT `audio_bars()`.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/motion-vfx-reel/reel.zs --dopesheet --at 0.45
  ./target/zstudio eval --strict --out out/reel.mp4 --out out/reel.wav examples/motion-vfx-reel/reel.zs
  ```

---

### 8. LightCraft Photographic Color Lab (`examples/photo-color-studio/studio.zs`)

![LightCraft Color Lab Before/After Split Compare](images/studio-photo-split-ui.png)

- **Highlights:** 32-bit scene-referred linear + OkLCh color grading (`kodak_portra` preset, OkLCh Lift/Gain wheels, 8-band HSL, optical halation, physical film grain, composable local radial mask grade) with live RGB+Luma Histogram and interactive Before/After Split Compare (`\`).
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/photo-color-studio/studio.zs --color --split
  ./target/zstudio render examples/photo-color-studio/studio.zs --out out/photo_portra.png
  ```

---

### 7. Editorial VectorCraft Poster (`examples/editorial-vector-poster/editorial.zs`)

![Editorial VectorCraft Poster](images/showcase-editorial.png)

- **Highlights:** 3×3 linear-light Catmull-Rom Mesh Gradient, frosted `BackdropBlur` card, exact 2D Pathfinder booleans (`punite`/`psub`/`prepeat_radial`), curved `text_on_path`, outer glows, and pure-Blood PNG + SVG + Vector PDF 1.7 export.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/editorial-vector-poster/editorial.zs
  ./target/zstudio render examples/editorial-vector-poster/editorial.zs --out out/editorial.pdf
  ```

---

### 6. Cyber ZSL Shader & Animated Camera Studio (`examples/cyber-shader-studio/cyber.zs`)

| Cyber ZSL Shader Render | Native Vulkan 3D Studio UI |
|---|---|
| ![Cyber Shader Studio Render](images/showcase-cyber.png) | ![Cyber Shader Studio UI](images/studio-cyber-ui.png) |

- **Highlights:** Composable ZSL procedural node shaders (`voronoi`, `smoothstep`, `wave`, `fresnel`, `mix`, `bump`), PMREM `cyber` HDRI environment, `RectArea` + `Point` lights, carbon clearcoat plinth, dispersive refractive glass ring, and animated camera orbit.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/cyber-shader-studio/cyber.zs
  ./target/zstudio render examples/cyber-shader-studio/cyber.zs --at 1.0 --out out/cyber.png
  ```

---

### 5. Organic Sculpt & Swept Ribbons Studio (`examples/organic-sculpt-studio/sculpt.zs`)

![Organic Sculpt Studio](images/showcase-sculpt.png)

- **Highlights:** $C^2$ polynomial smooth SDF booleans (`smooth_add`/`smooth_cut`), general polyhedral curved bevels, 3D Bezier/NURBS `sweep` ribbons, and transparent-background `stage3d`.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/organic-sculpt-studio/sculpt.zs
  ```

---

### 4. Audio Visualizer Gyroscope Poster (`examples/audio-visualizer-poster/poster.zs`)

![Audio Visualizer Poster](images/showcase-poster.png)

- **Highlights:** Nested metallic 3D gyroscope sculpture composited seamlessly into a 2D editorial graphic poster layout with flexbox cards and typography.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/audio-visualizer-poster/poster.zs
  ```

---

### 3. Parametric CNC Quadcopter Drone Frame (`examples/drone-frame-cad/drone.zs`)

![CNC Drone Frame CAD Studio](images/studio-drone-ui.png)

- **Highlights:** Watertight 2D parametric sketch booleans (`union2d`/`cut2d`/`fillet2d`) extruded into a CNC titanium unibody X-frame with mounted brushless motors, curved polyhedral bevels, 4-state contact verification, and analytic STEP AP214/AP242 + 4-view blueprint export.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/drone-frame-cad/drone.zs --view iso
  ./target/zstudio render examples/drone-frame-cad/drone.zs --mode section --out out/drone_section.png
  ```

---

### 2. SaaS / Creative Engine Launch Motion Video (`examples/product-launch-video/launch.zs`)

- **Highlights:** Multi-sequence 4-second 30 fps anchored launch video combining animated UI cards, staggered kinetic typography, and embedded 3D product stage.
- **Try it:**
  ```sh
  ./target/zstudio-ui --player examples/product-launch-video/launch.zs
  ./target/zstudio eval --strict --out out/product_launch.mp4 examples/product-launch-video/launch.zs
  ```

---

### 1. Precision Mechanical Watch Movement & Case (`examples/mechanical-watch/watch.zs`)

![Mechanical Watch CAD Studio](images/studio-watch-ui.png)

- **Highlights:** Multi-part watertight mechanical watch assembly (beveled case, sapphire crystal dome, crown, involute gear train, hands, lugs) verified with exact 4-state CAD clearances (`CONTACT` / `NEAR_GAP` / `INTERSECTING`), post-boolean analytic STEP AP214 export, and dimensioned 4-view orthographic SVG blueprints.
- **Try it:**
  ```sh
  ./target/zstudio-ui examples/mechanical-watch/watch.zs --view iso
  ./target/zstudio eval --strict --out out/watch.glb --out out/watch.step --out out/watch_blueprint.svg examples/mechanical-watch/watch.zs
  ```

---

## Compact Starter & Tutorial Examples

| Example | Path | Focus |
|---|---|---|
| **Kinetic Promo** | [`examples/kinetic-promo/promo.zs`](../examples/kinetic-promo/promo.zs) | Minimal 2D kinetic typography & anchored sequence DAG |
| **SVG Morph Diagram** | [`examples/svg-morph-diagram/diagram.zs`](../examples/svg-morph-diagram/diagram.zs) | Vector diagram primitives, animated SVG/SMIL & Lottie JSON export |
| **Parametric CAD Gearbox** | [`examples/cad-gearbox/gearbox.zs`](../examples/cad-gearbox/gearbox.zs) | Involute `gear()`, reusable `def` cutters, clearance checks & STEP export |
| **Hybrid Product Film** | [`examples/hybrid-product-film/film.zs`](../examples/hybrid-product-film/film.zs) | Compact hybrid 2D title overlay + beveled 3D CAD housing |

Want to scaffold a fresh project from a built-in template? Run:

```sh
./target/zstudio new <commercial|cad|poster|reel|visualizer> my-project
```
