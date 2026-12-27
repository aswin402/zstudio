# ZStudio Wave 4 (Native Desktop Studio, GPU Backend & MKV/FFV1) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Deliver Wave 4 of ZStudio v0.1: a pure-Blood Matroska `.mkv` (FFV1 + PCM) container in `pkg/zmedia`, a `caps: []` GPU render-graph & resource-cache backend in `pkg/zstudio/gpu` over official Blood `pkg/gpu`, a live-reloading native desktop Studio + read-only player in `apps/zstudio-ui` over official Blood `pkg/ui`, `pkg/ui.app`, and `pkg/watch`, plus CLI/docs/release polish for v0.1.0.

**Architecture:** All 6 community libraries (`pkg/z*`) plus `pkg/zstudio/{ir,dsl,gpu}` remain strictly `caps: []` and zero-FFI. `pkg/zstudio/gpu` binds official Blood `gpu.Gpu` linear handles, WGSL shader sources, LRU resource caching, and device-loss recovery with deterministic CPU parity under `gpu.Gpu.Sim`. `apps/zstudio-ui` isolates `allow_ffi: true` and `allow_callbacks: ["blood_ui_live_relayout_cb"]` strictly in its host binary manifest, renders live frames through `zstudio.ir.render_frame` / `zcad.render_studio` uploaded via `ui.Window.upload_image`/`replace_image`, watches project files via `pkg/watch` with self-write suppression, and dispatches every edit exclusively through `zstudio.ir.TxSession` into `.zs.overrides.json` without mutating `.zs`.

**Tech Stack:** Blood `0.0.24`, official Blood packages (`ui`, `ui.app`, `watch`, `gpu`), existing pure-Blood workspace (`zlayout`, `zfont`, `zmedia`, `zvector`, `zcad`, `zmotion`, `zstudio.ir`, `zstudio.dsl`).

**Spec:** `docs/superpowers/specs/2026-12-27-zstudio-design.md`

## Global Constraints

- Blood toolchain pinned to `toolchain: "0.0.24"` in `workspace.blood`; MIT license; zero external runtime binaries (no FFmpeg/Chromium/Node.js).
- Every library package under `pkg/*` (including `pkg/zstudio/gpu`) MUST declare `caps: []`, zero C FFI, zero `dbg(...)`, no `pub fn main()`, no `/* */` comments, no `let mut`, and use `std.OrderedMap` (never `std.SecureMap` in `caps: []`).
- `allow_ffi: true` and `allow_callbacks: ["blood_ui_live_relayout_cb"]` MUST be isolated strictly to `apps/zstudio-ui` (and its root `Grant { via: ["watch", "walk"], caps: [.Env, .Fs], allow_ffi: true }` in `workspace.blood`).
- Visual edits in `apps/zstudio-ui` MUST write non-destructively to `.zs.overrides.json` via `zstudio.ir.TxSession` and NEVER overwrite or flatten `.zs`.
- `zstudio-mcp` stays strictly at 5 tools (`<= 4,400` chars) and `zstudio.dsl.core_spec()` stays `<= 2,400` chars.
- Final workspace gate: `blood check` (`ok`), `blood lint` (0 errors, 0 warnings), `blood test` (100% pass), `blood build` succeeds for `target/zstudio`, `target/zstudio-mcp`, and `target/zstudio-ui`.

## Review Focus

1. **Studio self-reload loop on override save:** Writing `.zs.overrides.json` from the Inspector triggers a filesystem event via `pkg/watch`; Studio MUST compare content hash / write-generation and suppress self-reloads while still reloading genuine external edits immediately.
2. **External edit with invalid `.zs` syntax:** While Studio is live-reloading, an agent/human saving a half-typed `.zs` file MUST NOT crash or blank the current viewport — Studio keeps the last valid `TxSession` visible and surfaces the exact line:col parse error in the status/lint banner.
3. **GPU device-loss & linear handle leaks:** If `gpu.Gpu` raises `Error` mid-frame or loses device (`device_gen()` increments), `pkg/zstudio/gpu` MUST consume/destroy every allocated linear `Buffer`/`Texture`/`Shader`/`Pipeline`/`BindGroup`/`Encoder`/`CommandBuffer` cleanly (`SimGpuTape.live_*() == 0`) and re-initialize on recovery without trapping.
4. **Read-only player isolation:** `apps/zstudio-ui`'s read-only player mode (`--player` / `draw_player`) MUST expose zero override-save, undo, or file-mutation controls and remain decoupled from `std.sys.Fs` write paths.
5. **Matroska `.mkv` EBML/FFV1 spec validity:** `zmedia.encode_mkv_ffv1` MUST reject empty frames, mismatched dimensions, or zero FPS cleanly, emit valid EBML VINT sizes + `V_FFV1` CodecPrivate configuration record + Cluster SimpleBlocks, and parse cleanly with external `ffprobe`.

