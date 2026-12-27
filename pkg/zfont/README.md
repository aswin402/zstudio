# zfont

Pure-Blood (`caps: []`, zero FFI, zero external dependencies) TrueType parser, Bezier glyph outline extractor, embedded geometric sans fallback font, UTF-8 `layout_text` / `split_text`, analytical scanline AA rasterizer, exact signed-distance SDF evaluator, and 3-channel MSDF generator.

## Features

- **TrueType parser (`ttf.blood`)**: Bounds-checked big-endian reader for `sfnt`, `head`, `hhea`, `maxp`, `hmtx`, `cmap` (format 4 & format 12), `kern` (format 0), `loca` (short & long), and `glyf` (simple & composite glyphs with recursion depth cap `<= 16`).
- **Outlines (`outline.blood`)**: Implicit on-curve quadratic midpoint reconstruction and composite transform expansion into `PathCommand`.
- **Embedded fallback (`fallback.blood`)**: `Font.builtin_sans()` geometric sans vector outlines for printable ASCII (`32..=126`) and `.notdef` fallback box.
- **Text layout & kinetic splitting (`layout.blood`)**: UTF-8-safe `.chars()` wrapping, alignment (`Left`, `Center`, `Right`), kerning, letter spacing, `overflow_x` detection, and deterministic `split_text` (`Lines`, `Words`, `Chars`).
- **Rasterization (`raster.blood`, `msdf.blood`)**: Analytical scanline AA alpha coverage (`channels: 1`), exact signed-distance SDF (`channels: 1`), and edge-colored RGB MSDF (`channels: 3`).
