# zcad

Pure-Blood, zero-FFI (`caps: []`) Sculta-style watertight 3D/CAD kernel for ZStudio and standalone Blood applications.

## Features

- Exact adaptive floating-point predicates (`orient2d`, `orient3d`)
- SoA-backed watertight `PolySolid` representation and half-edge manifold verification (`verify_manifold`)
- Parametric primitives: `box_solid`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `tube`, `arc_tube`, `sheet`, `text3d`
- Semantic selectors: `Vertical`, `Horizontal`, `Top`, `Bottom`, `Sides`, `TopRim`, `BottomRim`, `OuterRim`, `Sharp(deg)`, `All`
- Coplanar-aware CSG booleans (`csg_union`, `csg_cut`, `csg_intersect`) with strict post-boolean manifold verification
- Modeling ops: transforms, `place_on`, `align`, `align_z0`, `bevel`, `shell`, `extrude_faces`, `inset_faces`, `subsurf`, `mirror`, `array_linear`, `array_radial`, `decimate`, `deform`
- Spatial queries: BVH-accelerated exact `clearance`, `section`, `contact_graph`
- Deterministic CPU PBR MRT software studio rasterizer (`render_studio`, `render_camera`)
- Orthographic hidden-line SVG blueprint generator (`render_blueprint_svg`)
- Exporters: binary STL, OBJ, glTF 2.0 GLB, pure-Blood ZIP 3MF, and ISO 10303-21 STEP AP214/AP242