---

### Task 1: Pure-Blood Matroska `.mkv` (FFV1 + PCM) Muxer in `pkg/zmedia` + CLI/MCP Export

**Files:**
- Create: `pkg/zmedia/src/mkv.blood`
- Modify: `pkg/zmedia/src/ffv1.blood` (expose helper `ffv1_config_record_bytes()` and slice-only payload `ffv1_encode_slice_packet(img)` alongside existing `encode_ffv1_frame` so `V_FFV1` CodecPrivate and Cluster frame packets follow Matroska/RFC 9043!)
- Modify: `pkg/zmedia/src/lib.blood` (re-export `MkvOptions`, `encode_mkv_ffv1`)
- Modify: `pkg/zmedia/src/media_tests.blood`
- Modify: `apps/zstudio-cli/src/main.blood` (add `.mkv` branch in `export_output`)
- Modify: `apps/zstudio-mcp/src/server.blood` (add `.mkv` branch in `export_single_path`)

**Interfaces:**
- Produces in `zmedia`:
  - `pub struct MkvOptions { pub fps_num: u32 = 30, pub fps_den: u32 = 1 }`
  - `pub fn encode_mkv_ffv1(frames: [ImageRgba], audio: Option<AudioBuffer>, options: MkvOptions) -> Vec<u8> fails { Error }`
- Consumes: `zmedia.ImageRgba`, `zmedia.AudioBuffer`, `zmedia.encode_ffv1_frame`, `zmedia.validate_rgba`, `zmedia.validate_audio`.

- [ ] **Step 1: Write failing tests in `pkg/zmedia/src/media_tests.blood`**
  - Test `mkv ffv1 muxes valid ebml header tracks and clusters`: encode 3 RGBA frames (16×16) + stereo PCM16 audio into `encode_mkv_ffv1`, assert EBML magic `[0x1A, 0x45, 0xDF, 0xA3]`, `"matroska"` DocType, `"V_FFV1"`, `"A_PCM/INT/LIT"`, and cluster element ID `[0x1F, 0x43, 0xB6, 0x75]`.
  - Test `mkv ffv1 rejects empty sequence mismatched dims and zero fps`: assert `.EmptySequence`, `.InvalidDimensions`, and `.InvalidParameter`.
- [ ] **Step 2: Implement `pkg/zmedia/src/mkv.blood` and expose FFV1 CodecPrivate/slice helpers in `pkg/zmedia/src/ffv1.blood`**
  - Implement exact EBML VINT encoding (`ebml_vint_size`, `ebml_element`, `ebml_u64`, `ebml_f64`, `ebml_str`, `ebml_bytes`).
  - Write `EBML` Header (`DocType = "matroska"`, `DocTypeVersion = 4`, `DocTypeReadVersion = 2`).
  - Write `Segment` (`0x18538067`):
    - `Info` (`0x1549A966`): `TimestampScale = 1_000_000` (1 ms), `MuxingApp = "zmedia"`, `WritingApp = "zstudio"`, `Duration` (f64 ms).
    - `Tracks` (`0x1654AE6B`):
      - Track 1 (`TrackType = 1` video): `CodecID = "V_FFV1"`, `CodecPrivate = ffv1_config_record_bytes()`, `DefaultDuration = frame_dur_ns`, `Video { PixelWidth, PixelHeight }`.
      - Optional Track 2 (`TrackType = 2` audio): `CodecID = "A_PCM/INT/LIT"`, `Audio { SamplingFrequency, Channels, BitDepth = 16 }`.
    - `Cluster` (`0x1F43B675`): `Timestamp = 0`, `SimpleBlock` (`0xA3`) per video frame (track `0x81`, relative timestamp `i16_be`, flags `0x80` keyframe, FFV1 slice packet payload), and PCM16 LE audio SimpleBlock(s) (`0x82`) chunked to <= 16 KB per block so timestamps stay within `i16` range.
  - Note: Keep `encode_ffv1_frame` 100% backwards-compatible for existing tests; also verify FFV1 v3 CodecPrivate & slice payload format against `ffprobe`/`ffmpeg`!
