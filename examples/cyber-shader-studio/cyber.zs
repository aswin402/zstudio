// Real-World Showcase 6: Cyber ZSL Shader & Animated Camera Studio
// Demonstrates: Three.js+ Phases A-D (HDRI Env + RectArea/Point Lights + Fog +
//   Dispersive Glass + Carbon Clearcoat + Procedural ZSL Voronoi/Fresnel/Wave Shader + Keyframe anim())
// Open in GUI: ./target/zstudio-ui examples/cyber-shader-studio/cyber.zs
units("mm")

// 1. Cyber studio HDRI environment, colored practical lights & atmospheric depth fog
env("cyber", intensity=1.1, bg=true, blur=0.35)
light(type="rect", pos=[24, -22, 26], target=[0, 0, 12], color="#22d3ee", intensity=3.2, size=[18, 10])
light(type="point", pos=[-22, -14, 18], color="#e879f9", intensity=3.6)
fog(color="#060914", density=0.006)

// 2. Chamfered woven carbon-fiber plinth seated on z=0
plinth = cyl(18.0, 3.2, 48, z0=0)
  | bevel(top_rim, 0.8, 3)
  | mat("carbon", tex_scale=0.65, clearcoat=0.75, clearcoat_roughness=0.08)

// 3. Obsidian-and-cyan glowing Voronoi ZSL procedural shader orb
_cells = voronoi(0.42, edges=true)
_veins = smoothstep(0.05, 0.90, _cells)
_rim = fresnel(2.6)
_pulse = 0.65 + 0.35 * wave(z, 0.45, 2.8)
_glow = (_veins * _pulse + _rim * 0.50) * "#00f5ff"

orb = sphere(7.5, 36, 24, z0=5.2)
  | smooth(60)
  | mat("obsidian", color="#070c16", metallic=0.82, roughness=0.22)
  | shader(
      color=mix(_veins, "#060b14", "#0ea5e9"),
      roughness=mix(_veins, 0.36, 0.08),
      emissive=_glow,
      emissive_strength=4.2,
      bump=_cells,
      bump_strength=0.20
    )

// 4. Brushed gold orbiting halo ring (radial clearance from orb: 10.55 > 7.5)
halo_gold = torus(11.8, 1.25, 48, 20)
  | smooth(55)
  | rot(x, 16)
  | rot(y, -8)
  | move(0, 0, 12.7)
  | mat("gold", metallic=0.96, roughness=0.20, texture="brushed", anisotropy=0.55)

// 5. Clear dispersive glass outer ring (radial clearance from gold: 13.7 > 13.05)
halo_glass = torus(14.6, 0.9, 48, 20)
  | smooth(55)
  | rot(x, -14)
  | rot(y, 12)
  | move(0, 0, 12.7)
  | mat("glass", transmission=0.92, ior=1.55, dispersion=0.45, roughness=0.04, thickness=1.8)

// 6. Animated 3D camera flythrough reel with editorial overlay
comp "cyber_reel" 1280x720 @24fps 2s {
  bg("#050811")
  seq "orbit" 2s {
    stage3d(["plinth", "orb", "halo_gold", "halo_glass"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero3d", "camera_yaw", -43, 17, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 24, 34, ease="in_out_quad")
    anim("halo_gold", "rot_z", 0, 180, ease="in_out_sine")
    anim("halo_glass", "rot_y", 0, -180, ease="in_out_sine")
    anim("orb", "move_z", 0.0, 1.4, ease="in_out_sine", yoyo=true)
    text("ZSL SHADER STUDIO", name="title", size=42, x=64, y=54, w=680, h=56, color="#f8fafc", z=10)
    text("VORONOI EMISSIVE  ·  DISPERSIVE GLASS  ·  ANIMATED ORBIT", name="sub", size=18, x=64, y=112, w=760, h=28, color="#22d3ee", z=10)
    text("100% PURE BLOOD  ·  AgX + BLOOM + PMREM", name="tag", size=16, x=64, y=656, w=620, h=24, color="#94a3b8", z=10)
  }
}
