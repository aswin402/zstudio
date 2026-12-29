# zcad

Pure-Blood, zero-FFI (`caps: []`) watertight 3D/CAD modeling kernel, procedural world builder, PBR studio rasterizer, and 16-core SAH BVH progressive path tracer with volumetric god rays.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.2.0 --path pkg/zcad
```

Zero runtime capabilities (`caps: []`), zero C/C++ FFI, deterministic cross-platform geometry.

## Highlights

- **Exact Predicates & Manifold Verification:** Adaptive floating-point `orient2d`/`orient3d`, SoA-backed `PolySolid`, half-edge `verify_manifold`, topology-preserving `repair`, and exact 4-state `contact_graph` / `clearance` / `section`.
- **Parametric & Sculpting CAD:** `box_solid`, `cyl`, `cone`, `sphere`, `icosphere`, `torus`, `pipe`, `gear`, `thread`, `extrude2d`, `revolve`, `loft`, `tube`, `arc_tube`, `sheet`, `text3d`; 2D parametric sketch booleans (`sketch2d`); general curved polyhedral `bevel`, `shell`, `extrude_faces`, `inset_faces`, `subsurf`, `decimate`, `deform`, `bisect`; coplanar-aware CSG (`csg_union`, `csg_cut`, `csg_intersect`); $C^2$ smooth SDF booleans (`smooth_union`, `smooth_cut`, `smooth_intersect`, `remesh`); and 3D Bezier/NURBS `sweep`.
- **Procedural World-Building (`world.blood`):** Watertight procedural 3D `terrain` (`Fbm`, `Ridged`, `Canyon`), area-weighted Poisson-disk `scatter_on_surface` (`UpZ`, `SurfaceNormal`), and watertight 3D Voronoi fracture (`shatter_voronoi`).
- **Studio PBR Rasterizer & ZSL Node Shaders (`raster3d.blood`, `zsl.blood`):** 16-core parallel AgX + `MeshPhysical` BSDF (`clearcoat`, `anisotropy`, `iridescence`, `sheen`, refractive/dispersive glass), triplanar PBR textures, 5-level PMREM HDRI (`studio`, `lighttent`, `showroom`, `sunset`, `cyber`, `.hdr`/`.exr`), Dual-Kawase HDR bloom, `Clay`/`Wireframe`/`Section` modes, and composable ZSL node shaders (`voronoi`, `noise3d`, `fresnel`, `wave`, bump, WGSL codegen).
- **16-Core SAH BVH Progressive Path Tracer (`pathtrace.blood`):** Multi-bounce GI color bleed, `RectArea` softbox penumbras, Veach MIS HDRI sampling, rainbow glass dispersion, thin-lens bokeh DoF, **volumetric participating media / god rays** (Henyey-Greenstein single-scattering ray march), and 4-pass AOV-guided À-Trous denoising.
- **Import & Export:** Binary STL, OBJ, glTF 2.0 GLB (import & export), pure-Blood ZIP 3MF, post-boolean analytic B-Rep ISO 10303-21 STEP AP214/AP242, and 4-view orthographic SVG blueprints (`render_blueprint_svg`).

## Quickstart (Blood `0.0.24`)

```blood
import zcad

pub fn build_terrain_and_shards() -> zcad.PolySolid fails { zcad.Error } {
    let ground = zcad.terrain(40.0, 40.0, 6.0, 28, 0.08, 4, .Canyon, 11)?
    let rep = zcad.verify_manifold(ground)
    // rep.watertight == true && rep.genus == 0

    let spire = zcad.cone(0.9, 0.1, 4.0, 6, 0.0)?
    let scattered = zcad.scatter_on_surface(ground, spire, 16, 4.5, 0.75, 1.3, 19, .SurfaceNormal)?
    let _shards = zcad.shatter_voronoi(zcad.box_solid(5.0, 5.0, 5.0)?, 6, 7, 0.25)?
    scattered
}
```

## Verification

```sh
blood check pkg/zcad && blood lint pkg/zcad && blood test pkg/zcad
```
