// Real-World Showcase 12: Pure-Blood BVH Progressive Path Tracing Studio
// Demonstrates v0.0.8 Blender Cycles-Class Global Illumination in 100% Pure Native Blood (`caps: []`):
//   - 16-Core SAH BVH Multi-Bounce Path Tracer (`--mode pathtrace`, 4-bounce GI, Veach MIS HDRI sampling)
//   - Physical `RectArea` Softbox Penumbras + Multi-Bounce Emissive Color Bleeding (Warm Amber + Cool Cyan)
//   - Mirror Brushed-Gold Reflections + Dispersive Refractive Crystal Glass Orb + Matte Alabaster Porcelain
//   - 4-Iteration AOV-Guided Edge-Preserving À-Trous Wavelet Denoiser + Dual-Kawase Bloom + AgX Tonemap
// Open with live progressive refinement: ./target/zstudio-ui examples/pathtrace-studio/studio_pt.zs --mode pathtrace --samples 48
// Headless 48-spp beauty render:         ./target/zstudio render examples/pathtrace-studio/studio_pt.zs --mode pathtrace --samples 48 --bounces 5 --out out/pathtrace_beauty.png
units("mm")

// Studio Showroom HDRI + twin physical RectArea softboxes for realistic distance-dependent penumbras
env("showroom", intensity=0.55, rot=24, bg=true, blur=0.35)
light(type="rect", pos=[22, -24, 28], target=[0, 0, 10], color="#fff4e4", intensity=5.8, size=[20, 12])
light(type="rect", pos=[-26, -16, 20], target=[0, 0, 10], color="#bae6fd", intensity=4.2, size=[18, 12])

// 1. Dark beveled carbon-fiber outer studio stage (z in [0, 2.8])
plinth = cyl(20.0, 2.8, 64, z0=0)
  | bevel(top_rim, 0.7, 3)
  | mat("carbon", tex_scale=0.55, clearcoat=0.65, clearcoat_roughness=0.10)

// 2. Matte warm limestone/marble inner stage pedestal (z in [2.82, 5.02]) — catches soft GI & glass caustics
pedestal_step = cyl(13.5, 2.2, 64, z0=2.82)
  | bevel(top_rim, 0.45, 3)
  | mat("marble_stage", color="#e6e2da", metallic=0.0, roughness=0.42, texture="marble", tex_scale=0.25, tex_strength=0.22)

// 3. Mirror-polished brushed gold hero ring standing vertically on pedestal (z in [5.05, 21.15])
hero_gold = torus(6.6, 1.45, 56, 24)
  | smooth(60)
  | rot(x, 82)
  | rot(z, -42)
  | move(0, 0, 13.1)
  | mat("gold", color="#f6c76b", metallic=0.98, roughness=0.11, texture="brushed", tex_scale=0.5, tex_strength=0.14)

// 4. Glowing Voronoi cyan-gold energy core suspended cleanly inside the gold ring
_cells = voronoi(0.58, edges=true)
_veins = smoothstep(0.08, 0.86, _cells)
_rim = fresnel(2.2)
emissive_core = sphere(2.5, 40, 28)
  | smooth(60)
  | move(0, 0, 13.1)
  | mat("core", color="#0c1524", metallic=0.80, roughness=0.18)
  | shader(
      color=mix(_veins, "#0a1220", "#38bdf8"),
      roughness=mix(_veins, 0.25, 0.06),
      emissive=(_veins * 0.90 + _rim * 0.50) * "#38bdf8",
      emissive_strength=5.2,
      bump=_cells,
      bump_strength=0.16
    )

// 5. Crystal dispersive refractive glass sphere (foreground left) — bends light & tints shadows
glass_orb = sphere(4.3, 48, 32)
  | smooth(60)
  | move(-5.6, -5.8, 9.36)
  | mat("crystal", color="#f5fbff", transmission=0.96, ior=1.52, dispersion=0.45, roughness=0.02, thickness=8.6)

// 6. Matte warm alabaster porcelain sphere (foreground right) — showcases true multi-bounce GI color bleed
ceramic_orb = sphere(3.4, 44, 28)
  | smooth(60)
  | move(6.8, -8.2, 8.46)
  | mat("alabaster", color="#f2ede4", metallic=0.0, roughness=0.72)

// 7. Twin emissive color-bleed accent blades seated cleanly on the outer carbon plinth
warm_blade = box(1.2, 4.6, 11.5)
  | bevel(all, 0.25, 2)
  | move(-15.2, 4.8, 0)
  | align_z0(2.84)
  | mat("amber_glow", color="#ff9233", metallic=0.0, roughness=0.4, emissive="#ff7b1c", emissive_strength=4.5)

cool_blade = box(1.2, 4.6, 11.5)
  | bevel(all, 0.25, 2)
  | move(15.2, 4.8, 0)
  | align_z0(2.84)
  | mat("cyan_glow", color="#38bdf8", metallic=0.0, roughness=0.4, emissive="#0ea5e9", emissive_strength=4.2)
