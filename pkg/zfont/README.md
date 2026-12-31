# zfont

Pure-Blood, zero-FFI (`caps: []`) TrueType font parser, Bezier glyph outline extractor, embedded geometric sans fallback font, UTF-8 text layout & kinetic text splitter, analytical scanline AA rasterizer, exact signed-distance SDF evaluator, and 3-channel MSDF generator.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.9.2 --path pkg/zfont
```

Zero runtime capabilities (`caps: []`), zero FreeType/HarfBuzz C dependencies, deterministic glyph geometry.

## Highlights

- **TrueType Parser (`ttf.blood`):** Bounds-checked big-endian reader for `sfnt`, `head`, `hhea`, `maxp`, `hmtx`, `cmap` (format 4 & format 12), `kern` (format 0), `loca` (short & long), and `glyf` (simple & composite glyphs with recursion depth cap `<= 16`).
- **Bezier Outlines (`outline.blood`):** Implicit on-curve quadratic midpoint reconstruction and composite transform expansion into `PathCommand` curves for 2D vector rendering or 3D `text3d` extrusion.
- **Embedded Fallback Font (`fallback.blood`):** `Font.builtin_sans()` geometric sans vector outlines for printable ASCII (`32..=126`) plus `.notdef` fallback so headless rendering works everywhere with zero system font files.
- **Text Layout & Kinetic Splitting (`layout.blood`):** UTF-8-safe wrapping, alignment (`Left`, `Center`, `Right`), kerning, letter spacing, `overflow_x` detection, and deterministic `split_text` (`Lines`, `Words`, `Chars`) for staggered motion typography.
- **Rasterization (`raster.blood`, `msdf.blood`):** Analytical scanline AA alpha coverage (`rasterize_alpha`), exact signed-distance SDF (`rasterize_sdf`), and edge-colored 3-channel RGB MSDF (`rasterize_msdf`).

## Quickstart (Blood `0.0.24`)

```blood
import zfont

pub fn layout_headline() -> zfont.TextLayout {
    let font = zfont.Font.builtin_sans()
    let opts = zfont.TextOptions.default()
    font.layout_text("ZStudio Pure Blood", opts)
}
```

## Verification

```sh
blood check pkg/zfont && blood lint pkg/zfont && blood test pkg/zfont
```