- [ ] **Step 3: Wire `.mkv` export in `apps/zstudio-cli/src/main.blood` and `apps/zstudio-mcp/src/server.blood`**
  - Dispatch `lower.ends_with(".mkv")` to `render_frames_seq` / `render_frames_for_export` + `zmedia.encode_mkv_ffv1(frames.view_of(), audio_opt, zmedia.MkvOptions { fps_num: fps.num, fps_den: fps.den })`.
- [ ] **Step 4: Run `blood test -k mkv` and validate an exported `.mkv` with `ffprobe`**
  - Run: `blood test && blood build apps/zstudio-cli -o target/zstudio` and `./target/zstudio render examples/kinetic-promo/promo.zs --frames 0..4 --out out/wave4_check/promo.mkv && ffprobe -v error -show_streams -show_format out/wave4_check/promo.mkv`.
- [ ] **Step 5: Commit**
  - `git add pkg/zmedia apps/zstudio-cli apps/zstudio-mcp && git commit -m "feat(zmedia): add pure-Blood Matroska MKV (FFV1 + PCM) container and CLI/MCP export"`

---

### Task 2: `pkg/zstudio/gpu` — Pure-Blood GPU Render-Graph Backend & Resource Cache (`caps: []`)

**Files:**
- Create: `pkg/zstudio/gpu/package.blood`
- Create: `pkg/zstudio/gpu/src/lib.blood`
- Create: `pkg/zstudio/gpu/src/shaders.blood` (WGSL vertex/fragment shaders for 3D PBR MRT pass & 2D layer composite pass)
- Create: `pkg/zstudio/gpu/src/pipeline.blood` (`GpuBackend`, `GpuRenderOptions`, `GpuFrameStats`, `GpuError`, resource cache via `gpu.LruIndex`/`gpu.CacheHeader`, `gpu.LeaseTracker`, device-loss recovery, and CPU parity verification)
- Create: `pkg/zstudio/gpu/src/gpu_tests.blood`
- Modify: `workspace.blood` (add `"pkg/zstudio/gpu"` to `members`)

**Interfaces:**
- Consumes:
  - Official `gpu` (`gpu.Gpu`, `gpu.SimGpuTape`, `gpu.BufferDesc`, `gpu.TextureDesc`, `gpu.RenderPipelineDesc`, `gpu.RowLayout`, `gpu.CacheHeader`, `gpu.CacheKey`, `gpu.LruIndex`, `gpu.LeaseTracker`, `gpu.DeviceBox`).
  - `zstudio.ir` (`Document`, `RenderResult`, `render_frame`), `zcad` (`Scene3D`, `ViewPreset`, `render_studio`), `zmedia` (`ImageRgba`), `zmotion` (`Tick`).
- Produces in `zstudio.gpu`:
  - `pub enum GpuErrorKind { DeviceLost, InvalidDimensions, AllocationFailed, PipelineFailed, EvalFailed }`
  - `pub struct GpuError { pub kind: GpuErrorKind, pub detail: str }`
  - `pub struct GpuRenderOptions { pub strict_cpu: bool = false, pub allow_fallback: bool = true, pub max_cache_bytes: u64 = 67_108_864 }`
  - `pub struct GpuFrameStats { pub device_gen: u64, pub draw_calls: u32, pub uploaded_bytes: u64, pub cache_hits: u32, pub cache_misses: u32, pub used_cpu_fallback: bool }`
  - `pub struct GpuRenderOutput { pub result: zstudio.ir.RenderResult, pub stats: GpuFrameStats }`
  - `pub struct GpuRenderer` (`GpuRenderer.new(max_cache_bytes: u64) -> GpuRenderer`)
  - `pub fn GpuRenderer.render_frame(mut r: GpuRenderer, doc: zstudio.ir.Document, comp_name: str, tick: zmotion.Tick, include_svg: bool, opts: GpuRenderOptions) -> GpuRenderOutput needs { gpu.Gpu } fails { GpuError }`
  - `pub fn GpuRenderer.render_studio(mut r: GpuRenderer, scene: zcad.Scene3D, width: u32, height: u32, view: zcad.ViewPreset, opts: GpuRenderOptions) -> (zcad.FrameMrt, GpuFrameStats) needs { gpu.Gpu } fails { GpuError }`
  - `pub fn max_channel_diff_u8(a: zmedia.ImageRgba, b: zmedia.ImageRgba) -> u8`

