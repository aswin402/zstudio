# zvector

Pure-Blood, zero-FFI (`caps: []`) 16-core parallel 2D vector scene graph, analytical AA rasterizer, exact Pathfinder booleans, interactive cubic-Bezier Pen editor, LightCraft 32-bit linear + OkLCh color grading, EffectCraft compositing/VFX, 2D optical motion tracking, broadcast video scopes, SSIM QA auditing, and SVG / Lottie / Vector PDF 1.7 export.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.9.0 --path pkg/zvector
```

Zero runtime capabilities (`caps: []`), zero C/C++ FFI, deterministic CPU rendering.

## Highlights

- **Vector Scene Graph, All 27 PSD Blend Modes & SDF Layer Styles (`scene.blood`, `style.blood`, `path.blood`, `raster.blood`):** Flat-arena `Canvas2D` (`Group`, `Shape`, `Text`, `TextOnPath`, `RasterPlate`, `ClipMask`), exact signed-area scanline AA coverage, 16-core parallel rendering, **all 27 ISO 32000-1 / Photoshop blend modes** (including non-separable `Hue`/`Saturation`/`Color`/`Luminosity`), SDF **`BevelEmboss`** & **`InnerShadow`**, linear-light Catmull-Rom **Mesh Gradients**, frosted **`BackdropBlur`**, `OuterGlow`/`InnerGlow`, and drop shadows.
- **PhotoCraft Retouching, Matting & MLS Warps (`retouch.blood`):** **Pérez Poisson seamless cloning/healing** (Gauss-Seidel SOR), deterministic **Barnes PatchMatch content-aware inpainting**, **OkLab Color Range** & **Magic Wand** selections, **He et al. Guided-Filter Refine Edge** alpha matting, and 16-core **Schaefer MLS Puppet Warp** & **Liquify** (`Push`/`Bloat`/`Pinch`/`Twirl`).
- **Pathfinder Booleans, Tracing & Interactive Pen Editing (`pathops.blood`, `trace.blood`, `path_edit.blood`):** Exact 2D curve booleans (`punite`, `psub`, `pintersect`, `pxor`, `poffset`, `pexpand`), raster-to-SVG polygon/Bezier tracing, and Figma/Illustrator-style interactive cubic-Bezier node editing (`extract_path_anchors`, `move_path_anchor`, `move_path_handle_in`/`out`, `insert_path_node_at`, `convert_segment_to_cubic`, `delete_path_anchor`).
- **LightCraft 32-Bit Linear + OkLCh Color Lab (`grade.blood`):** Exposure, contrast, highlights/shadows, clarity, 3-way OkLCh Lift/Gamma/Gain wheels, 8-band HSL, **per-channel R/G/B Fritsch-Carlson curves**, **Levels**, **Bilateral Surface Blur**, **Smart Sharpen (Richardson–Lucy + Unsharp Mask)**, **High-Pass frequency separation**, **OkLab shot Color Match**, `.cube` 3D LUTs, 9 film presets, composable local masks, optical halation, and physical film grain.
- **FilmCraft 16-Core Dense Optical Flow, VFX, Tracking & Scopes (`flow.blood`, `vfx.blood`, `compositing.blood`, `tracker.blood`, `scopes.blood`, `audit.blood`):** Coarse-to-fine **dense pyramid optical flow** powering **optical-flow slow-mo interpolation**, **motion-compensated temporal denoising**, and **2D warp video stabilization**; 12 parallel transitions, `chroma_key`, `turbulent_displace`, `fractal_noise`, 4-point `corner_pin`, beat-reactive `particles`, shutter-angle `accumulate_linear_frames`, sparse Pyramid NCC + LK `track_point`/`track_quad`, Rec.709 RGB Parade / Luma Waveform / YUV Vectorscope, and Wang–Bovik SSIM / perceptual QA auditing.
- **Import & Export (`svg.blood`, `lottie.blood`, `pdf.blood`):** Static & SMIL animated SVG import/export, Lottie JSON read/write, and pure-Blood **Vector PDF 1.7**.

## Quickstart (Blood `0.0.24`)

```blood
import zvector

pub fn render_badge() -> Vec<u8> {
    let canvas = zvector.Canvas2D.new(320, 120)
    let path = zvector.VectorPath.rounded_rect(16.0, 16.0, 288.0, 88.0, 16.0)
    let style = zvector.ShapeStyle.fill_color(zvector.Color.from_hex("#0f172a"))
    let _ = canvas.add_shape(path, style)
    zvector.render_rgba(canvas)
}
```

## Verification

```sh
blood check pkg/zvector && blood lint pkg/zvector && blood test pkg/zvector
```
