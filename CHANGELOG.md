# Changelog

All notable changes to **ZStudio** are documented in this file.

The format follows user-facing release notes organized by capability, highlighting features, improvements, and bug fixes for both human creators and AI agents.

---

## [0.9.4] — 2027-01-01

**Hardware Vulkan `GpuCompFx2D` v3 (`Puppet Warp`, `Liquify`, `Corner Pin` & `Chroma Key`), Hardware Vulkan `VK-PT` v5 (`Clearcoat` GGX, `Anisotropic` GGX + Heitz VNDF & `Subsurface Scattering` SSS), Interactive Radial `Local Mask` Viewport Overlay, Extended Material Optics Overrides (`ior`, `transmission`, `anisotropy`, `subsurface`), and 4-Slot Camera View Bookmarks (`Alt+1..4`)** — Cycle 13 studio milestone (`516/516` passing tests, `0` warnings, `0` new lint advice, `22/22` strict example lint clean, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Hardware Vulkan `GpuCompFx2D` v3 (`pkg/zvector/src/gpu_fx.blood`, `pkg/zstudio/gpu/src/comp_fx_wgsl.blood`, `pkg/zstudio/ir/src/eval.blood`, `apps/zstudio-ui/src/gpu_shim.c`, `apps/zstudio-cli`):**
  - Added 4 GPU-accelerated 2D deformation & keying operations (`puppet_warp_rgba`, `liquify_rgba`, `corner_pin_rgba`, `chroma_key_rgba`) and 4 WGSL compute entry points (`22` compute entry points total, staying at `7/8` SSBOs with zero C FFI changes by packing up to `64` pins/strokes into `@binding(2) in_b` with min buffer capacity `512 px` / `2048 B`):
    - `cs_puppet_warp` (Schaefer 2006 Moving Least Squares deformation),
    - `cs_liquify` (reverse-order Push / Bloat / Pinch / Twirl brush strokes),
    - `cs_corner_pin` (inverse homography with analytical Jacobian 1 px edge anti-aliasing), and
    - `cs_chroma_key` (Rec.709 CbCr keying with green/blue spill suppression).
  - Wired into `zstudio-ui` (`UiGpuCompFx2D`) and `zstudio-cli` (`CliGpuCompFx2D` + `doc_uses_comp_fx_2d_rec`) with zero C11 compiler warnings in both Vulkan and `-U__linux__` CI stub modes.
- **Hardware Vulkan `VK-PT` v5 — Clearcoat, Anisotropic GGX & Subsurface Scattering (`pkg/zcad`, `pkg/zstudio/dsl`, `pkg/zstudio/ir`, `pkg/zstudio/gpu/src/pt_wgsl.blood`, `apps/zstudio-cli`, `apps/zstudio-ui`):**
  - Added `Material.subsurface: f32 = 0.0` across `zcad.Material`, `MatSnap`, CPU path tracer (front wrap diffuse + backlit thin-slab transmission skipping same-material exit faces + stochastic interior SSS scatter), `.zs` DSL `mat(..., subsurface=)`, and IR JSON serialization.
  - Packed `anisotropy_rot` and `subsurface` into two unread padding slots inside the existing `96 B` `PtMat` struct (zero C shim changes) and implemented dielectric **Clearcoat GGX** (RIS/NEE + stochastic coat bounce + MIS), glTF **Anisotropic GGX + Heitz VNDF**, and **Subsurface Scattering** (wrap diffuse + backlit thin-slab `trace_sss_back_shadow` + interior SSS bounce) in `pt_wgsl.blood`.
- **Material Optics Overrides, Interactive Radial `Local Mask` Viewport Overlay & Camera Bookmarks (`pkg/zstudio/ir/src/{overrides,cmd}.blood`, `apps/zstudio-ui`, `apps/zstudio-mcp`):**
  - Added non-destructive material overrides `solid(<name>).{ior, transmission, anisotropy, subsurface}` (setting `double_sided = true` when `transmission > 0.01`) and collapsible **Optics & Surface** material controls in the Studio UI Inspector.
  - Added `comp(<name>).grade.mask_{cx,cy,rx,ry,feather,invert,exposure,temp,sat}` overrides and an interactive **Local Mask** Color Lab card + 2-layer dashed radial ellipse overlay with draggable center/`rx`/`ry` handles on the 2D viewport (single-undo drag coalescing, live Vulkan `VK-G`).
  - Added `camera.bookmark_{1..4}` IR overrides with 4-slot **Views 1–4** controls in `Camera & DOF` (`Alt+1..4` smooth glide recall, `Ctrl+Alt+1..4` save, `Save`/`Clear` pills) and synced MCP `overrides` documentation (`tools/list` = `3,822 <= 4,400` chars).

### 🔧 Measured Parity & Quality (`v0.9.3` → `v0.9.4`)

| Verification / Parity Check | `16-Core CPU` | `v0.9.4` Vulkan GPU (`--gpu`) | Result |
|---|---:|---:|---:|
| **`warp_1080p.zs` (`PuppetWarp` + `Liquify` + `CornerPin` + `ChromaKey`, `1920×1080`)** | Reference | Live Vulkan Compute | **`SSIM = 0.99999993`**, **`PSNR = 83.31 dB`**, `MAE = 0.00029`, `max_abs_diff = 2`, `0.0%` diff pixels |
| **`photocraft-filmcraft-studio/studio_pro.zs` (`PuppetWarp` + `SmartSharpen` + Grade)** | Reference | Live Vulkan Compute | **`SSIM = 0.99986`**, `PSNR = 61.96 dB`, `max_abs_diff = 4` |
| **`photo-color-studio/studio.zs` (Radial `mask_*` Local Mask Overrides)** | Reference | Live Vulkan `VK-G` | **`SSIM = 0.99961`**, `PSNR = 57.43 dB`, `max_abs_diff = 4` |
| **`VK-PT` v5 Materials (`subsurface=0.95` jade + `anisotropy=0.90` gold + `clearcoat=1.0` lacquer, `48 spp`, `4 bounces`)** | Baseline (`0.0`) | Live Vulkan `VK-PT` v5 | Backlit jade SSS glow + directional brushed gold + dielectric clearcoat highlight (`max_abs_diff = 195`, zero TDR) |

### 🐛 Bug Fixes & Testing

- Hashed `Material.subsurface` into `CliGpuCache` `compute_scene_geo_key` so non-destructive subsurface tweaks invalidate cached Vulkan scene geometry cleanly.
- Expanded the pure-Blood automated test suite from `503` to **`516 / 516` passing tests** (`+13` tests covering `GpuCompFx2D` v3 packers/wrappers and live Vulkan parity for Puppet Warp / Liquify / Corner Pin / Chroma Key, CPU + Vulkan `VK-PT` v5 Clearcoat / Anisotropy / SSS, material optics overrides, radial `mask_*` overrides, and `camera.bookmark_1..4` persistence across IR, CLI, UI, and MCP).

---

## [0.9.3] — 2026-12-31

**Hardware Vulkan `GpuCompFx2D` v2 (Bilateral Blur, Damped Richardson–Lucy Smart Sharpen & 3D fBM Turbulent Displace), Hardware Vulkan `VK-PT` v4 (Shirley–Chiu Thin-Lens DOF Bokeh & Hero-Wavelength Chromatic Glass Dispersion), Interactive 8-Band HSL Color Mixer, Click-to-Focus Camera DOF Raycast, and Non-Destructive `Decimate` & `Dispersion` Overrides** — Cycle 12 studio milestone (`503/503` passing tests, `0` warnings, `0` new lint advice, `22/22` strict example lint clean, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Hardware Vulkan `GpuCompFx2D` v2 (`pkg/zvector/src/gpu_fx.blood`, `pkg/zstudio/gpu/src/comp_fx_wgsl.blood`, `pkg/zstudio/ir/src/eval.blood`, `apps/zstudio-ui/src/gpu_shim.c`, `apps/zstudio-cli`):**
  - Added 3 GPU-accelerated PhotoCraft/compositing operations (`bilateral_rgba`, `smart_sharpen_rgba`, `turbulent_displace_rgba`) + 9 WGSL compute entry points (`cs_bilateral`, 7-stage damped Richardson–Lucy + edge-aware USM `cs_rl_*`, `cs_turb_displace`) using `7/8` storage buffers (`@binding(6..7)` `work2_f32`/`work3_f32`, `< 128 MiB` per buffer even at 4K UHD, unchanged `160 B` UBO, zero C11 warnings in Vulkan & `-U__linux__` stub modes).
  - Verified **bit-for-bit (`0.0` MAE, `0` max RGB, `0` max alpha)** live Vulkan vs CPU parity across `Bilateral`, `SmartSharpen` (including transparent pixel preservation), and `TurbulentDisplace`.
- **Hardware Vulkan `VK-PT` v4 — Thin-Lens Physical DOF Bokeh & Chromatic Glass Dispersion (`pkg/zstudio/gpu/src/pt_wgsl.blood`, `apps/zstudio-cli`, `apps/zstudio-ui`, `apps/zstudio-mcp`):**
  - Added Shirley–Chiu `sample_concentric_disk`, flat focal-plane projection (`focus_dist / max(dot(rd, fwd), 0.1)`), and CPU-calibrated `dof_aperture = dof_strength * focus_dist * 0.045`.
  - Added hero-wavelength RGB Cauchy glass dispersion via `mat.glass_ior.z` (`ior_eff = ior ± dispersion * 0.6`, persistent across glass entry/exit faces, zero overhead when `dispersion == 0`) with TDR-safe `max_batch` caps (`2`/`4` spp) for high-bounce dispersive glass.
  - Added `--dof-focus <f32>` CLI flag, `--dof`/`--dof-focus` UI CLI flags, MCP `dof`/`dof_focus` properties on `eval`/`export` (`3,738 <= 4,400` chars), and forwarded `FrameRenderOptions.{dof_strength, dof_focus_dist}` into `Comp2D` `.Stage3D` renders.
- **Interactive 8-Band HSL Color Mixer, Camera DOF Focus Pick & `Decimate`/`Dispersion` Overrides (`pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`, `apps/zstudio-mcp`):**
  - Added `comp(<c>).grade.{hsl_red..hsl_magenta}` `.Vec3` overrides (replacing duplicate band entries cleanly) and an 8-swatch `HSL Mixer` (`R O Y G A B P M` + `Hue °` / `Sat` / `Lum` + `Reset`) in the Studio UI Color Tab running live on Vulkan `VK-G`.
  - Added collapsible `Camera & DOF` Inspector card (`Aperture`, `Focus`/`Auto`, `Pick Focus` pill + `Alt+Click` 3D surface raycast focus pull across all 4 render backends).
  - Added non-destructive `solid(<name>).decimate_ratio` (`0.1..1.0`, QEM manifold-guarded `<= 24k` faces, `target >= 12`) in `CAD Modifiers` and `solid(<name>).dispersion` (`0.0..1.0`) in Material Inspector + CLI/MCP exports.

### 🔧 Measured Performance & Parity (`v0.9.2` → `v0.9.3`)

| Benchmark / Parity Check | `16-Core CPU` | `v0.9.3` Vulkan GPU (`--gpu`) | Speedup / Parity |
|---|---:|---:|---:|
| **`1920×1080` 24f Retouch MP4 (`SmartSharpen` + `Bilateral` + `TurbulentDisplace` + `KodakPortra` + `hsl_aqua`)** | `13,979.9 ms` render (`16,181.6 ms` total) | **`3,853.0 ms` render (`6,502.6 ms` total)** | **`3.63×` faster render (`2.49×` total)**, **`SSIM = 0.999996`**, `PSNR = 81.53 dB`, `MAE = 0.00045` |
| **`photocraft-filmcraft-studio/studio_pro.zs` (12f `SmartSharpen` + Grade MP4)** | `4,276.1 ms` render (`5,046.8 ms` total) | **`3,427.5 ms` render (`3,879.3 ms` total)** | **`1.25×` faster render (`1.30×` total)**, **`SSIM = 0.99986`**, `PSNR = 62.09 dB` |
| **`CompFx2D` v2 Unit Parity (`Bilateral`, `SmartSharpen`, `TurbulentDisplace`, `256×256`)** | Reference | Live Vulkan Compute | **`mean_abs = 0.0`, `max_rgb = 0`, `max_alpha = 0`** (bit-exact!) |

### 🐛 Bug Fixes

- Fixed `VK-PT` DOF aperture calibration mismatch (`dof_strength * focus_dist * 0.045` + flat focal plane) and AMDGPU 2.0s compute TDR on high-bounce dispersive glass (`max_batch = 2/4`).
- Fixed CLI dropping `--dof` on `Comp2D` `.Stage3D` renders by forwarding `FrameRenderOptions.{dof_strength, dof_focus_dist}` and bypassing `VK-PBR` raster on HD `.Shaded` DOF renders so CPU macro-DOF renders cleanly.
- Fixed unguarded `.Vec3` branch in `zstudio-ui` `apply_grade_override_entry` so 8-band `hsl_*` overrides keep full `[-1, 1]` saturation/luminance range cleanly separate from `lift`/`gamma`/`gain` wheels.
- Expanded the pure-Blood automated test suite from `491` to **`503 / 503` passing tests** (`+12` tests covering `GpuCompFx2D` v2, bit-exact live Vulkan `Bilateral`/`SmartSharpen`/`TurbulentDisplace` parity, `VK-PT` v4 DOF + dispersion, 8-band HSL overrides, Click-to-Focus DOF, and watertight `decimate_ratio` STL/MCP export).

---

## [0.9.2] — 2026-12-31

**Hardware Vulkan `GpuPostGrade` v2 (`.cube` 3D LUT + Composable `local_masks`), Hardware Vulkan 2D Compositor & Post-FX Compute (`GpuCompFx2D`: Blur, 12 Transitions, 5 VFX Passes & 29 PSD Blends), Non-Destructive CAD Modifiers v3 (`Shell`, `Subsurf`, `Radial Array`), Interactive 2D Polar OkLCh Color Wheels (`Lift`/`Gamma`/`Gain`), and `Comp2D` `VK-G` HUD Fixes** — Cycle 11 studio milestone (`491/491` passing tests, `0` warnings, `0` new lint advice, `22/22` strict example lint clean, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Hardware Vulkan `GpuPostGrade` v2 — `.cube` 3D LUT + Composable `local_masks` (`pkg/zstudio/gpu/src/grade_wgsl.blood`, `pkg/zvector/src/grade.blood`, `apps/zstudio-ui/src/gpu_shim.c`):**
  - Expanded `GradeUniforms` to `320 B`, added `@binding(6)` trilinear `.cube` 3D LUT (`2..=65`), `@binding(7)` composable `local_masks` (`<= 16` masks × `<= 64` `Linear`/`Radial`/`LumaRange`/`ColorRange` shapes, staying at `7/8` storage buffers), per-mask 256-entry 1D curves (`zvector.build_monotone_curve_lut_256` packed into `@binding(1)`), and 9th compute pipeline `cs_local_masks`.
  - Unlocks 100% hardware Vulkan film-grade acceleration for local-mask PhotoCraft compositions including `examples/photo-color-studio/studio.zs` (`SSIM = 0.99961`, `PSNR = 57.43 dB`).
- **Hardware Vulkan 2D Compositor & Post-FX Compute (`pkg/zvector/src/{gpu_fx,raster}.blood`, `pkg/zstudio/gpu/src/comp_fx_wgsl.blood`, `pkg/zstudio/ir/src/eval.blood`, `apps/zstudio-ui`, `apps/zstudio-cli`):**
  - Added zero-cap `zvector.GpuCompFx2D` service (`GpuCompFx2D.CpuOnly` default) and unified 9-entrypoint WGSL compute shader (`COMP_FX_2D_COMPUTE_WGSL` + `zstudio_gpu_comp_fx_2d`, `5/8` storage buffers, zero C11 warnings in Vulkan & `-U__linux__` stub modes) covering:
    - ROI-cropped premultiplied Gaussian blur (`GaussianBlur`, `BackdropBlur`, `DropShadow` gated at `roi_px >= 65_536 && sigma >= 1.5`),
    - All 12 video `TransitionKind`s (`Crossfade`, `Wipe*`, `Iris`, `Slide*`, `ZoomBlur`, `Glitch`, `LumaWipe`),
    - All 5 chained `VfxStack` passes (`CameraShake`, `RadialBlur`, `DirectionalBlur`, `Glitch`, `LensFlare`) in a single command submission, and
    - All 29 ISO/PSD + Matte `BlendMode`s (`composite_rgba_blend_parallel_gpu` + tightly gated `FloatBuf` dispatch).
  - Wired `UiGpuCompFx2D` into `zstudio-ui` and `CliGpuCompFx2D` into `zstudio-cli` (`"backend": "vulkan_comp_fx"` / `"vulkan_grade"` / `"vulkan_stage3d"`).
- **Non-Destructive CAD Modifiers v3 (`shell`, `subsurf`, `radial_count`, `radial_radius`) (`pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`, `apps/zstudio-cli`, `apps/zstudio-mcp`):**
  - Added 4 manifold-guarded solid overrides ordered `shell` (`<= 24k` faces, open top) → `subsurf` (`0..=2`, `<= 16k/lvl`, `crease_deg = 60°` solving low-subdivision box bending) → `taper`/`twist`/`bend`/`mirror_axis` → `radial_count`/`radial_radius` (`1..=12`, `<= 96k` faces) → world transforms → sculpt → taubin → smooth angle.
  - Added `Subsurf 0|1|2` segmented pills, `Shell`, `Radial`, and conditional `Radius` sliders to Studio UI `CAD Modifiers` card + MCP `eval.overrides` (`3,843 <= 4,400` chars).
- **Interactive 2D Polar OkLCh Color Wheels (`Lift | Gamma | Gain`) (`pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`):**
  - Added `comp(<name>).grade.{lift,gamma,gain}` `.Vec3([hue_deg, sat, luma])` IR overrides and a live `116×116` polar OkLCh wheel drag pad (`Lift | Gamma | Gain`, 36-segment chromatic ring, glowing puck, `Luma` slider, single-undo drag coalescing, `Reset`) running live on Vulkan (`VK-G`) with live broadcast scopes.

### 🔧 Measured Performance & Parity (`v0.9.1` → `v0.9.2`)

| Benchmark / Parity Check | `16-Core CPU` | `v0.9.2` Vulkan GPU (`--gpu`) | Speedup / Parity |
|---|---:|---:|---:|
| **`1920×1080` 24f Full-FX MP4 (`ZoomBlur` + `Shake`/`RadialBlur`/`LensFlare` + `Blur` + `KodakPortra` + Radial `mask_grade`)** | `29,234.0 ms` render (`32,806.3 ms` total) | **`6,068.0 ms` render (`9,466.2 ms` total)** | **`4.82×` faster render (`3.47×` total)**, **`SSIM = 0.99985`**, `PSNR = 64.25 dB`, `max_abs_diff = 2` |
| **`motion-vfx-reel/reel.zs` (24f VFX + ZoomBlur + Blur + Grade MP4)** | `12,771.2 ms` render (`14,869.8 ms` total) | **`10,658.7 ms` render (`12,644.7 ms` total)** | **`1.20×` faster render**, **`SSIM = 0.99915`**, `PSNR = 45.42 dB` |
| **`photo-color-studio/studio.zs` (12f Local-Mask `mask_grade` + `KodakPortra` MP4)** | `6,253.2 ms` render | **`6,114.1 ms` render (`vulkan_grade`)** | Unlocked on Vulkan (`SSIM = 0.99961`, `PSNR = 57.43 dB`, `max_abs_diff = 4`) |

### 🐛 Bug Fixes

- Added `RenderBackend.VkGrade` (`" · VK-G"`), appended the active backend suffix to `artboard_telemetry`, and fixed hybrid 2D+3D `Comp2D` HUD pill visibility in `apps/zstudio-ui/src/view.blood`.
- Expanded the pure-Blood automated test suite from `477` to **`491 / 491` passing tests** (`+14` tests covering `zvector.GpuCompFx2D`, `build_monotone_curve_lut_256`, `grade_wgsl` v2 `.cube` + `local_masks` + `comp_fx_wgsl`, live Vulkan parity for all Grade v2 & CompFx2D passes, CAD Modifiers v3 watertight STL/MCP/UI parity, and interactive Color Wheels + `VK-G` HUD).

---

## [0.9.1] — 2026-12-31

**Hardware Vulkan 2D Film Grade & Post-FX Compute (`GpuPostGrade`), Live Vulkan `Comp2D` Acceleration & `< 2 ms` Interactive Color Tab Re-Grading, Timeline Audio Waveform Ribbon, Non-Destructive CAD Modifiers v2 (`Bend` & `Mirror`), and `22/22` Strict Example Lint Clean** — Cycle 10 studio milestone (`477/477` passing tests, `0` warnings, `0` new lint advice, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Hardware Vulkan 2D Film Grade & Post-FX Compute (`pkg/zstudio/gpu/src/grade_wgsl.blood`, `pkg/zvector/src/grade.blood`, `pkg/zstudio/ir/src/eval.blood`, `apps/zstudio-ui/src/gpu_shim.c`, `apps/zstudio-cli`):**
  - Added pure-Blood 8-entrypoint WGSL compute pipeline (`GRADE_POST_COMPUTE_WGSL`: `cs_unpack`, `cs_blur_h_clarity`, `cs_apply_clarity`, `cs_blur_h_sharpen`, `cs_apply_sharpen`, `cs_grade_core`, `cs_blur_h_halation`, `cs_finalize`) with a 272-byte uniform packer and 4096-byte fused 256-entry RGB/Levels/Curves LUT (`zvector.build_grade_fused_lut_256`), accelerating **all 8 built-in film presets** (`Cinematic`, `KodakPortra`, `FujiVelvia`, `Noir`, `Editorial`, `CyberGrade`, `WarmFilm`, `Matte`), sRGB-HSV 8-band HSL, OkLCh color wheels, optical halation, chromatic aberration, clarity, sharpen, vignette, deterministic film grain, and verbatim alpha preservation.
  - Added zero-realloc cached Vulkan compute dispatch (`zstudio_gpu_grade_rgba`, 5 storage buffers `<= 8`, zero C11 warnings in both Vulkan and `-U__linux__` CI stub modes) plus zero-cap `zstudio.ir.GpuPostGrade` service (`GpuPostGrade.CpuOnly` fallback) and `resolve_effective_comp_grade_for_frame`.
  - Wired `CliGpuPostGrade` into `zstudio render --gpu`, `eval --gpu`, and `bench --gpu` (`"backend": "vulkan_grade"` for 2D graded comps and combined `"vulkan_stage3d"` + post-grade for hybrid scenes).
- **Live Vulkan `Comp2D` Acceleration, Instant Color Tab Re-Grading & Timeline Audio Waveform Ribbon (`apps/zstudio-ui/src/{gpu_vk,state,controller,view}.blood`):**
  - Routed `Comp2D` rendering in `zstudio-ui` (both interactive & HD settle) through `UiGpuStage3D` + `UiGpuPostGrade`.
  - Added dedicated ungraded frame caching (`cached_comp_ungraded_*`, preserving `viewport_raw_rgba.is_none()` when `!split_compare`) so dragging Color Tab sliders skips full 2D/3D composition re-evaluation and re-grades directly on Vulkan while eliminating the 2× double render during `split_compare`.
  - Rendered a 96-bar mirrored emerald audio waveform ribbon (`draw_mirrored_waveform_bars`, 0 triangles) directly inside the timeline `draw_keyframe_ruler` reusing `state.cached_waveform_peaks`.
- **Non-Destructive CAD Modifiers v2 (`bend`, `mirror_axis`) (`pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`, `apps/zstudio-cli`, `apps/zstudio-mcp`):**
  - Added `solid(<name>).bend` (`-180..180°`, UI `-90..90°`) and `solid(<name>).mirror_axis` (`x|y|z` around `bb.center()`, preserving outward winding, positive volume, UVs, and exact vertex/face counts for 100% BVH-refit compatibility) across IR overrides, Studio UI `CAD Modifiers` Inspector card (`Bend °` slider + `Mirror: Off/X/Y/Z` pill + `Reset`), CLI STL/3D exports, and MCP `eval` schema (`3,882 <= 4,400` chars).

### 🔧 Measured Performance & Parity (`v0.9.0` → `v0.9.1`)

| Benchmark / Parity Check | `16-Core CPU` | `v0.9.1` Vulkan GPU (`--gpu`) | Result |
|---|---:|---:|---:|
| **`1920×1080` 30-Frame `CyberGrade` MP4 (Clarity + 8-band HSL + Halation + CA + Grain)** | `7,962.6 ms` render (`10,493.4 ms` total) | **`3,440.1 ms` render (`5,656.0 ms` total)** | **`2.31×` faster render** (`~9×` faster raw film post-grade, `SSIM = 0.99897`, `PSNR = 48.37 dB`) |
| **`studio_pro.zs` (`1280×720`) CPU vs GPU Film Grade Diff** | Reference | `vulkan_grade` | **`SSIM = 0.99988`**, **`PSNR = 62.43 dB`**, `MAE = 0.031 / 255` |
| **All 6 Tested Film Presets + Custom Grade (`zstudio-ui` Live Vulkan Parity)** | Reference | `try_grade_vulkan_rgba` | **`max_rgb <= 1 / 255`** (`0 / 255` bit-exact custom), **`max_alpha = 0`** |

### 🐛 Fixes & Polish

- Fixed a 1-pixel `badge_text` vertical box overflow (`h=14` → `h=18`) in `examples/hybrid-product-film/film.zs`, bringing **`22 / 22`** flagship `.zs` examples to **`0` errors and `0` warnings** under `zstudio lint --strict`.
- Updated `skills/zstudio/SKILL.md` from `v0.3.1` to `v0.9.1` covering `--gpu` Vulkan `VK-PT` v3, `zstudio bench`, 7-brush `sculpt_strokes`, `pbr_mat`, all 6 CAD modifiers (`smooth_angle`, `taubin_iters`, `taper`, `twist`, `bend`, `mirror_axis`), GPU post-grade, and timeline audio waveform.
- Expanded the pure-Blood automated test suite from `465` to **`477 / 477` passing tests** (`+12` tests covering `GRADE_POST_COMPUTE_WGSL` & ABI packing, `GpuPostGrade` service & `resolve_effective_comp_grade_for_frame`, live Vulkan grade parity across presets, `Comp2D` ungraded cache hits, CLI `CliGpuPostGrade`, and `bend`/`mirror_axis` watertight STL/MCP/UI parity).

---

## [0.9.0] — 2026-12-31

**`O(N)` Bottom-Up SAH-BVH Refit, Zero-Realloc Vulkan Buffer & Bind-Group Retention, Persistent CLI Multi-Frame `CliGpuCache`, 7-Brush Sculpt v2 (`Grab` / `Pinch` / `ClayStrips`), and Non-Destructive CAD Modifiers (`Taper` / `Twist` / `Taubin` / `Smooth °`)** — Cycle 9 studio milestone (`465/465` passing tests, `0` warnings, `0` new lint advice, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Kopta/Wald `O(N)` Bottom-Up SAH-BVH Refit & Scale-Invariant SAH Drift Guard (`pkg/zcad/src/bvh.blood`, `pkg/zstudio/gpu/src/pt_wgsl.blood`, `apps/zstudio-ui`):**
  - Added root-area-normalized `zcad.compute_bvh_sah_cost` and single-pass reverse-order `zcad.refit_sah_bvh_nodes` (zero recursion, zero heap allocations).
  - Added `PtBvhRefitState`, `pack_pt_scene_with_refit`, and `refit_pt_scene_for_gpu` reusing `bvh_bytes`/`tri_bytes`/`mat_bytes`/`light_bytes` in-place via `.clear()` with automatic `> 1.35×` SAH drift rebuild fallback, wired into both `zstudio-ui` (`StudioState.cached_vk_pt_refit`) and `zstudio-cli`.
- **Persistent Multi-Frame `CliGpuCache` inside `CliGpu.Vulkan` (`apps/zstudio-cli/src/{gpu_vk,main}.blood`):**
  - Added Blood-native `Mutex<CliGpuCache>` inside `CliGpu.Vulkan` (zero service signature changes) caching `PackedPbrArrays`, `env_bytes`, `geo_wgsl_bytes`, `pt_wgsl_bytes`, `PackedGpuScene`, and `PackedPtGpuScene` + `PtBvhRefitState` across multi-frame `--gpu` sequences, lifting `provide { CliGpuStage3D }` outside the `render_frames_seq` loop.
- **Sculpt v2 — 7 Manifold-Preserving Brushes (`pkg/zcad/src/sculpt.blood`, `apps/zstudio-ui`):**
  - Added **`Grab`** (raw drag-delta translation with automatic X-symmetry `(-dx, dy, dz)` and zero-delta pointer-down capture), **`Pinch`** (tangent-plane ridge sharpening), and **`ClayStrips`** (flat-topped sculptural plateau buildup) with zero JSON override schema change, presented in a flush 2-row 7-brush Inspector grid (`Inflate | Flatten | Smooth | Crease` + `Grab | Pinch | Clay`).
- **Non-Destructive CAD Modifiers (`pkg/zcad/src/ops.blood`, `pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`, `apps/zstudio-mcp`):**
  - Added 4 non-destructive CAD Modifier IR overrides (`solid(<name>).{smooth_angle, taubin_iters, taper, twist}`) persisted in `.zs.overrides.json`, applied across UI, CLI, and MCP exports (`taper`/`twist` -> transforms -> `sculpt_strokes` -> `taubin_iters` -> `smooth_angle` -> PBR/bake/paint).
  - Added collapsible `CAD Modifiers` Inspector card (`Smooth °`, `Taubin`, `Taper`, `Twist °`, `Reset` in 1 undo step) and updated MCP `eval` override hints (total schema stays `<= 4,400` chars).

### 🔧 Measured Performance Improvements (`v0.8.0` → `v0.9.0`)

- **Zero-Realloc Vulkan Buffer & Bind-Group Retention (`apps/zstudio-ui/src/gpu_shim.c`):**
  - Eliminated unconditional `pt_bg_valid` / `geo_bg_v2_valid` / `geo_ext_bg_v2_valid` bind-group invalidation on in-place `queueWriteBuffer` updates when buffer capacity fits, plus added strided env-hash caching (`cached_env_hash` / `pt_cached_env_hash`) to skip redundant HDRI uploads (`0` C11 warnings under `-Wall -Wextra -Werror` in Vulkan & CI stub modes).

| Benchmark (`zstudio bench --json`) | `16-Core CPU` | `v0.8.0` Vulkan GPU | `v0.9.0` Vulkan GPU | Speedup / Gain |
|---|---:|---:|---:|---:|
| **`world.zs` 4f Path-Traced Volumetric MP4 (`1280×720`, 8 spp)** | `36,914.9 ms` render | `9,305.7 ms` render | **`8,201.2 ms` render (`8,457.0 ms` total)** | **`4.50×` faster vs CPU (`-12.8%` vs `v0.8.0`)** |
| **`cyber.zs` 4f Path-Traced ZSL + Glass MP4 (`1280×720`, 8 spp)** | `14,747.2 ms` render | — | **`4,862.9 ms` render (`5,035.8 ms` total)** | **`3.03×` faster render (`2.96×` end-to-end)** |
| **`forge.zs` 12f Shaded UV-PBR MP4** | `2,943.0 ms` render | `2,358.6 ms` render | **`2,564.8 ms` render (`3,262.5 ms` total)** | **`1.15×` faster render** vs CPU on same run |
| **`sculpt.zs` Studio UI Cold Render (`31.3k` tris, `VK`)** | — | `188.4 ms` | **`173.5 ms`** | Fast cold Vulkan pack + retained bind groups |

### 🐛 Bug Fixes

- Centered `zcad.deform(.Twist)` around bounding-box center `(bc.x, bc.y, bc.z)` across all 3 axes (matching `.Taper` and `.Bend`) so off-origin solids twist cleanly in place without swinging around world origin.
- Added live hardware Vulkan tests verifying consecutive orbit angles (`orbit_yaw += 4°`) trigger Temporal SVGF reprojection (`pt_last_temporal_reproj`), live `refit_pt_scene_for_gpu` across deformations, and multi-frame `CliGpuCache` hits + refits.
- Expanded the pure-Blood automated test suite from `453` to **`465 / 465` passing tests** (`+12` tests covering BVH refit & SAH drift, 7-brush Sculpt v2, off-origin `.Twist`, CAD modifier IR/UI/CLI/MCP parity, `CliGpuCache`, and live Vulkan Temporal SVGF orbit + BVH refit).

---

## [0.8.0] — 2026-12-31

**`VK-PT` v3 (GPU UV PBR Texture Arrays, Analytic Triangle Tangents & Zero-Race Temporal SVGF Reprojection), CLI `--gpu` Multi-Frame `.Stage3D` Video Acceleration, Interactive 3D Sculpt Brush (`Shift+S`) & Non-Destructive `sculpt_strokes` IR** — Cycle 8 studio milestone (`453/453` passing tests, `0` warnings, `0` new lint advice, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **`VK-PT` v3 GPU UV PBR Texture Arrays & Analytic Triangle Tangents (`pkg/zstudio/gpu/src/{pt_wgsl,pipeline}.blood`, `apps/zstudio-ui/src/gpu_shim.c`):**
  - Expanded `PtTri` to `112B` (`7 × vec4<f32>` storing all 6 exact f32 UVs + `has_uv`), packed `pbr_layer` into `PtMat.extra.w`, and bound `@binding(10..13)` (`pbr_{albedo,normal,orm,emissive}_arr: texture_2d_array<f32>`) inside `PATHTRACE_COMPUTE_WGSL` via `zstudio_gpu_pathtrace_3d_pbr` — staying strictly at `8/8` WebGPU storage buffers with `0` C11 warnings in both Vulkan and CI stub modes.
  - Added exact analytic triangle tangent-frame normal mapping (`(e1, e2, duv1, duv2)`, zero `dpdx`/`dpdy`), fast 1-tap `sample_pt_pbr_nearest` + gated emissive loads on indirect bounces, and grazing-angle SVGF slope depth scaling (`1 / max(|dot(rd, n0)|, 0.06)`) so UV-PBR + 3D-painted scenes (`forge.zs`, MaterialCraft PBR cards) path-trace natively on hardware Vulkan (`1.56×` faster than 16-core CPU; `4.98 s` @ 32 spp 1280×720).
- **Zero-Race Temporal SVGF Reprojection & Interactive Vulkan Orbiting (`pkg/zstudio/gpu/src/pt_wgsl.blood`, `apps/zstudio-ui`):**
  - Expanded `PtUniforms` to `256B` (`build_pt_uniform_bytes_temporal`, `compute_pt_view_proj_f32`) and `denoise_buf` to `3 × n_pix × vec4<f32>` so `cs_denoise_p2` writes `prev_hdr` (`[0..n_pix)`) and `prev_gbuf` (`[2*n_pix..3*n_pix)`, perpendicular view-Z + normal) with zero data race and `pt_history_valid` masking in `gpu_shim.c`.
  - Unlocked live hardware Vulkan `VK-PT` v3 during active camera orbit drags (`1` spp + EMA temporal reprojection at preview res instead of dropping back to CPU).
- **CLI `--gpu` Multi-Frame `.Stage3D` Video Acceleration (`pkg/zstudio/ir/src/eval.blood`, `apps/zstudio-cli`):**
  - Added zero-capability `pub service GpuStage3D` (`GpuStage3D.CpuOnly` default) in `pkg/zstudio/ir` and `CliGpuStage3D` in `apps/zstudio-cli` so `zstudio eval --gpu`, `render --gpu`, and `bench --gpu` accelerate `.Stage3D` layers across all frames of multi-frame `.mp4` compositions with warm Vulkan pipelines — rendering a 4-frame path-traced volumetric god-rays MP4 (`world.zs`, `1280×720`, 8 spp, H.264+FLAC) **`3.97×` faster (`9.31 s` vs `36.91 s` CPU)** and a 12-frame Shaded UV-PBR MP4 (`forge.zs`) **`1.13×` faster** (`2.36 s` vs `2.66 s` CPU).
- **Interactive 3D Sculpt Brush (`Shift+S`) & Non-Destructive `sculpt_strokes` IR (`pkg/zcad/src/sculpt.blood`, `pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`):**
  - Added pure-Blood `zcad.sculpt_brush` and `apply_sculpt_strokes` supporting 4 manifold-preserving brushes (**Inflate**, **Flatten**, **Smooth** local Taubin relaxation, **Crease**) + **Symmetry X**, strictly preserving watertightness, genus, UVs, and materials while clearing stale analytic provenance.
  - Added `solid(<name>).sculpt_strokes` `.zs.overrides.json` persistence, `GizmoMode.Sculpt` (`Shift+S`, moving `.Scale` cleanly to `Shift+X`), `--gizmo sculpt`, custom `StudioIcon.Sculpt3D`, live Vulkan surface raycasting with single-undo drag coalescing, amber brush reticle, and promoted `3D Sculpt Brush` Inspector card right at the top of the solid Inspector.

### 🔧 Measured Performance Improvements (`v0.7.0` → `v0.8.0`)

- **Pure-CPU Fast Paths (`pkg/zcad/src/{env,ops}.blood`, `pkg/zstudio/gpu/src/{pipeline,pt_wgsl}.blood`, `pkg/zstudio/ir/src/eval.blood`):**
  - Added `sample_preset_env_base` to skip redundant 5-mip spherical GGX PMREM + irradiance convolution during GPU env packing, cutting `sculpt.zs` (`31.3k` tris) cold Vulkan UI render from `422.1 ms` down to **`188.4 ms`** (**`2.24×` faster**).
  - Replaced jagged `Vec<Vec<u64>>` smooth-normal / Taubin adjacency with flat 2-allocation CSR, pre-allocated GPU packing buffers, added `resolve_effective_comp_visual` + `SequenceFrameCache` base `Stage3D` scene caching (eliminating per-frame audio/PBR clones), and added strided PBR hashing + `doc_gpu_stage3d_eligible` so 2D/CPU-fallback comps incur zero Vulkan init overhead.

| Benchmark (`zstudio bench --json`) | `16-Core CPU` | `Vulkan GPU (--gpu / VK-PT v3)` | Speedup / Improvement |
|---|---:|---:|---:|
| **`world.zs` 4-Frame Path-Traced MP4 (`1280×720`, 8 spp, H.264+FLAC)** | `36,914.9 ms` render (`37,236.6 ms` total) | **`9,305.7 ms` render (`9,696.6 ms` total)** | **`3.97×` faster render (`3.84×` end-to-end)** |
| **`forge.zs` UV-PBR + 3D Paint Path Trace (16 spp)** | `7,105.9 ms` render | **`4,567.9 ms` render** | **`1.56×` faster** (`4.98 s` @ 32 spp 1280×720, zero TDR) |
| **`forge.zs` 12-Frame Shaded UV-PBR MP4** | `2,660.2 ms` render (`3,297.1 ms` total) | **`2,358.6 ms` render (`3,006.6 ms` total)** | **`1.13×` faster** via `vulkan_stage3d` |
| **`watch.zs` Sapphire Crystal + 16T/10T Gears (16 spp)** | `4,380.3 ms` render | **`1,790.9 ms` render** | **`2.45×` faster** |
| **`world.zs` Volumetric God Rays (16 spp)** | `7,507.5 ms` render | **`3,160.3 ms` render** | **`2.38×` faster** |
| **`sculpt.zs` Studio UI Cold Render (`31.3k` tris, `VK`)** | — | **`188.4 ms`** | **`2.24×` faster** vs pre-CSR/base-env (`422.1 ms`) |

### 🐛 Bug Fixes

- Fixed CLI (`select_scene_for_export` + direct 3D renders) and MCP (`select_scene_for_export`) skipping `zstudio.ir.resolve_effective_scene(doc)` so non-destructive `sculpt_strokes`, `paint_strokes`, and `pbr_mat` overrides propagate identically across UI, CLI render/export, and MCP STL/GLB/STEP exports.
- Fixed AMDGPU 2.0s compute submit watchdog on UV-PBR `forge.zs` path tracing via TDR-safe `<= 4`-spp PBR batch caps and 1-tap indirect PBR sampling; skipped unnecessary Vulkan device initialization on 2D-only / CPU-fallback Shaded comps (`launch.zs`, `master_studio.zs`).
- Isolated `cli pathtrace` test from leftover workspace `.zstudio/tx.journal` files via temp `--journal`.
- Expanded the pure-Blood automated test suite from `439` to **`453 / 453` passing tests** (`+14` tests covering `zcad` 4-brush sculpting + Symmetry X + `sample_preset_env_base`, `PtTri` 112B UV + `PtMat.extra.w` PBR + 256B temporal uniforms, `sculpt_strokes` IR overrides & `GpuStage3D`, Studio UI `GizmoMode.Sculpt` drag/undo/hotkeys & Temporal SVGF state, and CLI/MCP sculpt export parity).

---

## [0.7.0] — 2026-12-31

**`VK-PT` v2 (3-Pass AOV SVGF, Emissive Triangle CDF NEE, Equi-Angular Volumetric God Rays & Compute ZSL-to-WGSL), CLI `--gpu` Vulkan Acceleration, Parallel DSL/Synth/PBR/Bake/World Evaluation, MaterialCraft PBR Inspector & Low-Latency Audio Scrubbing** — Cycle 7 studio milestone (`439/439` passing tests, `0` warnings, `0` new lint advice, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **`VK-PT` v2 Hardware Vulkan Compute Path Tracer (`pkg/zstudio/gpu/src/{pt_wgsl,zsl_wgsl}.blood`, `apps/zstudio-ui/src/{gpu_shim.c,gpu_vk.blood,controller.blood}`):**
  - **3-Pass AOV-Guided GPU À-Trous SVGF Denoiser (`cs_denoise` -> `cs_denoise_p1` -> `cs_denoise_p2`):** Packed G-buffer AOVs (`b8: gbuf_aov` normal/depth/albedo/luma² + `b9: denoise_buf`) within WebGPU's 8-storage-buffer-per-stage limit, with chain-rule log-domain variance scaling (`sqrt(var) / (1 + lum)`) and through-glass primary-opaque AOV capture so refracted mechanical watch gears and hands stay razor-sharp behind sapphire crystal.
  - **Zero-Extra-Buffer GPU Emissive Triangle CDF NEE + `O(1)` Bidirectional MIS:** Packed power-weighted emissive mesh triangles (`kind == 4u`) into the existing `lights` buffer with reverse lookup stamped into `tri.e2_flags.w >> 1u`, eliminating neon/area emitter fireflies with zero additional storage bindings.
  - **Kulla–Fajardo Equi-Angular Volumetric God Rays & CPU-Parity Lighting:** Extended `192B` `PtUniforms` (`build_pt_uniform_bytes_ext`) with volumetric/distance fog parameters, analytical ray-cone spotlight interval clamping (`pt_spot_cone_interval`), smoothstep spotlight penumbra, and `light_distance_atten_pt` matching CPU `zcad` — streaming twin cyan + golden-amber god rays live on Vulkan (`2.58×` faster than 16-core CPU) with adaptive per-submit batch caps preventing AMDGPU 2.0s TDR timeouts.
  - **Compute-Safe Live ZSL-to-WGSL (`build_scene_pt_wgsl`):** Shared `push_scene_zsl_wgsl` compiles all 19 procedural `ZslNodeKind` variants directly into `PATHTRACE_COMPUTE_WGSL` so procedural ZSL shaders (e.g. `cyber.zs`) path-trace natively on Vulkan (`1.54×` faster than 16-core CPU).
- **CLI `--gpu` Hardware Vulkan Acceleration & MCP Parallel DSL (`apps/zstudio-cli`, `apps/zstudio-mcp`):**
  - Added `--gpu` flag to `zstudio render`, `zstudio eval`, and `zstudio bench [--view] [--part] [--json]` via CI-safe `__has_include(<webgpu/webgpu.h>)` Vulkan FFI (`gpu_shim_wrap.c` + `CliGpu.Vulkan` / `CliGpu.CpuOnly`) with automatic 16-core CPU fallback on headless CI hosts.
  - Wired `TexOps.Parallel` into `zstudio-mcp` so AI agent tool calls run multi-core PBR, UV unwrapping, baking, and terrain evaluation.
- **Studio UI: MaterialCraft PBR Inspector & Low-Latency PulseAudio Timeline Scrubbing (`pkg/zstudio/ir/src/overrides.blood`, `apps/zstudio-ui`):**
  - Added 7 non-destructive `solid(<name>).pbr_*` MaterialCraft IR overrides with auto UV atlas unwrapping and `height_blend_pbr`, surfaced as a 2×4 `MaterialCraft PBR` preset card (`Brushed Metal`, `Carbon`, `Wood`, `Marble`, `Brick`, `Concrete`, `Fabric`, `Scratched`) with live Scale, Seed, Blend, Contrast, and Clear controls.
  - Added low-latency PulseAudio timeline grain scrubbing (`pa_buffer_attr` + `pa_simple_flush` in `audio_shim.c`, `extract_audio_scrub_grain` in `audio_out.blood`) with a clickable cyan `"Scrub"` pill and single-line `f 1/72 · 0.00s` transport dock layout.

### 🔧 Measured Performance Improvements (`v0.6.0` → `v0.7.0`)

- **Multi-Core Parallel DSL, Polyphonic Synth & Geometry (`pkg/zmedia/src/music.blood`, `pkg/zcad/src/{pbr_graph,smart_mat,bake,atlas,world}.blood`, `pkg/zstudio/dsl/src/eval_dsl.blood`):**
  - Bit-exact `render_poly_notes_parallel` + batched multi-track `render_poly_tracks_parallel`, 6 parallel PBR texture generators (`pbr_graph`/`smart_mat`), single-pass smooth-normal sharing + finer row chunking in `bake_mesh_maps_parallel`, `unwrap_atlas_parallel`, `terrain_parallel`, `TexOps.shatter_voronoi`, and double deep-clone elimination in `paint3d` via `std.mem.replace`.

| Benchmark (`zstudio bench --json`) | `16-Core CPU` | `Vulkan GPU (--gpu / VK-PT)` | Speedup / Improvement |
|---|---:|---:|---:|
| **`world.zs` (Volumetric God Rays + Shatter + Terrain, 16 spp)** | `7,507.5 ms` | **`2,909.4 ms`** | **`2.58×` faster** (`5.77 s` @ 32 spp 1280×720, 0 TDR) |
| **`watch.zs` (Sapphire Crystal + 16T/10T Gears, 16 spp)** | `4,380.3 ms` | **`1,703.0 ms`** | **`2.57×` faster** (`3.32 s` @ 32 spp 1280×720) |
| **`cyber.zs` (22-Node Voronoi ZSL + Glass Torus, 16 spp)** | `3,827.0 ms` | **`2,493.1 ms`** | **`1.54×` faster** (live ZSL in Vulkan compute PT) |
| **`restir16.zs` (16 Colored Lights + Emissive Bar, 32 spp)** | — | **`2.30 s`** | Clean SVGF + Emissive CDF NEE + MIS |
| **`master_studio.zs` (Full DSL + 1080p Shaded Render)** | **`594.7 ms`** (`229.6 ms` DSL / `356.6 ms` render) | — | **`1.71×` faster DSL** vs `v0.6.0` (`392.1 ms`), **`2.89×`** vs `v0.3.1` |

### 🐛 Bug Fixes

- Fixed AMDGPU Linux 2.0s kernel TDR watchdog cancellation on heavy volumetric compute submissions via stochastic single-light equi-angular marching (`steps = 4..6`), analytical spotlight cone interval clamping, and adaptive `max_batch` caps (`1` / `2` / `8` / `16` spp) in both CLI and Studio UI.
- Fixed Vulkan path-tracer spotlight/point/rect-area distance attenuation (`1 / (1 + (d / ref_d)^2)`) and smoothstep cone penumbra to match CPU `zcad` physical intensities across scenes of any scale.
- Skipped intermediate 3-pass SVGF denoises during headless multi-batch GPU accumulation in `zstudio-ui` (`controller.blood`) and reserved dynamic audio/shuttle width in `draw_transport_dock` so `f 1/72 · 0.00s` never wraps next to the `"Scrub"` pill.
- Expanded the pure-Blood automated test suite from `427` to **`439 / 439` passing tests** (`+12` tests covering `VK-PT` v2 192B uniforms/emissive CDF/SVGF/ZSL compute, parallel polyphonic synth & PBR/bake/atlas/terrain bit-parity, MaterialCraft IR overrides, audio scrub grain extraction, and CLI `--gpu` dispatch).

---

## [0.6.0] — 2026-12-31

**Hardware Vulkan Compute SAH-BVH Path Tracer + GPU HDR Denoiser, Live ZSL-to-WGSL Compiler, Vulkan Shadow Maps & UV PBR Texture Arrays, Interactive Piano-Roll Drag/Resize & Node-Graph Live Wiring, and 10× Studio Speedups** — Cycle 6 studio milestone (`427/427` passing tests, `0` lint warnings, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Hardware Vulkan WebGPU Compute SAH-BVH Path Tracer + GPU HDR Bilateral Denoiser (`pkg/zstudio/gpu/src/pt_wgsl.blood`, `apps/zstudio-ui/src/{gpu_shim.c,gpu_vk.blood,controller.blood}`):**
  - Added `PATHTRACE_COMPUTE_WGSL` (`@compute @workgroup_size(8, 8, 1)`) with 32-byte `vec4`-packed `BvhNode`s, 64-deep iterative SAH-BVH traversal, Owen-hash QMC sampling, Tokuyoshi–Eto Bounded VNDF GGX + Kulla–Conty multi-scattering, stochastic refractive glass (Snell + Schlick Fresnel + Beer–Lambert + shadow-ray glass transmission), `O(1)` multi-light RIS, progressive HDR accumulation (`accum_buf`), and a zero-extra-buffer 2nd compute pass (`cs_denoise`: 7×7 log-HDR edge-preserving bilateral filter → AgX/ACES → IEC sRGB).
  - Renders `1280×720` 64-spp 16-light + emissive scenes in **`2,935.8 ms`** on Vulkan GPU vs `18,804.8 ms` on 16-core CPU (**`6.41×` faster**), and refracts cleanly through mechanical sapphire watch crystals (`watch.zs`) to reveal internal gears, hands, and ruby jewels.
- **Live 3-Pass Hardware Vulkan PBR: 1024×1024 Shadow Maps, Multi-Material ZSL-to-WGSL Compiler & UV PBR `texture_2d_array` (`pkg/zstudio/gpu/src/{zsl_wgsl.blood,pipeline.blood}`, `apps/zstudio-ui`):**
  - Added `build_scene_mesh_wgsl` compiling all 19 `ZslNodeKind` variants into multi-material WGSL `eval_scene_zsl(...)` with channel mask preservation, sRGB-to-linear ZSL color decode, 9-tap Vogel-disk PCF shadow sampling from a dedicated `1024×1024` `Depth32Float` shadow pass, and screen-space cotangent UV PBR `texture_2d_array<f32>` normal/albedo/ORM/emissive sampling.
  - Fixed per-face-corner `fuv_a/fuv_b/fuv_c` UV packing in `pack_scene_for_gpu` so UV-unwrapped MaterialCraft/TextureCraft solids (`forge.zs`) and procedural ZSL shader scenes (`zsl_vk_demo.zs`) render natively on live hardware Vulkan (`153–188 ms` cold start) with cached GPU mesh/PBR/WGSL/env buffers across orbits.
- **Interactive Studio UI Upgrades (`apps/zstudio-ui/src/{state,controller,view,ui_tests}.blood`):**
  - **Live `VK` / `VK-PT` / `CPU` Telemetry & Top-Bar Toggle Chip:** Clickable cyan/zinc `VK` / `CPU` chip in the view switcher plus live backend indicator in the viewport HUD.
  - **Interactive Piano-Roll Drag/Resize, Key Audition & Quantize:** Click-drag note bodies to transpose pitch & shift beat position (undo-coalesced), drag the right 7pt edge to resize note duration, click empty grid to insert & drag-size, right-click to delete, click any piano key in the left gutter to audition that pitch immediately, and cycle `1/4` / `1/8` / `1/2` grid quantization.
  - **Interactive Visual ZSL Node-Graph Live Port Wiring, PBR-Out Routing, Solid Switcher & Node Delete:** Drag cubic-Bézier wires directly from output sockets to downstream input sockets or `PBR Out` slots, click the solid badge to cycle scene solids, toggle `Col | Rgh | Met | Emi | Bmp` PBR-out routing pills in the inspector, and delete nodes (`Del`) with clean DAG index remapping and undo.

### 🔧 Measured Performance Improvements (`v0.3.1` → `v0.5.0` → `v0.6.0`)

- **Pure-CPU SOTA Optimizations (`pkg/zcad/src/{bvh,raster3d}.blood`, `pkg/zvector/src/raster.blood`, `pkg/zmedia/src/h264.blood`):**
  - Branch-lean `has_overflow` SAH-BVH traversal + single-load `BvhNode` + SAH leaf-cost termination; 16-entry `f32` rotation LUT + 4-tap shadow early-exit + bit-exact `f32` SSAO & parallel macro DOF + hoisted materials in `raster3d`; CSR Y-bucketed scanline edges + tight X-span clearing + zero-division solid-normal fast path + 256-entry gradient LUT + parallel `active_alpha_bbox`/`.DropShadow`/`.ColorMatrix`/`.ClipMask` in `zvector`; hoisted quantizer offset + early-skip intra SAD + separable 6-tap half-pel P-MC + integer `sad_limit` + `O(1)` `ue_bits` LUT in `h264`.

| Benchmark (`examples/all-features-demo/` & 16-Light PT) | `v0.3.1` | `v0.5.0` | `v0.6.0` | Gain |
|---|---:|---:|---:|---:|
| **2D Poster (`poster_2d.zs`, 1080p PNG)** | `1,293.1 ms` | `152.5 ms` | **`129.1 ms`** | **`10.02×` faster (`-90.0%`)** |
| **3D+2D Studio Shaded (`master_studio.zs`, 1080p PNG)** | `5,848.0 ms` | `830.7 ms` | **`684.2 ms`** | **`8.55×` faster (`-88.3%`)** |
| **12-Frame Studio Video (`master_studio.zs`, H.264+FLAC MP4)** | `32,815.3 ms` | `3,787.3 ms` | **`3,522.2 ms`** | **`9.32×` faster (`-89.3%`)** |
| **Volumetric 16-spp CPU Path Trace (`master_studio.zs`, 1080p)** | `30,234.4 ms` | `6,545.9 ms` | **`5,575.6 ms`** | **`5.42×` faster (`-81.6%`)** |
| **Polyphonic Music + STFT Master + FLAC (byte-exact `803,527 B`)** | `1,567.0 ms` | `558.6 ms` | **`395.0 ms`** | **`3.97×` faster (`-74.8%`)** |
| **16-Light + Emissive PT (`1280×720` 64 spp: `VK-PT` vs 16-Core CPU)** | — | `18,804.8 ms` | **`2,935.8 ms`** | **`6.41×` faster on Vulkan GPU** |

### 🐛 Bug Fixes

- Unified scalar and parallel `compute_ssao` / `apply_macro_dof` on the exact same `f32` `IGN_COS16`/`IGN_SIN16` LUT for strict bit-exact scalar-vs-parallel parity (`0` diff).
- Fixed `--screenshot --mode pathtrace --samples <N>` stopping at interactive batch size (`4` spp) by running all `pt_target_spp` in clean 16-spp Vulkan batches, and invalidated stale CPU MRT pick buffers on Vulkan frames.
- Expanded the pure-Blood test suite from `415` to **`427 / 427` passing tests** (`+12` tests covering live Vulkan 3-pass ZSL/Shadow/UV-PBR, live Vulkan Compute SAH-BVH Path Tracing + GPU denoising, Piano-Roll drag/resize/audition, Node-Graph live wiring/delete, BVH brute-force parity, `zvector` scalar/parallel parity, and H.264 LUT/half-pel round-trip).

---

## [0.5.0] — 2026-12-31

**Live Hardware Vulkan 3D PBR Viewport, ReSTIR-DI + Emissive NEE Path Tracing, Visual ZSL Shader Node Graph, Multi-Track Piano-Roll MIDI Composer & 16-Core Parallel Audio Mastering/FLAC** — Cycle 5 studio milestone (`415/415` passing tests, `0` lint warnings, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features

- **Live Hardware Vulkan `wgpu-native v29` 3D PBR Viewport (`apps/zstudio-ui/src/{gpu_shim.c,gpu_vk.blood}`, `pkg/zstudio/gpu/src/pipeline.blood`):**
  - Added an offscreen Vulkan 3D PBR renderer over `wgpu-native v29` (loaded dynamically via `dlsym` / `dlopen("libwgpu_native.so")` with automatic CPU fallback) executing Pass 1 `MESH_PHYSICAL_PMREM_WGSL` into `RGBA16Float` with a hardware `Depth32Float` Z-buffer and Pass 2 `BLOOM_AGX_POST_WGSL` into `RGBA8Unorm` with 256-byte-aligned readback and `mesh_hash` GPU vertex/index caching.
  - Added `Shift+V` live GPU/CPU viewport toggling and `--gpu` / `--cpu` CLI flags in `zstudio-ui`, seamlessly falling back to CPU `zcad` when solids use refractive transmission, procedural ZSL shaders, or custom UV textures.
- **Bitterli et al. (SIGGRAPH 2020) ReSTIR-DI & Power-Weighted Emissive Triangle CDF NEE (`pkg/zcad/src/pathtrace.blood`):**
  - Added 32-byte `PtReservoir` Weighted Reservoir Sampling (`pt_reservoir_empty/update/finalize/merge_unbiased`), power-weighted light CDF importance sampling, `O(1)` shadow-ray multi-light RIS (`M = min(n_lights, 8)` for scenes with `>= 4` lights), and parallel unbiased spatial neighbor reuse (`pt_restir_spatial_reuse_parallel`) — rendering a 16-light + emissive-mesh scene at 16 spp + SVGF in **`2.38 s`**.
  - Added `PtEmissiveTable` power-weighted emissive mesh triangle CDF sampling with Owen-Sobol QMC next-event estimation and Power Heuristic MIS against BSDF bounces, improving raw path-trace noise Laplacian (`6.660 → 6.553`).
- **Interactive Visual ZSL Shader Node-Graph Editor (`Shift+N` / `--nodes`, `apps/zstudio-ui` & `pkg/zstudio/ir`):**
  - Full visual DAG editor for procedural 3D ZSL shaders (works on both 1-frame CAD solids and animated comps) with architectural grid, typed cubic-Bézier wire noodles, circular port sockets, native hardware-AA rounded node cards with automatic sub-column wrapping for 20+ node graphs, draggable node layout, `+ Noise / + Worley / + Checker / + Ramp / + Fresnel / + Mix` node insertion, 4 curated PBR presets (`Marble`, `Metal`, `Plasma`, `Carbon`), live Param A/B/C sliders, automatic selection of the first shaded solid on open, and non-destructive `solid(<name>).shader` override persistence with full undo/redo.
- **Interactive Multi-Track Piano-Roll MIDI & Score Composer (`Shift+K` / `--piano`, `apps/zstudio-ui`, `pkg/zstudio/ir`, `pkg/zstudio/dsl`):**
  - Full DAW-grade multi-track Piano Roll spanning 3 octaves (`C3..C6`) with `-Oct`/`+Oct` shift, dimmed multi-track ghost notes for harmonic context, velocity-shaded active note bars, live red playhead synced to the timeline, track selector pills, 7 synth patch selector chips (`Sub / Saw / EPiano / Pad / Pluck / Bell / 808`), click-to-add/select quantized MIDI editing, `Del`, live `Audition` synthesis, standard SMF `Export .mid`, and non-destructive `comp(<c>).audio(<t>).{notes,patch}` IR overrides with automatic re-synthesis.

### 🔧 Performance & Parallel Audio DSP (`pkg/zmedia`, `pkg/zstudio/ir`, `apps/zstudio-cli`)

- **16-Core Parallel Audio Mastering DSP, BS.1770-4 True-Peak & Frame-Parallel FLAC:**
  - Parallelized mastering EQ3, de-esser, spectral denoise, stereo reverb, soft limiter, LUFS normalization, chunk-parallel 48-tap BS.1770-4 True-Peak + O(N) prefix-sum loudness measurement (`measure_loudness_parallel`), and frame-parallel FLAC encoding (`encode_flac_parallel` / `encode_flac_frames_for_mp4_parallel`).
  - **`audio_flac` (3s 4-track polyphonic synth + STFT master + FLAC):** cut from `846.5 ms` (`v0.4.0`) / `1,567.0 ms` (`v0.3.1`) down to **`558.6 ms`** (**`2.81×` faster / `-64.4%` vs `v0.3.1`**, byte-exact `803,527 B`).
  - **`master_mp4_12f` (12-frame H.264 + FLAC MP4):** cut further from `3,975.3 ms` down to **`3,787.3 ms`** (**`8.66×` faster / `-88.5%` vs `v0.3.1`**).
- Expanded the pure-Blood test suite from `407` to **`415 / 415` passing tests** (`+8` new tests covering live Vulkan offscreen 3D rendering, ReSTIR-DI WRS/spatial reuse, Emissive CDF NEE, parallel audio mastering/FLAC bit-parity, IR shader/note overrides, Visual ZSL Node Graph, and Piano-Roll MIDI editing + `.mid` export).

### 🐛 Bug Fixes

- Eliminated `ui.canvas.Ctx` `128`-triangle cap truncation in both the ZSL Node-Graph and Piano-Roll drawers by moving grids/wires/ports to zero-triangle canvas strokes, rendering node cards as native hardware-AA UI boxes, and splitting Piano Roll background (`64 <= 128` tris) and note/ghost layers.
- Fixed bottom `C3` octave label clipping in the Piano Roll keyboard gutter and dense column-0 stacking on complex 20+ node procedural shaders (e.g., `examples/cyber-shader-studio/cyber.zs`).

---

## [0.4.0] — 2026-12-31

**SOTA Rendering, Geometry, Codec, Audio & 1.85×–8.48× Studio-Wide Performance Leap** — 4 measured research-and-benchmark cycles grounding every subsystem of ZStudio in SIGGRAPH, JCGT, EGSR, HPG, and IEEE algorithms (`407/407` passing tests, `0` warnings, `0` external runtime binaries, `caps: []` across all 9 `pkg/` libraries).

### ✨ New Features & Research-Backed SOTA Algorithms

- **Next-Gen Path Tracing & Denoising (`pkg/zcad/src/{pathtrace,bvh,material}.blood`):**
  - **Burley (2020 JCGT) Practical Hash-Based Owen-Scrambled Sobol QMC** (`lk_hash` + `sobol_owen_1d/2d`) paired with **Blender Cycles-style Welford Variance Adaptive Sampling** (`pix_spp`, `pix_luma_mean`, `pix_luma_m2`, `pix_converged`).
  - **Tokuyoshi & Eto (2023/2024) Bounded VNDF GGX Sampling** (`pt_sample_ggx_bounded_vndf`, `pt_pdf_ggx_bounded_vndf`), cutting grazing/rough reflection rejections from `~40.9%` down to `~2.8%` with unbiased MIS.
  - **Kulla & Conty (SIGGRAPH 2017) / Turquin (2019 JCGT) Multi-Scattering GGX** (`9×9` exact Smith-GGX directional albedo LUT passing the White Furnace Test on rough metals).
  - **Kulla & Fajardo (EGSR 2012) Equi-Angular Volumetric Importance Sampling** with analytical spotlight cone culling, stratified multi-light stepping (eliminating stochastic color speckle), and **Haines & Greenberg (1986) Last-Occluder Shadow Caching** (`pt_intersect_shadow_bvh_occ`, bit-exact).
  - **Schied et al. (HPG 2017) SVGF Variance-Guided À-Trous Wavelet Denoiser**: uses per-pixel Welford luminance variance, a parallel 3×3 Gaussian variance pre-filter, variance-scaled luminance edge-stopping, and per-pass variance propagation — delivering visibly sharper copper/metal speculars and crisp shadow edges alongside smooth volumetric haze.
- **SOTA 3D Geometry, UV Parameterization, Baking & Rasterization (`pkg/zcad/src/{atlas,bake,ops,csg,world,raster3d,pbr_graph,smart_mat}.blood`):**
  - **Lévy et al. (SIGGRAPH 2002) LSCM Conformal UV Parameterization** (with flip/distortion verification & early convergence), **Meyer et al. (2003) Discrete Cotangent Laplace-Beltrami Mean Curvature**, and **Taubin (SIGGRAPH 1995) `λ|μ` Volume-Preserving Mesh Smoothing** (`smooth_mesh` / `taubin_smooth` exposed in `.zs` DSL).
  - **Pineda (SIGGRAPH 1988) Incremental Edge-Function Rasterization**, **front-to-back early-Z depth sorting**, **parallel row-band shadow map rasterization**, **Jimenez et al. (2016) Multi-Bounce AO**, **Lagarde & de Rousiers Horizon Specular Occlusion**, and parallel 5-tap Dual-Kawase bloom & glass mip pyramids.
  - **Single-Pass Multi-Source BFS UV Dilation (`UvDilationMap`)**, distance-only thickness rays, **3D Spatial-Grid Hash CSG `resolve_tjunctions`** (`O(E·V) → O(E)`), zero-clone `build_face_adjacency`, and **`shatter_voronoi_parallel`**.
- **SOTA Real-Time Vulkan WGSL Shaders (`pkg/zstudio/gpu/src/shaders.blood`):**
  - Upgraded `MESH_PHYSICAL_PMREM_WGSL`, `GTAO_POST_WGSL`, and `BLOOM_AGX_POST_WGSL` (100% ABI-compatible) with **Tokuyoshi & Kaplanyan (2021) Specular AA** (`dpdx`/`dpdy`), **Kulla-Conty / Fdez-Agüera Multi-Scattering GGX + Heitz Height-Correlated Smith-GGX**, full multi-layer IBL (clearcoat, iridescence, sheen, horizon occlusion, McAuley anisotropic bent reflection, spherical Fibonacci PMREM), exact **Jimenez (2016) Horizon-Based GTAO + Multi-Bounce AO**, exact IEC 61966-2-1 sRGB OETF, **Karis 13-tap firefly-free bloom**, **AgX Punchy / ACES** look selection, and triangular Bayer dithering.
- **2D Vector, PhotoCraft Retouching & Fast Codecs (`pkg/zvector`, `pkg/zfont`, `pkg/zmedia`):**
  - **Wang's Formula (1984)** analytical adaptive Bézier flattening (`zfont` + `zvector`), **4-level Multigrid V-Cycle Linear-Light Poisson Blending**, **3-level Coarse-to-Fine Pyramid PatchMatch**, **$O(1)$ 3-pass Wells/Kovesi Sliding-Window Box Blur** (`sigma >= 4.0`), tight alpha-ROI + parallel `BevelEmboss` / `InnerShadow` / `OuterGlow` / `InnerGlow` / `apply_smart_sharpen_parallel`, 4×4 coarse MLS puppet warp grid, and tight vertical-band sparse 2D coverage + zero-coverage direct axis-aligned rect fill.
  - **x264-Style Hexagon + Small Diamond + 6-Tap Wiener Half-Pel Motion Estimation** with QP-adaptive `λ(QP)` RDO + **16-core parallel single-GOP P-frame ME & RGBA→BT.709 YUV420** (`encode_h264_gop_parallel`).
  - **Välimäki & Huovilainen (IEEE SPM 2007) 2nd-Order PolyBLEP Anti-Aliased Oscillators**, **Zavalishin TPT Zero-Delay-Feedback 12 dB/oct State-Variable Filter** (with block-rate coefficient updates & multiplicative exponential envelope recurrences), and **ITU-R BS.1770-4 Annex 2 Exact 48-Tap 4× Polyphase True-Peak FIR**.
  - **Parallel Fast PNG Encoder (`encode_png_parallel`)** with peeled-edge Sub/Paeth row filtering and level-1 fast deflate (`104 ms → 9.8 ms` for 1080p PNG).
- **Native Per-Stage Profiler & Zero-Cap Parallel DSL (`apps/zstudio-cli`, `pkg/zstudio/dsl`, `pkg/zstudio/ir`):**
  - Added **`zstudio bench <file.zs> [--json]`** reporting `dsl_eval_ms`, `render_ms`, `encode_ms`, `total_ms`, and `out_bytes`.
  - Added `O(num_params)` zero-AST-clone DSL macro dispatch, capability-free `pub service TexOps` (`TexOps.Scalar` / `TexOps.Parallel`) driving 16-core parallel `bake`/`smart_mat`/`pbr_mat` from CLI, **`SequenceAudioCache`** + **`SequenceFrameCache`** (caching static precomps and static PhotoCraft plates bit-exact across sequence frames), per-frame `color_match` plate caching, and grouped single-pass `audio_bars` glow.

### 🔧 Measured Performance Improvements (`v0.3.1` → `v0.4.0`)

| Benchmark (`examples/all-features-demo/`) | `v0.3.1` | `v0.4.0` | Speedup |
|---|---:|---:|---:|
| **2D Poster (`poster_2d.zs`, 1080p PNG)** | `1,293.1 ms` | **`152.5 ms`** | **`8.48×` faster (`-88.2%`)** |
| **3D+2D Studio Shaded (`master_studio.zs`, 1080p PNG)** | `5,848.0 ms` | **`830.7 ms`** | **`7.04×` faster (`-85.8%`)** |
| **12-Frame Full Studio Video (`master_studio.zs`, H.264+FLAC MP4)** | `32,815.3 ms` | **`3,975.3 ms`** | **`8.25×` faster (`-87.9%`, `-1.7%` smaller)** |
| **Volumetric 16-spp Path Trace (`master_studio.zs`, 1080p PNG)** | `30,234.4 ms` | **`6,545.9 ms`** | **`4.62×` faster (`-78.3%`)** |
| **Raw 16-spp Volumetric Path Trace (640p, no denoise)** | `5,689.9 ms` | **`2,501.7 ms`** | **`2.27×` faster (`-56.0%`)** |
| **CAD Export (GLB + Analytic STEP + SVG Blueprint)** | `1,753.0 ms` | **`869.1 ms`** | **`2.02×` faster (`-50.4%`)** |
| **Polyphonic Music + STFT Master + FLAC** | `1,567.0 ms` | **`846.5 ms`** | **`1.85×` faster (`-46.0%`)** |

### 🐛 Bug Fixes & Quality Hardening

- Eliminated hidden duplicate `hero3d` 3D renders caused by `color_match="hero3d"`, prevented diagnostic `channel_inspect` precomps (`cam_ao`/`cam_curv`) from inheriting 16-spp pathtrace mode or building unused EnvMaps/shadow maps, eliminated nested 192-task thread-pool oversubscription in `render_frames_seq`, and removed redundant sequence audio remixing and 36× per-sequence PMREM rebuilds.
- Fixed `slice_mut(start, end)` exclusive-end ROI indexing across parallel 2D/PhotoCraft effects, aligned scalar/parallel Dual-Kawase bloom and Jimenez multi-bounce AO for bit-parity, and eliminated `alpha == 0` fringe RGB pollution in `OuterGlow`.
- Expanded the pure-Blood automated test suite from `370` to **`407 / 407` passing tests** (`+37` new SOTA algorithm & parity tests) and bumped all 12 workspace manifests and MCP protocol version to `0.4.0`.

---

## [0.3.1] — 2026-12-30

**Full-Engine Hardening, Algorithmic Upgrades, Security Audit & All-Features Comparison Suite** — 4-wave quality, performance, and deduplication release across all 12 workspace packages (`370/370` passing tests, `-62%` dead code eliminated, `0` warnings, `0` external runtime binaries).

### ✨ New Features & Major Algorithmic Upgrades

- **All-Features Comparison Suite (`examples/all-features-demo/`):** Added flagship multi-modality suite (`poster_2d.zs`, `master_studio.zs`, and one-command `run_all_comparisons.sh`) exporting and verifying 60 outputs side-by-side across 2D raster/vector/print/PSD/Lottie/APNG, 3D shaded/volumetric path-traced/clay/wireframe/section/quad/baked channels, watertight textured `.glb`/`.step`/`.3mf`/`.stl`/`.obj`/blueprints + packed PBR maps, H.264+FLAC `.mp4` / lossless FFV1 `.mkv` / `.gif`, `.wav`/`.flac` music, and `.fcpxml`/`.otio`/`.edl`/`.srt`/`.vtt`.
- **H.264 In-Loop Deblocking & Full FLAC Stereo/LPC Decoding (`pkg/zmedia`):**
  - Implemented ITU-T H.264 Clause 8.7 luma/chroma in-loop deblocking (`ALPHA`/`BETA`/`TC0` tables, `bS = 0..4`), multi-slice frame accumulation, and fast diagonal qpel sampling.
  - Added full FLAC **LPC subframe prediction** (`orders 1..32`), **Left/Right/Mid-Side stereo decorrelation** (`ch_assign 8..10`), and wasted-bits decoding so `zmedia` decodes standard FFmpeg/libFLAC stereo `.flac` files.
- **Core 3D Geometry, PMREM & CAD Upgrades (`pkg/zcad`):**
  - Replaced flat 2D Gaussian PMREM blur with **true spherical solid-angle GGX importance-sampled convolution** (Hammersley + GGX NDF, zero polar pinching, HDR caps raised to `1000.0` / `512×256`).
  - Upgraded `compute_mikktspace_tangents` to split across UV seams & handedness flips, weight by 3D triangle area, and orthogonalize against angle-respecting smooth corner normals; added 0°/90° island rotation packing in `unwrap_atlas`.
  - Accelerated 3D CSG & SVG Blueprint HLR with shared **`pkg/zcad/src/bvh.blood`** SAH-BVH, wired live **Shewchuk exact `orient3d` predicates** into CSG, added 4-subsegment partial-occlusion edge splitting in blueprints, upgraded `decimate` to an **`O(F log F)` binary min-heap**, added `offset2d` inward butterfly self-intersection removal, and emitted ISO `FACE_OUTER_BOUND` + analytic `Box` B-Rep faces in `export_step`.
- **True 3×3 Color-Covariance Guided Filter, Miter/Bevel Line Joins & PDF Transparency Groups (`pkg/zvector`, `pkg/zfont`, `pkg/zmotion`):**
  - Upgraded `refine_mask_guided` to the full **He-Sun-Tang 3×3 RGB Color-Covariance Guided Filter** (separating isoluminant color edges cleanly); implemented `LineJoin.Miter` (with `miter_limit`) and `LineJoin.Bevel`; wrapped opaque/blended PDF groups in real Transparency Group Form XObjects; upgraded `zfont` MSDF to true per-channel edge-signed pseudo-distance; upgraded `physics.blood` with clamped OBB contact points, a **4-pass iterative PGS impulse solver**, and gravity-scaled sleep thresholds.
- **GPU 3D Pipeline Overhaul (`pkg/zstudio/gpu`):** Upgraded `env_tex` and Pass-1 `geo_tex` to linear HDR `.Rgba16Float`, fixed MRT target alignment & empty-scene OOB draw, added bilinear HDR PMREM sampling, fixed the `3.14×` diffuse IBL `INV_PI` bug, upgraded `eval_rect_area_karis` to real Karis representative-point area lighting, forwarded `RenderConfig` + real `inv_view_proj`, removed dead `PBR_MRT_WGSL`, and made CPU fallback lazy & honest.
- **16-Core Parallel MCP & `export_textures` (`apps/zstudio-mcp`):** Upgraded MCP rendering from single-threaded to full 16-core parallelism (`render_studio_parallel` / `render_frame_parallel`), added `export_textures` & `texture_preset` (`gltf`/`unreal`/`unity`) to MCP `export`, and updated server protocol version to `0.3.1`.

### 🔧 Performance, Deduplication & Architecture

- **Eliminated Massive Code Duplication & Dead Code:** Extracted shared `pkg/zcad/src/bvh.blood` (`-660` LoC across `pathtrace`/`bake`), shared `zcad.clone_solid`, unified all 4 divergent easing parsers into canonical `zmotion.parse_easing`, collapsed `shell -> solidify`, deduplicated `grade.blood`, `h264.blood` (Table 9-10 lookup tables + shared chroma/MV helpers), `mp4.blood`, `decode_video.blood`, `raster3d.blood`, `eval.blood`, `cli/main.blood` (unified `eval`/`render` flag parser), and `ui/controller.blood` (`-417` LoC), cutting dead definitions by **-62%** (`664` -> `254` LoC).
- **Major Hot-Path Speedups:** Precomputed the 8×8 JPEG FDCT cosine table (eliminating ~124M `cos()` calls per 1080p frame); replaced `O(N^2)` optical-flow insertion sort with `O(N log N)` heapsort; removed redundant base-frame render and per-subframe audio remixing during motion blur; cached pin weights in MLS Puppet Warp (~2× faster); added direct `hmtx` font advance lookup, binary-search TTF `cmap`/`kern`, and `O(H·S + H·W)` prefix-sum scanlines; skipped tangent computation on non-PBR meshes; decoupled Studio UI audio cache from non-audio slider edits.

### 🐛 Critical Bug Fixes & Security Hardening

- **Fixed Lossless Journal Round-Trip (`doc.blood`):** Serialized & deserialized `Material.pbr_maps`, `Material.baked_maps`, `Scene3D.custom_env`, and `Scene3D.time_sec`, stopping CLI multi-frame video export and MCP multi-turn calls from stripping PBR textures, 3D paint, baked maps, and custom HDRIs.
- **Fixed 3D Rendering, Baking & Export Bugs:** Replaced `compute_fast_smooth_normals` with angle-respecting smooth corner normals in `pathtrace` & `bake` (restoring crisp 90° CAD creases); fixed high-to-low AO self-intersection & `bake_ensure_uvs` UV preservation; replaced binary `transmission > 0.05` cliff with stochastic transmission, fixed exit dispersion, entry-only glass shadows, and real MRT `object_id`/depth AOVs; added overflow-safe BVH stacks; fixed `smart_mat` emissive gamma, front-facing 3D paint + RNM normal blending, `tex_worley` `cells <= 2`, `deform` off-origin centering, `raster3d` overhead shadow NaN & 1px `.Quad`, `export_glb` sheen/emissive/alpha, and `export_step` quote escaping & `scene.units`.
- **Fixed DSL, IR, Audio & NLE Bugs:** Fixed filtered list comprehensions `[x for x in xs if cond]`, offset shape & centered `path(poly=...)` gradient origins, short-circuit `&&`/`||`, structural `.Eq`/`.Ne`, `multicam`-in-`seq`, `j_cut`/`l_cut` real `comp.fps`, `59.94` (`60000/1001`) NTSC, `captions(font=...)`, `blend`/`opacity` on `stage3d`/`text`/`captions`/`timecode`, `resolve_effective_comp` (`temporal_denoise`/audio/interchange), composition-global audio automation + `pan` base `0.0`, multi-material animation preservation, transitive `.Precomp` DFS cycle lint, unit-scaled CAD & mastered audio lint, sleeping rigid-body tunneling, and all 5 `nle_edit` invariants + windowed NCC sync.
- **Fixed Codec, Vector & Security Bugs:** Fixed FLAC `part_len < order` `u64` underflow & 6-byte UTF-8 frame numbers; fixed H.264 P-slice EOF infinite-loop DoS, B-slice rejection, `cpb_cnt`/`num_ref_in_poc`/pixel/FLC bounds; added FFV1 quant-table validation; fixed PSD `-layer_count` transparency, `blend_key` compositing & UTF-8 truncation; fixed SVG `%` scaling, `style="..."` parsing & lossless blend-mode round-trip; fixed premultiplied VFX transitions, gated chroma spill, PatchMatch hole penalty (`10.0`), closed Lottie Bezier handles, `Canvas2D` cycle detection, TTF `cmap` subtable bounds, and non-ASCII `ascii_lower`.
- **Fixed CLI, MCP & Studio UI Bugs:** Fixed 3D-only `audit` crash in CLI & MCP, 9 missing stdin flags + `render` in `args_need_stdin`, 3D SVG `--width`/`--height`, MCP `..` path-traversal rejection, dimension/sample/bounce caps & 16 MiB stdin line cap; fixed Studio UI stuck Split Compare drag (`SplitDragEnd`), `Cmd+Z` undo guard at `undo_count == 0`, `SetParamNumber` asset retention & single-step undo, `Comp2D` hybrid routing, `watcher` attach fallback, scrollable inspector + 16-param display + `212pt` nested sliders, `.Quad` single-click preservation, `ResetCamera`, `CycleEnv`, full-res PNG export, `read_only` shortcut blocking, RGB Master curve offsets, cross-solid paint isolation, and clean single-worker PulseAudio teardown in `audio_shim.c`.

---

## [0.3.0] — 2026-12-29

**MaterialCraft + TextureCraft 3D PBR Material Graph, Watertight UV Atlas & MikkTSpace Tangents, 16-Core SAH-BVH Mesh Map Baker, Procedural Smart Materials, Seam-Free 3D Surface Painting, Live 8-Mode Diagnostic Channel Inspection & glTF 2.0 PNG-Embedded Textured `.glb` + Texture-Set Export** — **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### MaterialCraft Seamless Procedural PBR Texture Graph (`pkg/zcad/src/pbr_graph.blood`, `zstudio.dsl`, `zstudio.ir`)
- **Seamless Periodic `f32` Texture Plane Engine (`TexPlane`):** Integer-wrapped lattice generators guaranteeing zero-seam tiling at any resolution: `tex_perlin` (fBm), `tex_worley` (F1 / F2−F1 cracks / cell ID), `tex_brick` (beveled staggered bricks + per-brick height), `tex_hex_tile`, `tex_weave` (twill/carbon over-under), `tex_scratches`, and `tex_tile_splatter`.
- **Procedural Surface Filters & Physical Height Blending:** `tex_directional_warp`, `tex_warp`, `tex_slope_blur` (erode/dilate chipped stone & worn paint), `tex_flood_fill_random` (periodic connected-component island randomization), `tex_levels`, `tex_gradient_map`, `height_to_normal` (3×3 Scharr), `height_to_ao` (8-direction horizon AO), `height_to_curvature` (discrete Laplacian), and **`height_blend_pbr`** (physically blending two complete PBR materials by height & contrast).
- **8 Tileable PBR Material Presets (`| pbr_mat(...)`) & Engine Channel Packing (`pack_pbr_channels`):** Built-in `brushed_titanium`, `forged_carbon`, `weathered_brick`, `hex_armor`, `mossy_stone` (height-blended), `woven_kevlar`, `hammered_copper`, and `scratched_paint`, plus `--export-textures <dir> --texture-preset gltf|unreal|unity` writing packed PNG channel maps (`ORM`, DirectX-flipped `ARM`, `MetallicSmoothness`).

#### TextureCraft UV Atlas, 16-Core BVH Mesh Baker, Smart Materials, 3D Painting & Textured `.glb` (`pkg/zcad/src/{atlas,bake,smart_mat,export_mesh,raster3d,pathtrace}.blood`)
- **Watertight Smart UV Atlas & MikkTSpace Tangents (`| unwrap("atlas")`, `atlas.blood`):** Stores non-overlapping per-face-corner UVs (`PolySolid.fuv_a/b/c`) without duplicating topological vertices (`verify_manifold().watertight == true` strictly preserved!) using dihedral-angle BFS chart segmentation, uniform texel-density projection, Skyline gutter-padded bin packing, and orthogonal MikkTSpace corner tangents (`compute_mikktspace_tangents`).
- **16-Core SAH-BVH Mesh Map Baker (`| bake(...)`, `bake.blood`):** UV-space G-buffer rasterizer + 8-bin SAH-BVH ray tracer baking **Ambient Occlusion**, **Signed Dihedral Edge Curvature**, **Inward Ray-Traced Thickness**, **World Normal**, **Position**, and **High-to-Low Cage-Ray Tangent Normal**, finished with iterative 8-neighbor UV island dilation padding (`dilate_uv_r8` / `dilate_uv_rgba`) to eliminate mipmap seam bleed (scalar == parallel bit-identical).
- **Procedural Smart Materials (`| smart_mat(...)`, `smart_mat.blood`):** Drives realistic edge wear (convex Curvature + grunge exposing gleaming bare metal on beveled edges), cavity grime/dirt (inverted AO pooling inside gear teeth & recesses), top dust/snow (World Normal `+Z`), and thin-edge glow (inverted Thickness) across 7 presets (`worn_titanium`, `aged_brass`, `painted_armor`, `dusty_ceramic`, `rusted_iron`, `mossy_relic`, `carbon_weathered`).
- **Seam-Free 3D Surface Painting (`| paint3d(...)`, `paint_stroke_3d`):** Projects brush strokes in 3D world space across UV seams using the baked UV G-buffer with camera backface visibility culling, hardness falloff, multi-channel painting (`Albedo` / `Roughness` / `Metallic` / `Height` with local normal re-derivation), and non-destructive `solid(<s>).paint_strokes` override persistence.
- **UV PBR Sampling, 8-Mode Channel Diagnostics & Real Textured `.glb`:** Wired UV `PbrTextureSet` + MikkTSpace tangent-space normal mapping and un-tonemapped `ChannelInspectMode` (`Final`, `Albedo`, `Normal`, `Ao`, `Curvature`, `Thickness`, `Roughness`, `Metallic`) into BOTH `raster3d.blood` and `pathtrace.blood`; upgraded `export_glb` to emit split per-corner `TEXCOORD_0` + `TANGENT` and embed PNG `baseColorTexture`, `normalTexture`, packed `ORM` (`occlusionTexture` + `metallicRoughnessTexture`), and `emissiveTexture` directly inside the `.glb` binary chunk!

#### Studio UI Live 3D Painting, Channel Inspector & Smart Weathering Sliders (`apps/zstudio-ui`)
- **Interactive 3D Paint Brush (`Shift+P` / `--gizmo paint`):** Added 6th Paint icon in the top Gizmo pill with Möller–Trumbore 3D raycast stroke painting on 3D solids, glowing viewport reticle, 5 color swatches, `Radius`/`Opacity` sliders, `Col | Rgh | Met | Hgt` channel toggles, and single-step undo/redo.
- **Diagnostic Channel Pill (`Shift+C` / `--channel <mode>`):** Compact top-bar channel switcher inspecting `Final`, `Albedo`, `Normal`, `AO`, `Curv`, `Thick`, `Rough`, and `Metal` live in the 3D viewport.
- **Live Smart Material Weathering Card:** Displays `PBR <N>px · AO · Curv · Thick` telemetry and live `Wear`, `Dirt`, `Dust`, `Glow` sliders + `Reset` in the 3D Inspector persisted non-destructively via `solid(<s>).wear|dirt|dust|thin_glow`.
- **Flagship Showcase 16 (`examples/material-texture-studio/forge.zs`):** Unites height-blended `mossy_stone`, BVH-baked `worn_titanium` housing with seam-free `paint3d` marks, BVH-baked `aged_brass` involute gear, `hammered_copper` orb, `hex_armor` & `forged_carbon` pillars, a live right-side `AO / Curvature / Normal` diagnostic monitor strip, and verified `2.2 MB` textured `.glb` (24 embedded PNG PBR textures) + 30 packed texture-set PNGs (`lint errors=0 warnings=0`, `audit PASS`).

### 🔧 Improvements

- Bumped all 12 workspace `package.blood` manifests to `0.3.0` and expanded the pure-Blood automated test suite from 309 to **323 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` (`2,310` bytes) and `zstudio-mcp` schema `<= 4,400` (`3,621` bytes).

---

## [0.2.0] — 2026-12-29

**PhotoCraft + FilmCraft Pro Finishing & NLE Studio: All 27 ISO/PSD Blend Modes, SDF Bevel & Emboss / InnerShadow, PatchMatch Inpainting & Poisson Seamless Healing, Guided-Filter Refine Edge, MLS Liquify & Animated Puppet Warp, R/G/B Curves & Levels, 16-Core Dense Optical Flow (Slow-Mo, Motion-Compensated Temporal Denoiser & 2D Warp Stabilizer), OkLab Shot Color Matching, Formal NLE Edit Algebra, Multicam Sync, STFT Voice Polish, Automated Mixer Curves, Layered `.psd` & `.fcpxml` v1.10 Export (25 Pure-Blood Formats)** — **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### PhotoCraft Pro Raster, 27 Blend Modes, Layer Styles, Retouching & Layered `.psd` (`pkg/zvector`, `pkg/zmedia/src/psd.blood`, `zstudio.ir`, `zstudio.dsl`)
- **All 27 ISO 32000-1 / Photoshop Blend Modes (`pkg/zvector/src/{style,raster}.blood`):** Expanded compositing with all 18 missing PSD blend modes — `Darken`, `Lighten`, `ColorDodge`, `ColorBurn`, `LinearDodge`, `LinearBurn`, `DarkerColor`, `LighterColor`, `VividLight`, `LinearLight`, `PinLight`, `HardMix`, `Subtract`, `Divide`, and the 4 non-separable W3C HSL modes (`Hue`, `Saturation`, `Color`, `Luminosity`).
- **SDF Layer Styles (`bevel_emboss`, `inner_shadow`):** Added 2-pass chamfer distance-field `BevelEmboss` (smoothed height field, Sobel normals, `(angle_deg, altitude_deg)` directional highlight/shadow) and offset-blurred `InnerShadow` composited strictly inside shape alpha.
- **Computational Retouching, Matting & Warps (`pkg/zvector/src/retouch.blood`):** Clean-room **Pérez et al. Poisson Seamless Clone/Heal** (mixed-gradient Gauss-Seidel SOR), deterministic **Barnes et al. PatchMatch Content-Aware Inpainting (`inpaint=[x,y,w,h]`)**, **OkLab Color Range** & **Magic Wand** selections, **He et al. O(N) Guided-Filter Refine Edge** alpha matting, and 16-core **Schaefer MLS Puppet Warp (`puppet_pins`, animatable `pin_0_x`..`pin_7_y`)** & **Liquify (`push`/`bloat`/`pinch`/`twirl`)**.
- **Per-Channel R/G/B Curves, Levels, Pro Photo Filters & OkLab Shot Color Match (`pkg/zvector/src/grade.blood`):** Added 1024-entry Fritsch-Carlson `curve_r`/`curve_g`/`curve_b` tone curves, `levels`/`levels_out`, 16-core **Bilateral Surface Blur**, **Smart Sharpen** (damped Richardson–Lucy deconvolution + edge-aware Unsharp Mask), **High-Pass** frequency separation, and Reinhard **OkLab Shot Color Match (`color_match="layer"`)**.
- **Pure-Blood Layered Adobe `.psd` v1 Encoder & Decoder (`pkg/zmedia/src/psd.blood` — 24th Pure-Blood Format):** Reads & writes spec-compliant `8BPS` 8-bit RGBA `.psd` documents preserving layer names, bounding rects, opacity, visibility, all 27 Photoshop blend keys, PackBits RLE channel compression, and merged composite (wired into CLI, MCP, `image("art.psd")`, and Studio UI `Ctrl+E`).

#### FilmCraft 16-Core Dense Optical Flow, Formal NLE Edit Algebra, Multicam, STFT Voice Polish & FCPXML v1.10 (`pkg/zvector/src/flow.blood`, `pkg/zmotion/src/{nle_edit,interchange}.blood`, `pkg/zmedia/src/channel_strip.blood`)
- **16-Core Dense Pyramid Optical Flow (`pkg/zvector/src/flow.blood`):** Coarse-to-fine Gaussian-pyramid Lucas–Kanade motion vector solver powering:
  - **Optical-Flow Slow-Mo Retiming (`video(..., interp="optical_flow")`):** Occlusion-weighted bidirectional motion-compensated frame synthesis.
  - **Motion-Compensated Temporal Denoiser (`temporal_denoise(strength=0.6)`):** Warps adjacent frames onto `cur` with photometric consistency gating — reducing both video noise and 3D path-tracer Monte Carlo flicker without ghosting.
  - **2D Warp Video Stabilizer (`stabilize=4`):** Trimmed similarity motion estimation, Gaussian trajectory smoothing, and automatic border-free zoom crop.
- **Formal NLE Edit Algebra, Markers & Multicam (`pkg/zmotion/src/nle_edit.blood`):** Tick-exact `nle_razor_split`, `nle_ripple_trim`, `nle_ripple_delete`, `nle_lift_delete`, `nle_roll_edit`, `nle_slip_edit`, `nle_slide_edit`, `nle_rate_stretch`, and `nle_split_audio_trim` (J/L-cut split audio/video); color-coded **`marker(...)`** ruler markers (`Point`/`Chapter`/`Comment`); and **`multicam(...)`** angle switching + 100 Hz audio-envelope cross-correlation sync (`sync_multicam_audio_offset`).
- **Apple / DaVinci FCPXML v1.10 Interchange (`pkg/zmotion/src/interchange.blood` — 25th Pure-Blood Format):** Full `export_fcpxml` / `import_fcpxml` round-trip with exact rational `frameDuration`, `<asset-clip>`, connected audio lanes, `<transition>`, and color-coded `<marker>` tags (plus OTIO `Marker.1` support).
- **STFT Spectral Voice Polish & Animated Mixer Curves (`pkg/zmedia/src/channel_strip.blood`):** Added 512-pt Hann COLA **Wiener Spectral Voice Denoiser (`denoise=`)**, **Soft-Knee Noise Gate (`gate_db=`)**, **phase-aligned LR4 Linkwitz-Riley Split-Band De-Esser (`deess=`)**, and sample-accurate constant-power **Audio Track Gain/Pan Automation (`anim("track", "gain"|"pan", ...)`)**.

#### Interactive Studio UI Finishing & NLE Upgrade (`apps/zstudio-ui`)
- **Interactive R/G/B Curves & Levels Editor (`C` / `--color --curve rgb|r|g|b`):** Added channel switcher pills (`RGB | R | G | B`), draggable 5-knot Fritsch-Carlson spline canvas, and `Blk`/`Gam`/`Wht` Levels sliders with non-destructive `.zs.overrides.json` persistence and undo/redo.
- **Interactive Puppet Warp Pin Handles (`Shift+W` / `--gizmo warp`):** Added 5th Warp Pin icon in the top Gizmo pill rendering amber source anchors, dashed displacement connectors, draggable cyan pin discs, and Inspector `+ Pin` / `− Pin` / `Reset Pins` controls.
- **NLE Timeline Markers & Dopesheet Clip Trimming (`Shift+M`, `Alt+,`/`Alt+.`, `D`):** Color-coded downward marker flags & active marker pill on the timeline ruler, `clips · trim` sequence bars with draggable in/out handles in the Dopesheet, and direct **`PSD`** & **`FCPXML`** export options in `Ctrl+E`.
- **Flagship Showcase 15 (`examples/photocraft-filmcraft-studio/studio_pro.zs`):** Unites beveled 3D optical lens & dispersive glass prism, `color_dodge` & `screen` blends, SDF `bevel_emboss` & `inner_shadow`, animated MLS `puppet_pins` ribbon, `liquify` twirl, `smart_sharpen`, OkLab `color_match`, R/G/B Curves + Levels, 4 timeline markers, Multicam A/B PiP monitor, STFT voice polish, automated gain/pan curves, and verified `.png` + layered `.psd` + `.fcpxml` v1.10 exports (`lint errors=0 warnings=0`, `audit PASS`).

### 🐛 Bug Fixes & 🔧 Improvements

- **Clean `--headless-render` Capture State (`apps/zstudio-ui/src/{main,view,state}.blood`):** Isolated synthetic smoke input events emitted by `pkg/ui`'s `--headless-render` harness (while still honoring `.Quit`) so headless Vulkan UI captures preserve the exact CLI tab, frame, gizmo, and curve state.
- Bumped all 12 workspace `package.blood` manifests to `0.2.0` and expanded the pure-Blood automated test suite from 285 to **309 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` (`2,310` bytes) and `zstudio-mcp` schema `<= 4,400` (`3,509` bytes).

---

## [0.1.0] — 2026-12-29

**Flagship Public Milestone Release: Polyphonic Music & Standard MIDI (`.mid`) Synthesizer, Volumetric God Rays in BVH Path Tracer, Procedural 3D Terrain / Surface Scatter / Watertight Voronoi Fracture, Multi-Track Broadcast Audio Mixer & Live LUFS Meter in `zstudio-ui`, GitHub Actions CI/CD, Standalone Community Crate Docs, Showcase Book & MCP Setup Guide** — **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### Pure-Blood Polyphonic Music Synthesizer & Standard MIDI Sequencer (`pkg/zmedia/src/music.blood`, `zstudio.ir`, `zstudio.dsl`)
- **7-Patch Polyphonic Stereo Synthesizer (`render_poly_notes`):** Clean-room pure-Blood stereo synthesis engine with 7 musical instruments — **`SubBass` (`sub`)**, **`SuperSaw` (`saw`)**, **`ElectricPiano` (`epiano`)**, **`WarmPad` (`pad`)**, **`Pluck` (`pluck`)**, **`BellFm` (`bell`)**, and **`Bass808` (`808`)** — featuring ADSR envelopes, 2-pole State-Variable Filters, polyphonic chord voicing, and stereo unison detune.
- **Compact Musical Score DSL (`score(...)`):** Author complete multi-track soundtracks inline in `.zs` (`score("Am7:h Fmaj7:h Cmaj7:h", patch="pad", name="warm_pad", duck_by="lead_keys")`) with note names, accidentals, rests, dotted durations, named & bracket chords, velocity dynamics, BPM scaling, and full sidechain ducking + `-14 LUFS` mastering support.
- **Standard MIDI File (`.mid`) Parser & Encoder (`midi(...)`, `parse_midi_smf`, `encode_midi_smf`):** Pure-Blood SMF Format 0 & 1 reader/writer supporting running status, VLQ delta ticks, tempo meta events (`0x51`), note-on/off pairing, and external asset loading in `zstudio eval`, `lint`, `audit`, `mcp`, and `zstudio-ui`.

#### Volumetric God Rays, Procedural 3D Terrain, Poisson Surface Scatter & Watertight Voronoi Fracture (`pkg/zcad/src/{pathtrace,world}.blood`, `zstudio.ir`, `zstudio.dsl`)
- **Volumetric Participating Media / God Rays (`fog(volumetric=true, anisotropy=0.74, steps=20)`):** Single-scattering stratified jittered ray-marching inside the 16-core SAH BVH Path Tracer with Henyey-Greenstein phase anisotropy and shadow-ray visibility across `Spot`, `RectArea`, `Point`, and `Directional` lights — carving razor-sharp crepuscular light shafts through sculpted geometry.
- **Procedural Watertight 3D Terrain (`terrain(...)`):** Multi-octave value-noise `Fbm`, `Ridged`, and `Canyon` heightfield meshes closed with vertical skirts and flat bottom caps (`genus == 0`, strictly watertight `WT=ok`).
- **Poisson-Disk Surface Scatter (`| scatter(...)`):** Area-weighted upward-face CDF sampling with minimum-distance Poisson-disk rejection, randomized scale/yaw, and `align="normal" | "up"` orientation so scattered crystals, foliage, or greebles accept independent PBR materials.
- **Watertight 3D Voronoi Fracture (`| shatter(pieces=6, seed=7, gap=0.32) | group("shard")`):** Stratified 3D Voronoi cell half-space bisection generating strictly watertight `WT=ok` shards ready to feed directly into `physics(...)` rigid-body bursts, plus piped `group("prefix")` support.

#### Broadcast Audio Mixer & Live BS.1770-4 LUFS Meter in Studio UI (`apps/zstudio-ui`, `zstudio.ir`)
- **Multi-Track Audio Mixer Tab (`A` / `--mixer` / `--audio`):** Added a 5th Audio Mixer icon tab to the minimalist right Inspector featuring a live **Broadcast Loudness Meter** (ITU-R BS.1770-4 integrated **LUFS** bar with `-14` target tick + 4× oversampled **True Peak `dBTP`** bar with `-1.0` ceiling tick, clip counter, track count, detected BPM, and active Master Bus chips) and scrollable per-track strips with `M` (Mute), `S` (Solo), Gain fader (`0.00..2.00`), sidechain `← <duck_by>` badges, non-destructive `comp(<c>).audio(<name>).gain|pan|mute|solo` `.zs.overrides.json` persistence, single-step undo/redo, and live PulseAudio sync.
- **Flagship Showcase 14 (`examples/volumetric-music-world/world.zs`):** Unites twin crossing cyan & amber volumetric god rays, sculpted cathedral crown portal, watertight procedural canyon terrain, 16 Poisson-scattered glowing quartz crystals, 6 Voronoi-shattered gold shards driven by deterministic 3D physics, a 4-track pure-Blood polyphonic synth score (`-14.27 LUFS`, `0` clips), frosted live FFT spectrum HUD, and Broadcast Audio Mixer UI (`lint errors=0 warnings=0`, `audit PASS`).

#### Public Ecosystem Launch Kit (`CI/CD`, Community Crates, Showcase Book & MCP Guide)
- **GitHub Actions CI & Release Workflows (`.github/workflows/{ci,release}.yml`):** Automated `blood check && blood lint && blood test` + flagship showcase smoke-lint CI on every push/PR, and tag-triggered (`v*`) Linux `x86_64` release packaging (`zstudio`, `zstudio-mcp`, `zstudio-ui` + `SHA256SUMS.txt`).
- **6 Standalone Community Crate Quickstart Docs:** Updated [`pkg/zcad`](pkg/zcad/README.md), [`pkg/zvector`](pkg/zvector/README.md), [`pkg/zmedia`](pkg/zmedia/README.md), [`pkg/zfont`](pkg/zfont/README.md), [`pkg/zlayout`](pkg/zlayout/README.md), and [`pkg/zmotion`](pkg/zmotion/README.md) with `blood pkg add github:aswin402/zstudio@v0.1.0 --path pkg/<name>` install commands and verified Blood `0.0.24` quickstart snippets.
- **Showcase Book & AI Agent MCP Setup Book:** Published [`docs/SHOWCASE.md`](docs/SHOWCASE.md) cataloging all **14 flagship showcases** (+ 4 compact tutorials) with rendered visuals and copy-paste commands, [`docs/MCP_SETUP.md`](docs/MCP_SETUP.md) with drop-in stdio configs for Claude Code, Cursor, Claude Desktop, and Antigravity, and refreshed [`skills/zstudio/SKILL.md`](skills/zstudio/SKILL.md).

### 🐛 Bug Fixes & 🔧 Improvements

- **Exact Chained Plane Bisection (`pkg/zcad/src/sdf.blood`):** Tightened `bisect` geometric tolerances (`snap_eps = 1e-6 * diag > weld_eps = 1e-7 * diag`) and stopped dropping collinear boundary-cap triangles between sequential cuts — guaranteeing 100% watertight shard retention across chained 3D Voronoi half-space fractures on beveled and translated solids.
- Expanded the pure-Blood automated test suite from 270 to **285 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` (`2,310` chars) and `zstudio-mcp` schema `<= 4,400` chars.

---

## [0.0.9] — 2026-12-29

**Hierarchical 3D Rigging, Analytical 2-Bone Inverse Kinematics, Deterministic 3D Rigid-Body Drop/Bounce Physics & Interactive 2D Vector Pen / Cubic-Bezier Node Editor** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### Hierarchical 3D Rigging, Analytical 2-Bone IK & Deterministic Rigid-Body Physics (`pkg/zmotion/src/{rig,physics}.blood`, `zstudio.ir`, `zstudio.dsl`)
- **Hierarchical 3D Parent-Child Rigging (`rig(...)`):** Kahn topological DAG hierarchy (`evaluate_rig_hierarchy`) with joint pivots (`pivot=[x,y,z]`), automatic cycle & unknown-parent static linting (`RIG_CYCLE`, `RIG_UNKNOWN_PARENT`), and seamless composition with IK parent subtrees so animating a parent joint carries every child solid cleanly.
- **Analytical 2-Bone Inverse Kinematics (`ik(...)`):** Exact Law-of-Cosines 2-bone IK solver (`solve_ik_2bone`) with configurable pole vectors, collinear pole fallback, smooth over-/under-extension clamping, orthonormal bone matrices, optional tip `end="claw_solid"`, rest-pose bounding-box normalization (so stacked rest-pose robot arms pass 4-state CAD overlap linting cleanly), and keyframe/expression-driven targets (`anim("arm_ik", "target_x"|"target_y"|"target_z", ...)`).
- **Deterministic 3D Rigid-Body Drop, Bounce & Collision Physics (`physics_world(...)`, `physics(...)`):** Fixed-timestep unit-quaternion impulse simulator (`simulate_rigid_bodies_at`) with 6-iteration projected Gauss-Seidel 8-corner box floor contact manifolds, realistic corner-impact angular tumble torque, sphere rolling friction, 15-axis SAT Box-Box / Box-Sphere / Sphere-Sphere collisions, and sleep settling — 100% deterministic across scrubbing and 16-core parallel rendering.

#### Interactive 2D Vector Pen & Cubic-Bezier Node Editor (`pkg/zvector/src/path_edit.blood`, `zstudio.ir`, `apps/zstudio-ui`)
- **Pure-Blood Vector Path Editing API (`pkg/zvector/src/path_edit.blood`):** Anchor/handle extraction (`extract_path_anchors`), tangent-preserving anchor translation (`move_path_anchor` with closed-subpath seam welding), `.Smooth` / `.Independent` cubic-Bezier handle dragging (`move_path_handle_in` / `move_path_handle_out`), exact de Casteljau curve subdivision (`insert_path_node_at`), `LineTo`/`QuadTo` cubic promotion (`convert_segment_to_cubic`), safe node deletion (`delete_path_anchor`), and SVG `d` round-tripping (`vector_path_to_svg_d`).
- **Figma/Illustrator-Style Pen Editor in `zstudio-ui` (`Shift+E` / `--gizmo pen` / `--layer`):** Added 4th fountain-pen nib button in the top Gizmo pill (`Move | Rot | Scale | Pen`), layered sky-blue path spine + amber selected vertex + draggable cyan outgoing & violet incoming Bezier handle discs, Inspector `+ Node` / `Curve` / `− Node` / `Smooth|Corner` bar with live coordinate readout, non-destructive `comp(<c>).layer(<l>).path_d` override persistence, and single-step undo/redo.
- **Showcase 13 (`examples/robotics-physics-studio/studio_rig.zs`):** Industrial robotics & physics studio combining a 2-bone IK arm reaching dynamically across the stage, a parent-child rigged orbiting beacon, 3 deterministic rigid-body dropped cubes & glass sphere bouncing/tumbling on the beveled carbon stage, and an interactive cubic-Bezier 2D vector curve (`--gizmo pen`).

### 🔧 Improvements

- Expanded the pure-Blood automated test suite from 256 to **270 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` and `zstudio-mcp` schema `<= 4,400` chars.

---

## [0.0.8] — 2026-12-29

**Pure-Blood 16-Core SAH BVH Progressive Path Tracer (`Cycles`-Class Global Illumination + À-Trous Denoiser) & Complete Pure-Blood H.264 / ISO `fLaC` Video Codec Independence** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### Pure-Blood 16-Core SAH BVH Progressive Path Tracer & Edge-Preserving À-Trous Denoiser (`pkg/zcad/src/pathtrace.blood`, `zstudio.ir`, `zstudio.dsl`, `zstudio-ui`, `zstudio-cli`, `zstudio-mcp`)
- **SAH BVH + Multi-Bounce Global Illumination (`RenderMode.Pathtrace`, `--mode pathtrace`):** Clean-room 8-bin SAH flat BVH (`PtBvhNode`), iterative front-to-back traversal, Moller-Trumbore intersection, smooth crease-angle normals, ZSL procedural node shader + triplanar PBR texture evaluation, Next-Event Estimation for `Directional`/`Point`/`Spot` and physical **`RectArea`** softbox penumbras, unbiased **2D CDF PMREM HDRI importance sampling + Veach MIS**, dispersive refractive dielectric glass with Beer-Lambert attenuation & tinted glass shadows, clearcoat/metallic GGX microfacet BSDF, thin-lens optical bokeh DoF, and Russian Roulette + hue-preserving firefly clamping.
- **16-Core AOV-Guided Edge-Preserving À-Trous Wavelet Denoiser (`denoise_atrous_parallel`):** 4-iteration 5×5 B3-spline wavelet denoiser guided by primary-hit Albedo, World Normal, and Linear Depth AOVs — cutting Monte Carlo variance by `> 80%` while preserving razor-sharp bevels, reflections, and glowing ZSL veins, followed by Dual-Kawase HDR Bloom + AgX/ACES tone mapping.
- **Progressive Live Path Tracing in Studio UI (`apps/zstudio-ui`):** Added 5th **`Pathtrace`** shading mode (`Z` cycle + sunburst toolbar icon + `--mode pathtrace --samples <N> --bounces <N> --no-denoise`). Interactive drags stay responsive at 2-spp denoised preview, and idle periods smoothly accumulate 4-spp batches up to target spp (`PT 12/64 spp` telemetry HUD) with zero idle CPU burn once converged.
- **Showcase 12 (`examples/pathtrace-studio/studio_pt.zs`):** Watertight luxury studio sculpture uniting twin `RectArea` softboxes, mirror-polished brushed gold torus, glowing Voronoi core, rainbow-dispersive crystal glass orb, matte alabaster porcelain sphere, and twin warm-amber/cool-cyan emissive blades casting real multi-bounce GI color bleeding & glossy floor reflections.

#### Complete Pure-Blood H.264 + Universal MP4 Codec Independence (`pkg/zmedia/src/h264.blood`, `h264_dec.blood`, `flac.blood`, `mp4.blood`, `decode_video.blood`)
- **H.264 Inter-Frame P-Slices (`gop_size=24`):** Added exact H.264 median MV prediction (`§8.4.1.3.1`), `P_Skip` (`mb_skip_run`), coarse-to-fine integer-pel diamond motion estimation (`±8 px`), `P_L0_16x16` + `I_16x16` intra fallback, Table 9-4 Inter CBP, GOP-parallel encoding (`encode_h264_stream_parallel`), and IDR-only `stss` sync indexing — shrinking motion-graphics H.264 video **3.99×** (and cutting full 72-frame `1280×720` 3D spline launch `.mp4` from `4.3 MB` down to **`2.1 MB`**) with `0` `ffmpeg -v error` errors.
- **Universal ISO `fLaC` (`dfLa`) Lossless MP4 Audio (`--audio-codec flac|pcm`):** Added RFC 9639 `CONSTANT`/`VERBATIM`/`FIXED` (orders 0–4) + Rice-coded FLAC frames muxed natively inside ISO/IEC 14496-12 `fLaC`/`dfLa` MP4 audio tracks (`4.67×` smaller than `sowt` PCM16, 100% lossless, natively playable in browsers, VLC, Android, and `ffmpeg`).
- **Pure-Blood ITU-T H.264 Constrained Baseline Decoder (`pkg/zmedia/src/h264_dec.blood`, `decode_mp4_h264`):** Full clean-room decoder (`avcC`/Annex-B, SPS/PPS, CAVLC inverse tables, `I_16x16`, all 9 `I_4x4` modes, `I_PCM`, `P_Skip`, `P_L0_16x16`/`16x8`/`8x16`/`P_8x8`, quarter-pel 6-tap FIR luma & bilinear chroma MC) auto-dispatched inside `decode_video_auto` — enabling `video("clip.mp4")` to import both ZStudio's own H.264 `.mp4` exports (`42.3 dB` round-trip, zero drift) and external `libx264` Baseline `.mp4` footage (`49.24 dB`, `0` bad MBs) with zero FFmpeg!

### 🔧 Improvements

- Refreshed [skills/zstudio/SKILL.md](skills/zstudio/SKILL.md) with the complete `v0.0.1`–`v0.0.8` AI-agent reference (`pathtrace`, `import`, `follow_path`, `track_point`/`track_quad`, `precomp`, `captions`, `audit`, `diff`, `new`, H.264 + `fLaC` MP4).
- Expanded the pure-Blood automated test suite from 241 to **256 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` and `zstudio-mcp` schema `<= 4,400` chars.

---

## [0.0.7] — 2026-12-29

**Pure-Blood ITU-T H.264 Universal MP4, Direct-Manipulation Viewport Gizmos, Editable Bezier Graph Handles, Live Audio Playback, Optical Motion Tracking, 3D Spline Camera Rails, Modular `.zs` Imports & Automated AI Visual/Broadcast QA** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community packages.

### ✨ New Features

#### Pure-Blood ITU-T H.264 Constrained Baseline CAVLC Encoder & Universal MP4 (`pkg/zmedia/src/h264.blood`, `mp4.blood`)
- **Clean-Room Pure-Blood H.264 (AVC) Encoder:** Zero-FFmpeg ITU-T H.264 Constrained Baseline (`profile_idc=66`, `level_idc=41/51`) I-slice CAVLC encoder with exact RBSP→EBSP emulation prevention, BT.709 limited-range YCbCr 4:2:0 VUI signaling, non-multiple-of-16 cropping, closed-loop `I_16x16` + `Intra_Chroma_8x8` prediction/reconstruction, 4×4 integer DCT + Hadamard DC, scalar quantization, full CAVLC Tables 9-5/9-7/9-8/9-9a/9-10, and 16-core parallel frame encoding (`encode_h264_stream_parallel` / `encode_mp4_h264_parallel`).
- **Universal `.mp4` (`avc1`/`avcC`/`stss`) & `.h264` Export (23 Pure-Blood Formats):** `.mp4` export now defaults to H.264 across CLI, MCP, and Desktop UI (`--codec h264|mjpeg`, `--qp 12..46`), achieving `~40.8 dB` Y PSNR, bitrates within `1.5%` of `libx264 -qp 24`, and `0` decoder errors verified against `ffmpeg` / `ffprobe` (e.g., 72-frame `1280×720 @24fps` + 48 kHz stereo audio in `4.3 MB`).

#### Direct-Manipulation Studio UI: Transform Gizmos, Editable Bezier Handles & Live Audio (`apps/zstudio-ui`)
- **Interactive 2D & 3D Viewport Transform Gizmos (`Shift+G`/`R`/`S`, `--gizmo`):** Click any 2D layer or 3D solid for live Blender/Figma **Move / Rotate / Scale** handles (red X / emerald Y arrows, amber center grab, rotation ring, scale bars, sky-blue selection bounding box) with **Figma Smart Snap alignment hairlines** (center `50%` & thirds `33.3%`/`66.7%`) and floating delta readouts — committing cleanly to `.zs.overrides.json` (`comp(...).layer(...).*` & `solid(...).*`) with single-step undo/redo.
- **Interactive Editable Visual Bezier Graph Editor (`G`, `--graph-track`):** Drag amber keyframe diamonds to retime/adjust values (`zmotion.move_keyframe_at`), drag **cyan outgoing & violet incoming cubic-Bezier tangent handles** (`zmotion.set_keyframe_bezier_at`) with live `bezier(x1, y1, x2, y2)` readout, and click **`+ Key` / `− Key`** to add/delete keyframes persisted via `comp(<c>).track(<target>.<prop>)` JSON overrides.
- **Live Synchronized Audio Playback (`M` mute toggle):** Non-blocking background PulseAudio/PipeWire audio playback via `dlopen("libpulse-simple.so.0")` (zero external CLI binaries, zero link-time dependency, safe no-op in headless/test runs) synced with `Space` / `J`/`K`/`L` playback.

#### 2D Optical Motion Tracker, 3D Spline Camera Rails, Modular `.zs` `import` & Automated Visual/Broadcast QA (`zvector`, `zmotion`, `zstudio.ir`, `zstudio.dsl`, `zstudio-cli`, `zstudio-mcp`)
- **2D Pyramid NCC + Sub-Pixel Lucas–Kanade Optical Tracker (`pkg/zvector/src/tracker.blood`, `track_point`, `track_quad`):** 3-level Burt–Adelson Gaussian pyramid global NCC search + zero-mean Inverse-Compositional Lucas–Kanade sub-pixel refinement (`< 0.75 px` accuracy) and 4-corner planar tracking wired directly into DSL (`track_point(...)` & `track_quad(...)` animating `corner_pin`).
- **3D Catmull-Rom Arc-Length Spline Camera & Object Rails (`pkg/zmotion/src/motion_path.blood`, `follow_path(...)`):** Constant-speed 3D centripetal Catmull-Rom splines with curvature banking (`bank=`) and automatic `look_at="solid" | [x,y,z]` aiming.
- **Modular Multi-File `.zs` `import`:** Statement (`import "lib/theme.zs"`) and call (`import("lib/theme.zs")`) syntax working at top level and inside `comp`/`seq` blocks with cycle detection, depth limits, and recursive transitive asset loading across CLI, MCP, and Desktop UI.
- **AI-Agent Visual/Broadcast QA, SSIM Diff & Starter Templates:** Added `pkg/zvector/src/audit.blood` (Wang–Bovik windowed SSIM, PSNR, diff heatmaps, blank/clipping/gamut/thirds visual audit, WCAG 2.1 contrast), CLI **`zstudio diff`**, **`zstudio audit`**, and **`zstudio new <commercial|cad|poster|reel|visualizer> <dir>`**, plus MCP `inspect(topic="audit"|"diff")`.
- **Showcase 11 (`examples/spline-cinema-launch/launch.zs` + `lib/studio_theme.zs` + `subs.srt`):** Modular multi-file spline cinema launch featuring imported macros/lighting, `follow_path(..., look_at="core")`, cubic-Bezier hero tracks, frosted-glass floating card, karaoke `.srt`, `zstudio audit --strict` pass (`-14.39 LUFS`, `0` clips), and verified `1280×720` H.264 `.mp4` export.

### 🔧 Improvements

- Expanded the pure-Blood automated test suite from 220 to **241 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` and `zstudio-mcp` schema `<= 4,400` chars.

---

## [0.0.6] — 2026-12-28

**FilmCraft + EffectCraft Pro Compositing, Broadcast NLE, Pure-Blood Video Import, Captions, Scopes & Live Agent Bridge** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all 9 engine & community library packages.

### ✨ New Features

#### EffectCraft Pro Compositing, Safe Motion Expressions, Shutter Blur & 16-Core VFX (`zmotion`, `zvector`, `zstudio.ir`, `zstudio.dsl`)
- **254,016,000,000 Ticks/Sec Broadcast Timebase (`pkg/zmotion/src/time.blood`):** Upgraded `TICKS_PER_SEC` to FilmCraft's exact integer timebase — dividing evenly with zero drift across `24`, `25`, `30`, `48`, `50`, `60`, `120`, NTSC drop-frame (`23.976` / `29.97` / `59.94` via `1001`), and `44.1k` / `48k` / `96k` Hz audio, plus `Tick.from_sample` / `Tick.to_sample`.
- **Pure-Blood Safe Motion Expression Engine (`pkg/zmotion/src/expr.blood`, `expr(...)`):** Fast deterministic expression parser & evaluator supporting `wiggle(freq, amp[, octaves])`, `loop_cycle(period)`, `loop_pingpong(period)`, `sin`/`cos`/`tan`/`noise`/`pulse`/`step`/`clamp`/`lerp`/`smoothstep`/`remap`, live audio bands (`bass`/`mid`/`high`/`energy`/`beat`), and **`@layer.prop` pick-whip property links** — targeting 2D layers, `"vfx"`, `"grade"`, `"stage3d"`, and 3D solids.
- **True Shutter-Angle Motion Blur & Temporal Echo (`motion_blur(...)`, `echo(...)`):** Multi-sample linear-light temporal supersampling (`accumulate_linear_frames`) across shutter angle (`shutter=180, samples=5`) and exponential ghost trails (`composite_echo_frames` in `Normal`/`Screen`/`Add`), automatically bypassed during interactive `fast_preview` so scrubbing stays silky-smooth.
- **Nested Precomps, Adjustment Layers & Track Mattes:** Added `precomp("comp", offset=, speed=, loop=)` (recursion-guarded nested timelines), `adjust(...)` non-destructive grading/VFX adjustment layers, and `matte="layer", matte_mode="alpha"|"alpha_inv"|"luma"|"luma_inv"` track mattes.
- **6 New 16-Core Parallel VFX & Generators (`pkg/zvector/src/compositing.blood`):** Rec.709 YCbCr **`chroma_key`** (with dominant-axis green/blue spill suppression), **`turbulent_displace`** (3D fBm warp), **`fractal_noise`** (`fbm` / `ridged` / `turbulent` procedural generator), exact 3×3 projective **`corner_pin`** (4-point perspective warp with analytical Jacobian 1px AA edge feathering for angled screen mockups), and stateless deterministic **`particles`** (`sparks`, `confetti`, `bokeh`, `snow`, `smoke`, `embers` with beat-reactive `burst="beat"`).

#### FilmCraft NLE Video Import, Captions (`.srt`/`.vtt`), Broadcast Audio Channel Strip & Interchange (`zmedia`, `zmotion`, `zstudio.ir`, `zstudio.dsl`, `zstudio-cli`, `zstudio-mcp`)
- **Pure-Blood Native Video Decoders (`pkg/zmedia/src/decode_video.blood`, `ffv1.blood`, `video(...)`):** Clean-room decoders with zero FFmpeg for **MJPEG-in-MP4**, **bit-exact RFC 9043 FFV1 v3-in-MKV**, **animated GIF89a** (full LZW + disposal + interlace), and **APNG** — wired into `video("clip.mp4|mkv|gif|apng", trim_in=, trim_out=, speed=, loop=, chroma_key=, corner_pin=)` with `Clamp`/`Loop`/`PingPong` sampling.
- **Native Captions, Karaoke Highlighting & SMPTE Timecode (`pkg/zmedia/src/captions.blood`, `captions(...)`, `timecode(...)`):** Pure-Blood **`.srt` (SubRip)** and **`.vtt` (WebVTT)** parser & exporter, styled subtitle burn-in (`pill`, **`karaoke`** active-word accent highlight pill, `cinema`, `minimal`), and SMPTE `HH:MM:SS:FF` / drop-frame `HH:MM:SS;FF` / frame counter `timecode(...)` HUD.
- **Broadcast Audio Channel Strip (`pkg/zmedia/src/channel_strip.blood`):** Added **Sidechain Ducking** (`duck_by="voice", duck_db=-9, duck_thresh=-24` smooth attack/release envelope follower), soft-knee stereo **Dynamics Compressor** (`comp_db`, `comp_ratio`, `comp_knee`, `comp_makeup`), and **3-Band Parametric EQ** (`eq_low`, `eq_mid`, `eq_high`) alongside BS.1770-4 `-14 LUFS`, reverb, and brickwall limiting.
- **OpenTimelineIO (`.otio`) & CMX 3600 (`.edl`) Interchange (`pkg/zmotion/src/interchange.blood`):** Export and import industry-standard `.otio` JSON (`Timeline.1` / `Stack.1` / `Track.1` / `Clip.1` / `Transition.1` / `RationalTime`) and CMX 3600 `.edl` (with exact dissolve durations and SMPTE timecodes) directly from CLI, MCP, and Studio UI — bringing ZStudio to **22 pure-Blood export formats**.

#### Broadcast Video Scopes, J/K/L Shuttle, Proxy ½× & Live Agent Co-Edit Bridge (`apps/zstudio-ui`, `apps/zstudio-mcp`)
- **Broadcast Video Scopes (`pkg/zvector/src/scopes.blood`, `--scope` / `V`):** `<1 ms` linear-light **RGB Parade**, **Luma Waveform** (with `Avg / Peak / Clip%` telemetry), and **YUV Vectorscope** (Rec.709 graticule, skin-tone I-line, and `R/M/B/C/G/Y` targets) switchable right inside the Color Lab panel alongside the RGB+Luma Histogram.
- **FilmCraft NLE Ergonomics:** **`J` / `K` / `L` shuttle playback** (`±1× / ±2× / ±4×` forward & reverse with live shuttle badge), **`B` / `N` work-area In/Out loop** (`Shift+B` reset) highlighted on the timeline ruler, **`P` / `--proxy` ½× fast preview toggle** (full 100% res always used on export), and direct `.otio`/`.edl`/`.srt` export from `Ctrl+E`.
- **Live Hot-Reload & Agent Co-Edit Bridge (`--watch` / `--bridge`):** Throttled disk watcher automatically reloads `.zs` and `.zs.overrides.json` edits made by external editors or AI agents via `zstudio-mcp` while preserving camera orbit, playhead, active tab, scope mode, and work-area bounds, plus optional `--bridge [state.json]` atomic UI telemetry snapshots.
- **Showcase 10 (`examples/broadcast-commercial/commercial.zs` + `subs.srt`):** Broadcast commercial composite uniting a 3D carbon/gold/Voronoi/glass hero, 4-point `corner_pin` holographic nested `precomp`, `motion_blur(shutter=180)`, `wiggle` + `@title_card.y` pick-whip expressions, beat-reactive sparks + bokeh particles, `fractal_noise`, `adjust` grade, sidechain-ducked 3-band EQ/compressed audio, SMPTE timecode, and karaoke `.srt` captions.

### 🐛 Bug Fixes & 🔧 Improvements

- **CLI `zstudio lint` Asset Preloading:** Fixed `zstudio lint` to load external assets collected via `collect_load_paths` (`.srt`, `.vtt`, `.mp4`, `.mkv`, `.gif`, `.png`, `.jpg`, `.wav`, `.cube`, `.stl`) identically to `zstudio eval` and `zstudio render`.
- **Static Linter Expansion:** Added `EXPR_INVALID`, `PRECOMP_CYCLE`, `UNKNOWN_PRECOMP_REF`, `UNKNOWN_MATTE_TARGET`, and `UNKNOWN_DUCK_TARGET` validation checks in `zstudio.ir.lint_document`.
- Expanded the pure-Blood automated test suite from 196 to **220 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) while preserving `core_spec().len() <= 2,400` and `zstudio-mcp` schema `<= 4,400` chars.

---

## [0.0.5] — 2026-12-28

**Video, Motion VFX, Audio DSP & Visual Graph Studio (`Remotion+` / `EffectCraft+` / `Blender Graph Editor`-class Motion Graphics, Synthesized Audio Mastering & Interactive Graph Studio)** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all library packages.

### ✨ New Features

#### 16-Core Parallel Motion VFX, Cinematic Transitions & Kinetic Typography (`pkg/zvector/src/vfx.blood`, `zstudio.ir`, `zstudio.dsl`)
- **12 Cinematic Sequence Transitions (`transition(...)`):** `crossfade` (linear-light dissolve), `wipe_left`/`wipe_right`/`wipe_up`/`wipe_down`/`wipe_diag`, `iris`, `slide_left`/`slide_right`, high-energy whip-zoom **`zoom_blur`**, **`glitch`**, and perceptual **`luma_wipe`** — working cleanly across both overlapping and abutting `seq` blocks with 16-core parallel acceleration (`apply_transition_parallel`).
- **Motion VFX Post Stack (`vfx(...)` + `anim("vfx", ...)`):** Deterministic **`camera_shake`** (zoom-padded, zero black edge artifacts), **`radial_blur`**, directional **`dir_blur`**, **`glitch`** (horizontal slices, RGB shift, CRT scanlines), and cinema anamorphic **`lens_flare`** (horizontal streak + iris ghosts in linear light), all accelerated with 16-core `apply_vfx_parallel`.
- **Self-Drawing SVG Paths, Kinetic Stagger Text & Speed Ramping:** Wired `draw_start`/`draw_end` (`zvector.drawable`) into path animations, added `text(..., enter="fade"|"slide_up"|"slide_down"|"scale_pop", stagger=..., enter_dur=...)` staggered kinetic typography, and `speed_ramp(keys=..., ease=...)` composition time remapping.

#### Pure-Blood Audio Synthesizer, WAV/FLAC Import, Studio DSP Mastering & FFT Audio-Reactive Visuals (`pkg/zmedia/src/synth.blood`, `zstudio.ir`, `zstudio.dsl`)
- **Procedural SFX & Drum Synthesizer (`sfx(...)`):** 9 built-in zero-asset stereo synthesizers (`impact`, `whoosh`, `riser`, `kick`, `snare`, `hihat`, `chime`, `sub_drop`, `chord`) so creators and AI agents can score complete product films with zero external audio files.
- **Real `.wav` / `.flac` Audio Import (`audio(...)`) & Mastering Bus (`audio_fx(...)`):** Load external `.wav`/`.flac` clips via `collect_load_paths`, and master mixes in pure Blood with biquad **LowPass / HighPass / BandPass** filters, **4-comb + 2-allpass Schroeder Stereo Reverb**, soft-knee **brickwall limiter** (0 clipped samples), and automatic **`-14 LUFS`** broadcast loudness normalization.
- **Real-Time FFT Spectrum Visualizers & Beat-Reactive Modulation:** Added `zmedia.analyze_spectrum_at` (512-sample Hann-windowed FFT into log-spaced bands + `bass`/`mid`/`high`/`energy`), `zmedia.compute_waveform_peaks`, **`audio_bars(...)`** (rounded/mirrored glowing spectrum visualizer layers), and **`react(...)` / `anim(..., react=...)`** driving 2D layers, 3D parts, VFX (`flare`/`shake`/`glitch`), and Color Grades in live sync with the soundtrack.

#### Interactive Visual Bezier Graph Editor, Audio Waveform Lane & Direct Video Export (`apps/zstudio-ui`)
- **Visual Bezier Graph Editor (`G` / `--graph`):** Multi-color smooth easing curve viewport (`96` samples per track showing exact `CubicBezier`, `Spring`, `OutBack`, `OutElastic`, `OutBounce`, `InOutSine`, and `yoyo` shapes), clickable left-rail track isolation pills with live interpolated values, amber keyframe dots, synced playhead intersection dot, interactive drag-scrubbing, and translucent audio waveform + beat line backdrop.
- **Live Mirrored Audio Waveform & Beat Markers:** Precomputed once per revision via `render_audio` + `compute_waveform_peaks` + `detect_beats`, displaying a crisp emerald `audio · master` mirrored waveform lane inside the Dopesheet, emerald beat ticks on the timeline ruler, and detected BPM badge (`audio · 119.7 bpm`).
- **Direct 16-Core Video Export from Studio UI:** Extended the Studio UI Export Format cycler on animated projects with **`MP4`** (MJPEG + PCM audio), **`MKV`** (RFC 9043 lossless FFV1 v3 + PCM16 audio), and **`GIF`**, rendered across all CPU cores with zero FFmpeg.
- **Showcase 9 (`examples/motion-vfx-reel/reel.zs`):** 3-second 120 BPM motion VFX & audio-reactive product film uniting synthesized trailer SFX, `-14 LUFS` mastering, `zoom_blur` whip transition, kinetic staggered text, self-drawing glowing circuit path, anamorphic flare, 16-band mirrored spectrum visualizer, and LightCraft Cyber grade.

### 🔧 Improvements

- Expanded the pure-Blood automated test suite from 183 to **196 passing tests** (`0 failed`, 0 warnings, 0 new lint advice) across all 9 `caps: []` packages and 3 native host binaries.

---

## [0.0.4] — 2026-12-28

**Image, SVG & Color+ (`VectorCraft` + `LightCraft`-class 2D Vector, Photo Grading, Image Tracing, Parallel 2D, Vector PDF 1.7 & Live Studio Color Lab)** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all library packages.

### ✨ New Features

#### Pure-Blood Image Codecs & VectorCraft-Class 2D Styling (`zmedia`, `zvector`, `zstudio.ir`, `zstudio.dsl`)
- **Pure-Blood Baseline/Extended JPEG Decoder (`zmedia.decode_jpeg`):** Decodes standard JFIF/EXIF DCT (`SOF0`/`SOF1`) JPEGs (grayscale & YCbCr 4:4:4 / 4:2:2 / 4:2:0, restart markers, 8×8 IDCT) with zero C dependencies.
- **Real `image()` & `svg()` Layers:** Load PNG, JPEG, and EXR images (`fit="cover"|"contain"|"fill"`, `rx` rounded clip) and external or inline `<svg>` vector artwork seamlessly across CLI, MCP, and Desktop UI via `collect_load_paths`.
- **Linear-Light Mesh Gradients, Frosted Glass & Glows:** Added bicubic Catmull-Rom **`Paint.MeshGradient`** (`2×2`–`4×4` `mesh_colors`), multi-stop `grad_stops` (`linear`/`radial`/`conic`), **`LayerEffect.BackdropBlur`** (authentic frosted-glass cards), **`OuterGlow`**, **`InnerGlow`**, **`DropShadow`**, **`ClipMask`**, and dashed strokes (`dash`, `cap`, `join`).
- **Typography & Pathfinder Booleans (`pkg/zvector/src/pathops.blood`):** Added **`text_on_path`**, custom **`.ttf` font loading** (`font="path.ttf"`), **`text_path`** outline extraction, **`star`/`polygon`/`line`**, exact planar 2D curve booleans (**`punite`**, **`psub`**, **`pintersect`**, **`pxor`**), **`poffset`**, **`pexpand`** (stroke-to-fill outline), and **`prepeat_radial` / `prepeat_grid`**.
- **Showcase 7 (`examples/editorial-vector-poster/editorial.zs`):** `1280×720` editorial vector poster showcasing a `3×3` Catmull-Rom mesh gradient, frosted-glass floating card, inline SVG icon, Pathfinder compass emblem with outer glow, radial starburst, and curved `text_on_path` seal.

#### LightCraft Scene-Referred 32-bit Linear + OkLCh Color Grading (`pkg/zvector/src/grade.blood`, `zstudio.ir`, `zstudio.dsl`)
- **32-bit Linear & OkLCh Grading Engine (`grade(...)`):** Non-destructive per-layer or full-composition grading in linear float + Björn Ottosson OkLab/OkLCh: `exposure`, `contrast` (pivoted at 18% gray), `highlights`, `shadows`, `whites`, `blacks`, `clarity`, `sharpen`, `temp`, `tint`, skin-safe `vibrance`, `saturation`, **3-way OkLCh color wheels** (`lift`/`gamma`/`gain`), **8-band HSL mixer**, **1,024-entry Fritsch-Carlson monotone cubic tone curves**, **9 curated presets** (`cinematic`, `kodak_portra`, `fuji_velvia`, `noir`, `editorial`, `cyber_grade`, `warm_film`, `matte`), **resolution-independent physical film grain**, **optical halation**, **chromatic aberration**, **vignette**, and pure-Blood **`.cube` 3D LUT** trilinear parsing (`lut="film.cube"`).
- **Composable Local Masks (`mask_grade(...)`):** Non-destructive `linear`, `radial`, `luma`, and `color` range masks combinable via `add`, `sub`, and `intersect`.
- **Animated Grades & Non-Destructive Overrides:** Supports `anim("grade", ...)` keyframe tracks and live `comp(<name>).grade.*` overrides in `.zs.overrides.json`.
- **Showcase 8 (`examples/photo-color-studio/studio.zs`):** Medium-format Kodak Portra 400 editorial studio combining a brushed-brass & sapphire 3D cinema lens, frosted-glass callout card, 3-way OkLCh split-toning, halation, radial spotlight mask, vignette, and film grain.

#### Raster-to-SVG Image Tracing, 16-Core Parallel `zvector` & Vector PDF 1.7 Export
- **Pure-Blood Image-to-SVG Tracer (`pkg/zvector/src/trace.blood`):** Marching-squares contour extraction, Douglas-Peucker simplification, selective corner-preserving cubic Bezier fitting, and furthest-point k-means color quantization (`trace()` & `svg_trace()`). Directly extrudable into watertight 3D CAD via `VPath | extrude2d(...)`!
- **16-Core Parallel 2D Rasterization & Color Grading (`zvector.render_rgba_parallel` / `apply_color_grade_parallel`):** Parallelizes scanline AA, gradients, separable Gaussian/backdrop blurs, and 32-bit linear/OkLCh grading across all CPU cores (`editorial.zs` **4.49× faster** `2.47s → 0.55s`, `studio.zs` **2.48× faster** `1.56s → 0.63s`, bit-exact parity).
- **Pure-Blood Vector PDF 1.7 Export (`pkg/zvector/src/pdf.blood`):** Standards-compliant `%PDF-1.7` exporter with FlateDecode compression, native Bezier vector paths, Type 2/3 gradient shadings, `ClipMask`, vector glyph outlines, and RGB+SMask raster XObjects wired into CLI, MCP, and Desktop UI (18 pure-Blood export formats total).

#### Pro 2D / Photo Studio UI (`apps/zstudio-ui`)
- **Live GPU RGB + Luminance Histogram & `Color` Lab Tab (`C` / `--color`):** 64-bin overlapping R/G/B + Rec.709 luminance histogram cached per frame, preset switcher, and 8 non-destructive LightCraft sliders (`Exposure`, `Contrast`, `Temp`, `Saturation`, `Vibrance`, `Vignette`, `Film Grain`, `Halation`).
- **Draggable Before / After Split Compare (`\` / `--split`):** Instant `< 1 ms` live wipe comparing raw (`skip_comp_grade: true`) vs graded output with centered `< >` drag handle and `BEFORE`/`AFTER` badges.
- **Instant 2D Canvas Pan & Zoom + Expanded Quick Export:** Smooth bilinear 2D scroll-zoom (`1×–6×`), drag-pan, `R`/`Home` reset, pure-2D artboard telemetry pill, and context-aware `PNG` / `JPG` / `SVG` / `PDF` (+ `GLB` / `STEP` / `STL`) export cycler.

### 🔧 Improvements

- Expanded the pure-Blood automated test suite from 160 to **183 passing tests** (`0 failed`) while keeping `blood lint` at zero warnings / zero new advice, `core_spec() <= 2,400` chars, and `zstudio-mcp` 5-tool schema at `3,140` chars (`<= 4,400`).

---

## [0.0.3] — 2026-12-28

**60 FPS Multi-Core Parallel Rendering, True 360°×360° Free Orbit, Blender + Sculta Pro Studio UX, Per-Part 3D Animation & Interactive Dopesheet** — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all engine packages.

### ✨ New Features

#### 16-Core Parallel Rendering & 60 FPS Smooth Studio Pipeline (`zcad`, `zstudio.ir`, `zstudio-ui`, `zstudio-cli`)
- **Lock-Free Multi-Core Parallel Rasterizer (`zcad.render_camera_parallel` / `render_studio_parallel`):** Parallelizes skybox, Pass 1 opaque shading, 12-tap bilateral SSAO, Pass 2 transmissive glass, and AgX tonemap/dither across all CPU cores via `std.tasks.par_for_chunks_mut` while preserving `caps: []` and pixel parity (`max_rgba_diff <= 1`). Delivers **9 ms (~111 FPS)** interactive PBR+PMREM (`640×360`), **17 ms (~59 FPS)** interactive Voronoi ZSL+glass, and **~214–363 ms** full `1280×720` `2×2` SSAA Studio HD (**4.2×–7.6× speedup**).
- **Ultra-Fast Interactive `fast_preview`:** Flat `O(V+F)` smooth vertex normals, analytic ground fade, `2×2` block skybox sampling, single-tap glass refraction, bump-skipping ZSL fast path (`eval_zsl_graph_with`), and `0.5×` (`640×360`) scaled `Comp2D` interactive compositing (`zstudio.ir.render_frame_parallel` with cached `EnvMap`).
- **60 FPS Input Coalescing, Camera Damping & Debounced HD Settle:** Burst mouse-drag, scroll-wheel, material/parametric slider, and timeline scrub events coalesce to at most 1 fast parallel preview frame per UI turn, paired with Blender/Three.js exponential camera damping, shortest-arc 360° glides (`SmoothTick` at `16 ms` only while active, `0%` idle CPU), and automatic debounced crisp `1280×720` Studio HD settle.

#### Blender + Sculta Pro Studio UI/UX (`zstudio-ui`, `zcad`)
- **Interactive Blender 3D Axis Orientation Gizmo:** Live depth-sorted RGB `X`/`Y`/`Z` sphere gizmo floating in the top-right viewport corner — click any axis (`+X`/`-X`/`+Y`/`-Y`/`+Z`/`-Z`) for a smooth orthographic snap, or drag directly on the gizmo to orbit 360°.
- **Blender Shading Modes & Viewport Tools:** Added sculptural **`Clay` MatCap** (`RenderMode.Clay`, cycle all 4 modes with `Z`), **`Bottom` preset (`B`/`7`)** with unobstructed under-floor viewing (`eye.z <= floor_z`), **Focus Selected (`F` / double-click)**, **Isolate / Local View (`/`)**, **360° Turntable Auto-Spin (`T`)**, and toggleable **Sculta Telemetry HUD (`H`)**.
- **Sculta Studio Inspector & Multi-Format Export:** Spring-animated right sidebar (`motion.SETTLE`) with selected-part **engineering metrics** (`Size`, `Vol`, `Faces`, `WT ok` / `NM`), inline `Focus`/`Isolate` icons, **live parametric `doc.params` sliders** that re-evaluate `.zs` geometry non-destructively, and a topbar **Export Format cycler** (`PNG` / `GLB` / `STEP` / `STL` / `SVG`).

#### Per-Part 3D Animation, Rich Penner Easings & Blender Dopesheet (`zmotion`, `zstudio.ir`, `zstudio.dsl`, `zstudio-ui`)
- **Per-Part 3D Transform & Material Animation:** Animate any named 3D solid right inside `seq` blocks (`anim("halo_gold", "rot_z", 0, 180, ease="in_out_sine")`) across `rot_x/y/z`, `move_x/y/z`, `scale*`, `metallic`, `roughness`, `clearcoat`, `emissive_strength`, and `transmission` pivoted cleanly around each part's center. Upgraded `examples/cyber-shader-studio/cyber.zs` so the gold halo, dispersive glass ring, and hovering Voronoi orb animate live in 3D.
- **Rich Easings & Multi-Keyframe Tracks:** Added `in_out_sine`, `out_back`, `in_out_back`, `out_elastic`, `out_bounce`, `spring`, and `bezier(x1,y1,x2,y2)` to `zmotion.Easing` and `.zs`, plus `yoyo=true`, `repeat=N`, `keys=[[t, v], ...]`, and non-destructive track merging in `anim(...)`.
- **Blender Keyframe Ruler, Expandable Dopesheet (`D` / `--dopesheet`) & RAM Frame Cache:** Custom canvas scrubber with sequence spans, **amber keyframe diamonds (`◆`)**, **sky-blue RAM cache ticks**, `Prev/Next Keyframe` jump buttons, `Loop` / `PingPong` / `Once` modes, `0.5× / 1× / 2×` speed pill, and an expandable multi-track Dopesheet drawer backed by instant RAM playback caching.

### 🔧 Improvements

- Eliminated all per-paint `zcad.verify_manifold`, scene-cloning, PMREM-rebuilding, and timeline-recomputation overhead inside `zstudio-ui` via revision-keyed O(1) caches (Vulkan GPU submit `p50 ~0.4–0.6 ms`).
- Wired CLI `--mode clay|wireframe|section` into `comp` frame rendering via `render_frame_parallel`.
- Expanded the pure-Blood automated test suite from 147 to **160 passing tests** covering parallel pixel parity, real `ui.Scene.input_with` pointer capture, 360°×360° pole wrapping, input coalescing, smooth damping, O(1) caches, per-part 3D animation, Penner easings, and multi-format export.

### 🐛 Fixes

- **Fixed broken 360° mouse orbit in `zstudio-ui`:** Moved `v.on_input(...)` immediately after `vp_frame` closes (previously called inside the open container before a child closed, which is a no-op in Blood `pkg/ui`).
- **Fixed vertical `±85°` gimbal clamp & `Comp2D` orbit lock:** Replaced clamped Euler camera math in `zcad.orbit_camera` with a singularity-free orthonormal basis (`right = (-sin yaw, cos yaw, 0)`, `cam_up = cross(right, fwd)`), added intuitive horizontal drag inversion when upside-down (`cos(pitch) < 0`), enabled live 360° orbiting directly inside `Comp2D` scenes containing `stage3d`, and seeded drag angles from the active preset to prevent view jumps.
- Fixed scroll-wheel and slider freezes caused by synchronous full-HD `1280×720` re-renders on every pointer/wheel event.

---

## [0.0.2] — 2026-12-28

Major **Three.js+-class 3D graphics, lighting, procedural shader, and interactive Studio UI** upgrade — still **100% pure native Blood (`0.0.24`)** with zero external runtime binaries and `caps: []` across all engine packages.

### ✨ New Features

#### Next-Generation PBR Materials, Optical Glass & Post-Processing (`zcad`)
- **AgX Filmic Tone Mapping:** Upgraded studio tone mapping to modern **AgX** (with punchy highlight desaturation and crisp midtone separation), preserving rich saturation in specular highlights and emissive blooms.
- **`MeshPhysical` Multi-Layer BSDF:** Added physically based **Clearcoat** (`clearcoat`, `clearcoat_roughness`), **Anisotropy** (`anisotropy`, `anisotropy_rot`), thin-film **Iridescence** (`iridescence`, `iridescence_ior`), **Sheen** (`sheen`, `sheen_roughness`), and optical **Transmission** (`transmission`, `ior`, `thickness`, `attenuation_color`, `dispersion`).
- **2-Pass Screen-Space Refractive Glass & Smooth Normals:** Closed transmissive solids refract the opaque studio scene with **Beer-Lambert volumetric absorption**, **chromatic RGB dispersion**, AR-coated dielectric Fresnel reflections, opaque-first SSAO separation (eliminating lens haze), and **smooth interpolated crease-angle corner normals** for liquid-smooth curved glass and lenses.
- **Procedural Triplanar PBR Textures:** Built-in seamless 3D triplanar materials in pure Blood — `brushed` metal, `carbon` twill fiber weave, `knurled` diamond grip, wood `grain`, and veined `marble` — driving per-pixel albedo, roughness, and bump normals without UV seams.
- **Dual-Kawase HDR Bloom, Glossy Floor Reflections & Macro DoF:** Multi-level downsample/upsample HDR bloom around emissive veins and hot specular glints, planar glossy studio floor reflections with roughness-softened falloff, and optional depth-of-field blur.

#### PMREM HDRI Environments, Scene Lights & Atmospheric Fog (`zcad`, `zstudio.ir`, `zstudio.dsl`)
- **5-Level Mipmapped PMREM HDRI System:** Pre-filtered studio environment maps with 5 built-in presets (`studio`, `lighttent`, `showroom`, `sunset`, `cyber`) plus pure-Blood **`.hdr` (Radiance RGBE)** and **`.exr` (OpenEXR)** equirectangular decoders, rotatable skybox backgrounds, and skybox blur (`env(...)` in `.zs` and `--env` in CLI).
- **Physical Scene Lights & Atmospheric Fog:** Added explicit `Directional`, `Point`, `Spot`, and Karis-area **`RectAreaLight`** sources (`light(...)`), plus linear-HDR distance & height atmospheric **`fog(...)`**.

#### ZSL Composable Procedural Node Shaders & Animated 3D Flythroughs (`zcad`, `zstudio.ir`, `zstudio.dsl`)
- **ZSL Procedural Shader Graphs (`pkg/zcad/src/shader_node.blood`):** Node-based procedural shader DAG (19 node kinds) supporting 3D Worley **`voronoi`** (F1 + crisp cell edges), multi-octave FBM **`noise3d`**, view-dependent **`fresnel`**, **`wave`**, **`grad`**, **`stripes`**, **`checker`**, **`shader_time`**, **`mix`**, **`smoothstep`**, **`invert`**, tangent-projected 3D bump perturbation, and a **`zsl_to_wgsl`** WGSL code generator. Attach directly in `.zs` via `| shader(...)`.
- **Animated 3D Camera & Scene Flythroughs (`anim(...)`):** Keyframe animation tracks inside `comp`/`seq` blocks for `camera_yaw`, `camera_pitch`, `camera_zoom`, `camera_pan_x`, `camera_pan_y`, `env_rot`, `section_z`, `bloom`, and `shader_time`.
- **New Flagship Showcase (`examples/cyber-shader-studio/cyber.zs`):** Cyber HDRI studio scene featuring a glowing animated Voronoi/Fresnel ZSL shader orb, liquid-smooth dispersive glass outer ring, brushed gold halo, chamfered carbon-fiber plinth, cyan `RectArea` + magenta `Point` lighting, fog, and animated 3D camera orbit.

#### Batched WGSL GPU Render Graph & Interactive Studio UI (`zstudio.gpu`, `zstudio-ui`)
- **2-Pass BatchedMesh WGSL PBR/PMREM/AgX Render Graph:** Full WGSL shader pipeline (`pkg/zstudio/gpu`) with batched mesh draws, PMREM IBL, AgX + Dual-Kawase Bloom post-pass, and verified zero-leak linear handle management.
- **Interactive 3D Viewport & Studio Controls (`zstudio-ui`):**
  - **`fast_preview` Orbit Mode:** Fast 1× HDR interactive rendering during mouse drag, snapping automatically to full `2×2` SSAA + SSAO + Bloom on release.
  - **Click-to-Select 3D Part Picking:** Click directly on any 3D solid in the viewport to select and inspect its material & parameters.
  - **Live HDRI Switcher & Clearcoat Inspector:** Press `E` (or click the topbar environment pill) to cycle HDRI studio environments live, and tune material `Clearcoat` non-destructively in the inspector.

### 🔧 Improvements

- Upgraded existing showcases (`watch.zs`, `drone.zs`, `sculpt.zs`) with brushed titanium, crystal-clear sapphire glass, woven carbon fiber, knurled gold, and procedural marble materials.
- Expanded the pure-Blood automated test suite from 133 to **147 passing tests** covering `MeshPhysical`, AgX, HDRI/PMREM `.hdr`/`.exr` decoding, WGSL GPU pipelines, ZSL node graphs, `zsl_to_wgsl`, and animated 3D camera tracks.
- Preserved strict agent token budgets (`core_spec() <= 2,400` chars, 5-tool MCP schema `<= 4,400` chars) and zero-FFI `caps: []` purity across every library package.

### 🐛 Fixes

- Fixed sapphire watch crystal haze and missing under-glass gear SSAO by running opaque SSAO before Pass 2 glass refraction and skipping back-faces on closed transmissive solids.
- Fixed discrete facet banding on curved refractive glass rings by interpolating smooth crease-angle corner normals in Pass 2 glass shading.

---

## [0.0.1] — 2026-12-28

Initial public release of **ZStudio** — a **100% pure-Blood (`0.0.24`)**, zero-external-binary creative studio engine uniting 2D vector graphics, typography, motion timelines, audio synthesis, lossless video export, watertight 3D/CAD modeling, a live native Vulkan desktop Studio UI, a unified CLI, and a compact 5-tool MCP server for AI agents.

### ✨ New Features

#### Core Pure-Blood Engine Packages (`caps: []`, Zero FFI)
- **`zlayout`** — Deterministic Flexbox & CSS Grid layout engine with overflow tracking and dirty-subtree invalidation.
- **`zfont`** — Pure-Blood TrueType (`glyf`/`loca`/`cmap`) parser, outline extraction, kinetic text splitting (`words`, `lines`, `chars`), embedded fallback font with typographic symbols (`·`, `•`, `—`, `–`, `°`, `×`), and analytical AA/SDF/MSDF rasterization.
- **`zmedia`** — 16-format pure-Blood media & DSP suite: PNG, APNG, GIF89a, Linear EXR, WAV, FLAC, RFC 9043 FFV1 v3 lossless video, Matroska `.mkv` (FFV1 v3 + PCM16 audio), JPEG, ISOBMFF MJPEG-in-MP4, FFT beat/onset detection, and ITU-R BS.1770-4 / EBU R128 loudness measurement.
- **`zvector`** — 2D analytical anti-aliased rasterizer supporting solid/linear/radial/conic gradients, rounded rectangles, strokes, blend modes (`normal`, `multiply`, `screen`, `overlay`, `add`, alpha/luma mattes), SVG import/export, shape morphing, line draw, and Lottie JSON export.
- **`zmotion`** — Rational-tick anchored timeline DAG (`after`, `with`, `beat`, `at`), springs, stagger grids, additive tracks, `BRAND.md` design tokens, and 16 built-in `SHOTBOOK` motion choreography recipes.
- **`zstudio.ir` & `zstudio.gpu`** — Unified 2D+3D Scene/Timeline IR, non-destructive `.zs.overrides.json` patch layer, transactional Copy-on-Write Command Bus (`checkpoint`, `rollback`, `undo`, `redo`, `reset`), atomic JSON journaling, static pre-render linter, and WGSL GPU render-graph backend with deterministic CPU fallback.

#### Watertight 3D/CAD Modeling Kernel (`zcad`)
- **Solid Primitives & Parametric Modeling:** `box`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear` (involute), `thread` (helical), `extrude2d`, `revolve`, `loft`, `arc_tube`, `tube`, `sheet`, and `text3d`.
- **General Polyhedral Operations & Mesh Healing:**
  - Watertight general polyhedral edge `bevel()` with rational quadratic circular-arc profiles on any solid (cylinders, pipes, extrusions, and post-boolean geometry).
  - Topology-preserving `repair()` mesh healer (vertex welding, duplicate cancellation, non-manifold pruning, T-junction splitting, Newell-plane boundary loop capping).
  - Coplanar-hardened multi-pass batch CSG (`add`, `cut`, `intersect`) with sub-micron stabilization.
  - $C^2$ smooth SDF booleans (`smooth_add`, `smooth_cut`, `smooth_intersect`), isotropic voxel `remesh()`, and exact watertight plane `bisect()` using BVH ray-parity sign, 6-tet Marching Tetrahedra, 2-step Newton `f(p) = 0` surface projection, and fold-safe Taubin smoothing.
  - Surface & topology modifiers: `shell`, `solidify`, `extrude`, `inset`, `subsurf`, `decimate`, `pivot`, `deform` (`bend`, `twist`, `taper`, `curve`, `lattice`), `smooth(angle)`, `flat()`, `unwrap()`, `vcolor(...)`, and per-face `mat(..., faces=...)`.
- **Shared 2D Parametric Sketch Engine & Curves:**
  - `rect2d`, `circle2d`, `ellipse2d`, `slot2d`, `regpoly2d`, `move2d`, `rot2d`, `scale2d`, `fillet2d`, `chamfer2d`, `offset2d`, and planar 2D booleans (`union2d`, `cut2d`, `intersect2d`) powering both 3D `extrude2d` and 2D vector `path(poly=...)`.
  - Arbitrary-degree De Casteljau `bezier` and clamped uniform Cox-de Boor `nurbs` (2D & 3D) plus rotation-minimizing parallel-transport `sweep`.
- **Pure-Blood CAD I/O & Post-Boolean Analytic STEP AP214:**
  - Export to `.glb` (with PBR materials, `KHR_materials_emissive_strength`, `TEXCOORD_0`, `COLOR_0`), binary `.stl`, `.obj`, pure-Blood ZIP `.3mf`, 4-view dimensioned `.svg` engineering blueprints, and ISO 10303-21 `.step` AP214/AP242 with post-boolean analytic surface lifting (`CYLINDRICAL_SURFACE`, `CONICAL_SURFACE`, `SPHERICAL_SURFACE`, and merged planar faces with inner `FACE_BOUND` hole loops).
  - Pure-Blood mesh importer (`load("*.stl|*.obj|*.glb")`) wired across CLI, MCP, and Desktop UI while preserving `caps: []` in `pkg/*`.
- **Exact 4-State Contact Graph & Craftsmanship Lint:**
  - BVH triangle-level contact classification (`Intersecting`, `Contact`, `NearGap`, `Disjoint`), `clearance(a, b)`, `section(part, z)`, and craftsmanship lint checks (`NON_MANIFOLD_SOLID`, `DEGENERATE_SOLID`, `THIN_FEATURE`, and volumetric `SOLID_OVERLAP` without hollow-cavity false positives).

#### Studio PBR 3D Renderer
- **Linear HDR `2×2` SSAA Pipeline:** True linear HDR supersampling with ACES filmic tone mapping, sRGB conversion, and `4×4` Bayer ordered micro-dithering.
- **High-Contrast Studio Softbox IBL & Shadows:** Split twin angled studio strip softboxes, rear rim strip, Karis/Unreal split-sum `EnvBRDFApprox`, 5-tap roughness-convolved specular IBL, tight-fitted `768×768` shadow map with 16-tap rotated Vogel-disk PCF soft penumbras, 12-tap bilateral-blurred Screen-Space Ambient Occlusion (SSAO), and a grounded cyclorama floor with directional cast shadows + Gaussian contact shadows.
- **Diagnostic Modes & Framing:** `Shaded`, `Wireframe`, and `Section` cutaway modes, alpha-transparent `stage3d(..., transparent=true)` compositing over 2D layers, exact 8-corner projected bounding-box tight camera framing, and spherical `orbit_camera`.

#### Compact `.zs` DSL, Native CLI, 5-Tool MCP Server & Native Vulkan Desktop UI
- **`.zs` Pipe & Block DSL (`zstudio.dsl`):** Inline primitive placement (`at=`, `z0=`, `rot=`), list-of-solids auto-union, macros (`def`), list comprehensions, `inst(...)`, `group(...)`, audio `tone(...)` synthesis, `<= 2,400`-char `core_spec()`, topic specs, and formal GBNF grammar.
- **Unified Native CLI (`target/zstudio`):** `eval`, `render` (default HD `1280×720`, `--width`/`--height`/`--size`, `--view`, `--mode`, `--transparent`, `--frames`), `inspect` (with exact 4-state contacts, `--pick`, `--clearance`, `--section`, `--json`), `lint --strict`, `tx`, `spec`, `recipes`, and `studio`.
- **5-Tool Stdio MCP Server (`target/zstudio-mcp`):** `eval`, `inspect`, `tx`, `lint`, `export` (total schema strictly `<= 4,400` chars) with transactional strict rollback, delta-first compact responses collapsing unchanged healthy parts, per-export `sync: stale (...)` tracking, and incremental multi-turn solid persistence.
- **Live Native Desktop Studio UI (`target/zstudio-ui`):** Minimal shadcn/ui Zinc Dark desktop app over Blood `pkg/ui` + Linux `wgpu-native v29` Vulkan renderer with custom GPU-drawn vector icons, interactive 3D mouse orbit/pan/zoom (`W`/`X`/`R` diagnostic modes + `Section Z` slider), fast `720×405` drag / crisp `1280×720` rest rendering, non-destructive `.zs.overrides.json` inspector, live file watching, read-only `--player` mode, and headless `--screenshot` / `--headless-render`.
- **Real-World Showcase Suite (`examples/`):** Mechanical watch movement & bezel (`mechanical-watch`), 2D sketch-boolean CNC quadcopter CAD (`drone-frame-cad`), organic $C^2$ SDF + Bezier sweep sculpture (`organic-sculpt-studio`), hybrid 2D+3D gyroscope poster (`audio-visualizer-poster`), 4-scene product launch video (`product-launch-video`), plus `kinetic-promo`, `svg-morph-diagram`, `cad-gearbox`, and `hybrid-product-film`.

### 🔧 Improvements

- Automatic crease-angle smooth shading (`smooth_angle_deg`) across curved bevels (`segs >= 2`), extrusions, sweeps, lofts, tubes, subdivision, and SDF meshes while keeping 90° CAD edges razor sharp.
- Added Linux `wgpu-native v29` build helper (`scripts/build-ui-linux.sh`) and responsive stage layout in `zstudio-ui`.
- Eliminated redundant per-frame static linting and double startup renders during playback in `zstudio-ui`.

### 🐛 Fixes

- Fixed UTF-8 `std.text.Builder.push_byte` traps across DSL lexer/formatter, SVG exporter, CLI, and UI by switching to UTF-8-safe byte buffers.
- Fixed multiline pipe continuation (`\n | stage(...)`) parsing in `.zs` scripts.
- Fixed infinite retry loop in `zstudio-ui` when launched without a native window backend (exits cleanly with code `2`).
- Fixed SDF sign-flip spikes in chained smooth booleans by replacing local pseudonormals with exact BVH ray-parity inside/outside queries and fold-safe Taubin smoothing.
- Fixed false-positive `SOLID_OVERLAP` lint warnings on hollow cavities and flush-seated parts by switching from bounding-box overlap to exact triangle-level 4-state contact classification.
- Fixed analytic STEP revolve face sense orientation and edge-loop tracing on post-boolean meshes.