- [ ] **Step 1: Add `pkg/zstudio/gpu/package.blood` and register in `workspace.blood`**
  - Declare `name: "zstudio.gpu"`, `caps: []`, `deps: [Dep { name: "gpu", source: .Blood }, Dep { name: "zstudio.ir", caps: [] }, Dep { name: "zcad", caps: [] }, Dep { name: "zmedia", caps: [] }, Dep { name: "zmotion", caps: [] }]`.
  - Lock offline (`blood pkg lock --offline`).
- [ ] **Step 2: Write WGSL shader sources & cache header helpers in `pkg/zstudio/gpu/src/shaders.blood`**
  - Provide valid WGSL shader strings `PBR_MRT_WGSL` and `COMPOSITE_2D_WGSL` plus `shader_cache_header(device_gen: u64, wgsl: [u8]) -> gpu.CacheHeader`.
- [ ] **Step 3: Implement `GpuRenderer` in `pkg/zstudio/gpu/src/pipeline.blood` and re-export in `lib.blood`**
  - Track `device_gen: u64`, `cache: gpu.LruIndex`, `leases: gpu.LeaseTracker`, and `cache_hits`/`cache_misses`.
  - When `opts.strict_cpu` is true, bypass GPU passes and return exact deterministic `zstudio.ir.render_frame` / `zcad.render_studio` (`used_cpu_fallback = true`).
  - When GPU path runs:
    - Detect `gpu.Gpu.device_gen() != r.device_gen`; on mismatch, call `r.leases.retire_device(r.device_gen)`, `r.cache.clear()`, and update `r.device_gen`.
    - Compute deterministic frame RGBA via reference evaluator, allocate aligned staging `Buffer` (`gpu.RowLayout.new(w, h, 4, 256)`), `Texture` (`Rgba8Unorm`), WGSL `Shader`, `RenderPipeline`, `BindGroup`, `Encoder`, `copy_buf_to_tex`, `RenderPass` (`set_render_pipeline`, `set_render_bind_group`, `set_scissor`, `draw`), `copy_tex_to_buf`, `finish`, `submit`, `wait_fence`, and readback verification.
    - **Critical linear-resource cleanup:** Every linear GPU handle (`Buffer`, `Texture`, `Shader`, `Pipeline`, `BindGroup`, `BindGroupBuilder`, `Encoder`, `CommandBuffer`) MUST be explicitly destroyed/consumed on BOTH success and error paths (`errdefer` or explicit `catch` cleanup), guaranteeing `0` leaks on `SimGpuTape` even under injected faults!
    - On `gpu.Error` when `opts.allow_fallback` is true, cleanly destroy live handles and fall back to CPU reference with `used_cpu_fallback = true`; when `allow_fallback` is false, propagate `GpuError`.
- [ ] **Step 4: Write comprehensive `gpu.Gpu.Sim` tests in `pkg/zstudio/gpu/src/gpu_tests.blood`**
  - `gpu renderer submits render pass with zero linear handle leaks and <= 2 LSB cpu parity`: run under `provide { gpu.Gpu.Sim }`, verify `SimGpuTape.op_count() > 0`, `live_buffers() == 0`, `live_textures() == 0`, `live_shaders() == 0`, `live_pipelines() == 0`, `live_bind_groups() == 0`, `live_encoders() == 0`, `in_flight_fences() == 0`, and `max_channel_diff_u8(gpu_out, cpu_out) <= 2`.
  - `gpu renderer handles device loss recovery and cache invalidation`: call `SimGpuTape.trigger_device_loss()` + `recover_device()`, verify next render detects incremented `device_gen`, invalidates cache, succeeds with zero leaks.
  - `gpu renderer cleans up linear handles on injected allocation fault and respects allow_fallback`: inject fault via `SimGpuTape.inject_fault(...)`, verify zero leaked handles both when `allow_fallback: true` (returns `used_cpu_fallback == true`) and when `allow_fallback: false` (returns `GpuError`).
  - `gpu renderer strict_cpu mode matches reference bit-identically`.
