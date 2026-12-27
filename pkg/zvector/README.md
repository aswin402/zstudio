# zvector

Pure-Blood (`caps: []`) 2D vector scene graph, analytical anti-aliased CPU rasterizer, Anime.js v4 vector ops, SVG/SMIL export & import, and Lottie JSON subset reader/writer.

## Modules

- `lib.blood`: `Error`, `Error.Kind`, shared numeric and formatting helpers.
- `color.blood`: `Color` (sRGB `0..1`, hex parse/format, RGBA8, lerp) and `Transform2D`.
- `style.blood`: `BlendMode`, `FillRule`, `LineCap`, `LineJoin`, `Paint` (solid, linear/radial/conic gradients), `StrokeStyle`, `ShadowStyle`, `LayerEffect`.
- `path.blood`: `VectorPath` reusing `zfont.PathCommand`, primitives, transform, SVG `d` parser & serializer.
- `scene.blood`: Flat-arena `Canvas2D` (`Group`, `Shape`, `Text`, `RasterPlate`, `ClipMask`) with `u32` IDs and `zlayout` integration.
- `anim.blood`: Adaptive cubic flattening, arc-length parameterization, `drawable`, `morph_to`, and `motion_path`.
- `raster.blood`: Exact signed-area scanline AA coverage rasterizer, stroke expander, blend modes, clip masks, box/Gaussian blur, drop shadow, color matrix, `zfont` text rendering, and `render_rgba`.
- `svg.blood`: `export_svg`, `export_animated_svg` (SMIL `<animate>`), and `import_svg`.
- `lottie.blood`: `export_lottie` and `import_lottie` with non-fatal `LottieWarning` warn-and-skip for JS expressions and 3D layers.