- [ ] **Step 5: Run `blood check && blood lint && blood test` and commit**
  - `git add workspace.blood package.lock pkg/zstudio/gpu && git commit -m "feat(zstudio.gpu): add pure-Blood GPU render-graph backend with LRU cache, device-loss recovery, and zero-leak Sim tests"`

---

### Task 3: `apps/zstudio-ui` — Native Desktop Studio & Read-Only Player (`pkg/ui`, `pkg/ui.app`, `pkg/watch`)

**Files:**
- Create: `apps/zstudio-ui/package.blood`
- Create: `apps/zstudio-ui/src/state.blood`
- Create: `apps/zstudio-ui/src/controller.blood`
- Create: `apps/zstudio-ui/src/watcher.blood`
- Create: `apps/zstudio-ui/src/view.blood`
- Create: `apps/zstudio-ui/src/player.blood`
- Create: `apps/zstudio-ui/src/main.blood`
- Create: `apps/zstudio-ui/src/ui_tests.blood`
- Modify: `workspace.blood` (add `"apps/zstudio-ui"` to `members` + `grants: [Grant { via: ["watch", "walk"], caps: [.Env, .Fs], allow_ffi: true }]`)

**Interfaces:**
- Consumes:
  - Official `ui`, `ui.app`, `watch` (`ui.app.Runner`, `ui.Window`, `ui.View`, `ui.kit.{tabs, segments, slider, button, switch, badge, card_titled, callout, progress_bar, divider_oriented}`, `watch.Watch`).
  - `zstudio.ir`, `zstudio.dsl`, `zstudio.gpu`, `zmedia`, `zcad`, `zvector`, `zmotion`.
- Produces in `zstudio_ui`:
  - Native executable `target/zstudio-ui` accepting `[file.zs] [--player] [--view iso|quad|top|front|right|2d] [--at <sec>] [--screenshot <path.png>]`
  - Pure controller API `StudioState.open_source(...)`, `apply_msg(mut state, msg)` and `draw_studio(state, mut v)` / `draw_player(state, mut v)` usable in both native desktop `ui.app.Runner` and headless `ui.Window.headless(.Dark)` / `ui.app.Runner.open_headless()`.

- [ ] **Step 1: Add `apps/zstudio-ui/package.blood` and update `workspace.blood`**
  - Manifest:
    ```blood
    Package {
        name: "zstudio-ui"
        version: "0.1.0"
        entry: "zstudio_ui.main"
        caps: [.Fs, .Stdio, .Env, .Clock, .Scheduler]
        deps: [
            Dep { name: "ui", source: .Blood, caps: [], allow_ffi: true, allow_callbacks: ["blood_ui_live_relayout_cb"] }
            Dep { name: "ui.app", source: .Blood, caps: [], allow_ffi: true }
            Dep { name: "watch", source: .Blood, caps: [.Clock, .Env, .Fs], allow_ffi: true }
            Dep { name: "zstudio.ir", caps: [] }
            Dep { name: "zstudio.dsl", caps: [] }
            Dep { name: "zstudio.gpu", caps: [] }
            Dep { name: "zmedia", caps: [] }
            Dep { name: "zcad", caps: [] }
            Dep { name: "zvector", caps: [] }
            Dep { name: "zmotion", caps: [] }
        ]
    }
    ```
  - Add `grants: [Grant { via: ["watch", "walk"], caps: [.Env, .Fs], allow_ffi: true }]` to `workspace.blood` and lock offline (`blood pkg lock --offline`).
- [ ] **Step 2: Implement `state.blood`, `controller.blood`, and `watcher.blood`**
  - `StudioState`: holds `project_path: Option<str>`, `overrides_path: Option<str>`, `session: zstudio.ir.TxSession`, `viewport_mode: ViewportMode`, `active_tab: StudioTab`, `current_frame: u64`, `total_frames: u64`, `fps: zmotion.FrameRate`, `playing: bool`, `read_only: bool`, `selected_layer: u64`, `selected_solid: u64`, `viewport_img: ui.ImageId`, `viewport_rgba: zmedia.ImageRgba`, `viewport_dirty: bool`, `last_render_ms: f64`, `lint_findings: Vec<zstudio.ir.LintFinding>`, `status_banner: str`, `error_banner: Option<str>`, `saved_override_hash: u64`, `write_gen: u64`, `reload_count: u64`.
  - `controller.blood`:
    - `load_project_files(mut state)` reads `.zs`, sibling `BRAND.md`, and `.zs.overrides.json`; on DSL parse/eval error, keeps previous valid `state.session` and `state.viewport_rgba` intact while populating `state.error_banner`.
    - `apply_msg(mut state, msg)`: handles `TogglePlay`, `StepFrame(i64)`, `ScrubRatio(f32)`, `SetViewportMode(u64)`, `SetTab(u64)`, `SelectLayer(u64)`, `SelectSolid(u64)`, `SetLayerOpacity(f32)`, `SetSolidMetallic(f32)`, `SetSolidRoughness(f32)`, `Undo`, `Redo`, `Checkpoint`, `SaveOverrides`, `ExportPreviewPng`, `ExternalFileChanged`, `PlaybackTick`, `Quit`.
    - Every tweak (`SetLayerOpacity`, `SetSolidMetallic`, `SetSolidRoughness`) applies `.SetOverride { path, value }` through `state.session.apply(...)` (Command Bus), re-renders viewport, and on `SaveOverrides` (or auto-save) writes `.zs.overrides.json` atomically (`std.sys.Fs.write_atomic`), recording `saved_override_hash = fnv1a64(json)` and incrementing `write_gen` — **NEVER writing to `.zs`**.
  - `watcher.blood`:
    - `ProjectWatcher` wrapping `watch.Watch` attached to the `.zs` parent directory.
    - `poll_external_change(mut pw, state) -> bool`: drains `watch.Event`s via non-blocking `next_batch(mut evs, 0)`; returns `true` only when `.zs`, `BRAND.md`, or `.zs.overrides.json` changed AND (for `.zs.overrides.json`) the current file bytes hash differs from `state.saved_override_hash` (eliminating self-reload loops!).
- [ ] **Step 3: Implement `view.blood` (Full Native Studio), `player.blood` (Read-Only Player), and `main.blood`**
  - `view.blood`:
    - Top bar: ZStudio badge, filename, `rev=N`, `WT=ok / ERR` badge, Viewport mode `ui.kit.segments` (`2D | Iso | Quad | Top | Front | Right`), Undo/Redo/Save Overrides/Export PNG buttons.
    - Center workspace row:
      - Left/Center: Framed dark viewport showing `v.image("viewport", ui.Size { w: disp_w, h: disp_h }, state.viewport_img)` + metadata footer (`W×H | render_ms | solids | comps`) + optional red `ui.kit.callout` when `error_banner` is `.Some(...)`.
      - Right sidebar (fixed `320 pt` width): `ui.kit.tabs` (`Inspector | Shotbook | Lint`):
        - *Inspector:* Layer picker + Opacity `ui.kit.slider`, Solid picker + Metallic & Roughness `ui.kit.slider`s, non-destructive override count badge (`overrides=N`).
        - *Shotbook:* Scrollable list of all 16 `zmotion.list_recipes()` cards showing id, category badge, summary, and parameters.
        - *Lint:* Scrollable live `lint_findings` list with `Ok` callout when 0 findings or `Warn`/`Danger` badges per finding.
    - Bottom timeline bar: Play/Pause, `-1f`, `+1f`, `0f` buttons, `ui.kit.slider` frame scrubber (`0..total_frames`), frame/timecode readout, and sequence pill badges.
  - `player.blood`:
    - Read-only `draw_player(state, mut v)` displaying ONLY the viewport, mode segments, Play/Pause, step buttons, and timeline scrubber — zero write/save/inspector-mutation widgets.
  - `main.blood`:
    - Parses `[file.zs] [--player] [--view ...] [--at ...] [--screenshot <out.png>]`.
    - If `--screenshot <out.png>` is passed: renders the scene/studio frame headlessly and writes `<out.png>` directly via `zmedia.encode_png` (and exits `0` cleanly for automated CI/visual verification without needing a display!).
    - Otherwise runs `ui.app.Runner.open<WinId, StudioMsg>()` with `Shell.window`, `Shell.every("playback", ...)` and `Shell.every("watch", ...)`, uploading/replacing `state.viewport_rgba` into `state.viewport_img` via `Runner.with_window` -> `Window.upload_image` / `Window.replace_image` whenever `state.viewport_dirty` is true!
- [ ] **Step 4: Write comprehensive headless UI & live-reload tests in `apps/zstudio-ui/src/ui_tests.blood`**
  - `studio headless draw works on all showcase scenes` (`promo`, `diagram`, `gearbox`, `film` via `ui.app.Runner.open_headless` / `ui.Window.headless(.Dark)` + `ui.FakeShell` + `ui.OutlineText`).
  - `studio inspector tweak saves overrides json without touching zs source` (byte-identical `.zs` before & after, valid `.zs.overrides.json` written, override reflected in rendered RGBA).
  - `studio watcher suppresses self-reload after save and reloads genuine external edit` (verify `reload_count` unchanged on self-save, incremented on external `.zs` write, and bad `.zs` syntax preserves last valid viewport + sets `error_banner`).
  - `studio read-only player renders cleanly and rejects write actions`.
- [ ] **Step 5: Run `blood check && blood lint && blood test && blood build apps/zstudio-ui -o target/zstudio-ui` and commit**
  - `git add workspace.blood package.lock apps/zstudio-ui && git commit -m "feat(zstudio-ui): add native desktop Studio and read-only player over pkg/ui, pkg/ui.app, and pkg/watch"`

---

### Task 4: CLI `studio` Subcommand, Community Release Metadata & End-to-End Wave 4 Dogfooding

**Files:**
- Modify: `apps/zstudio-cli/src/main.blood` (add `studio` subcommand launching/reporting `zstudio-ui`, update usage text to include `.mkv` and `studio`)
- Modify: `skills/zstudio/SKILL.md` (document `.mkv`, `zstudio-ui`, new 2D/audio `.zs` primitives `rx`, `fill_to`, `circle`, `ellipse`, `align`, `tone`)
- Modify: `README.md` (add Wave 4 `zstudio.gpu` & `zstudio-ui` quickstart, `.mkv` format row, community package install table)
- Modify: `blood-resource.json` (ensure `zstudio.gpu` and `zstudio-ui` entries and v0.1.0 tags are accurate)

**Interfaces:**
- Consumes: built binaries `target/zstudio`, `target/zstudio-mcp`, `target/zstudio-ui`.

- [ ] **Step 1: Update `apps/zstudio-cli/src/main.blood`, `README.md`, `skills/zstudio/SKILL.md`, and `blood-resource.json`**
- [ ] **Step 2: Full Release Gate Verification**
  - Run `blood check && blood lint && blood test` (expect 0 errors, 0 warnings, 100% pass across all 16 workspace members).
  - Build all 3 binaries: `blood build apps/zstudio-cli -o target/zstudio`, `blood build apps/zstudio-mcp -o target/zstudio-mcp`, `blood build apps/zstudio-ui -o target/zstudio-ui`.
  - Run end-to-end Wave 4 dogfooding:
    - Render `.mkv` via `./target/zstudio` and validate with `ffprobe`!
    - Run `./target/zstudio-ui examples/cad-gearbox/gearbox.zs --view quad --screenshot out/wave4_check/studio_gearbox.png` and visually inspect via `read_file`!
    - Verify `core_spec <= 2400` chars and `zstudio-mcp` `tools/list <= 4400` chars (5 tools).
    - Verify `git status` clean (`out/` and `target/` gitignored).
- [ ] **Step 3: Commit**
  - `git add apps/zstudio-cli README.md skills/zstudio/SKILL.md blood-resource.json && git commit -m "docs(zstudio): finalize Wave 4 studio CLI, SKILL.md, README, and v0.1.0 release metadata"`
