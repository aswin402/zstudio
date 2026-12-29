// Real-World Showcase 16 (v0.3.0 Flagship): MaterialCraft PBR Graphs + TextureCraft BVH Baking, Smart Materials, 3D Painting & Textured GLB
// Demonstrates v0.3.0 Capabilities in 100% Pure Native Blood (`caps: []` across all 9 engine packages):
//   - MaterialCraft: Seamless Periodic PBR Generators + Physical Height Blending (`pbr_mat("mossy_stone")`, `pbr_mat("hex_armor")`, `pbr_mat("hammered_copper")`)
//   - TextureCraft:  Watertight Dihedral-Angle UV Atlas (`| unwrap("atlas")`), 16-Core SAH-BVH Mesh Map Baking (`| bake(...)`: AO, Curvature, Thickness),
//                    Procedural Smart Materials (`| smart_mat("worn_titanium")`, `| smart_mat("aged_brass")`), Seam-Free 3D Painting (`| paint3d(...)`),
//                    Live Diagnostic Channel Inspection (`stage3d(..., channel="ao"|"curvature"|"normal")` / `--channel`), and PNG-Embedded Textured `.glb` + Texture-Set Export
// Open 3D Paint & Smart Material UI: ./target/zstudio-ui examples/material-texture-studio/forge.zs --gizmo paint
// Inspect Baked Curvature Channel:   ./target/zstudio-ui examples/material-texture-studio/forge.zs --view iso --channel curvature
// Export PNG + Textured GLB + Maps:  ./target/zstudio eval --strict --at 0.5 --out out/forge.png --out out/forge.glb --export-textures out/forge_maps --texture-preset gltf examples/material-texture-studio/forge.zs
units("mm")

// 1. High-Contrast Studio Showroom Lighting showcasing Normal-Map Relief, Edge Wear & Cavity Patina
env("showroom", intensity=0.88, rot=32, bg=false, blur=0.22)
light(type="rect", pos=[-22, -24, 26], target=[0, 0, 10], color="#f8fafc", intensity=4.6, size=[18, 10])
light(type="rect", pos=[24, -14, 22], target=[0, 0, 10], color="#f59e0b", intensity=3.4, size=[16, 9])
light(type="point", pos=[0, 22, 26], color="#38bdf8", intensity=2.8)

// 2. Machined Mechanical Housing with Recessed Side Channel & Top Bore — TextureCraft BVH-Baked Worn Titanium + Seam-Free 3D Paint
_side_slot = box(16.0, 4.6, 3.6) | move(0, 0, 7.4)
_top_bore = cyl(4.2, 5.5, 32, z0=9.6)
armor_core = box(13.2, 13.2, 8.6)
  | move(0, 0, 7.9)
  | bevel(vertical, 1.5, 3)
  | bevel(top_rim, 0.75, 2)
  | cut(_side_slot)
  | cut(_top_bore)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | bake(size=256, ao_samples=16, thickness_samples=12, curvature=1.25, dilation=8, seed=7)
  | smart_mat("worn_titanium", size=256, scale=4, wear=0.76, dirt=0.62, dust=0.14, ao_samples=16, seed=7)
  | paint3d(pos=[5.2, -6.4, 9.2], dir=[-0.4, 0.9, -0.1], radius=2.6, color="#f59e0b", opacity=0.92, hardness=0.55)
  | paint3d(pos=[-5.2, -6.4, 6.2], dir=[0.4, 0.9, -0.1], radius=2.4, color="#38bdf8", opacity=0.88, hardness=0.55)

// 3. Watertight Architectural Stone Pedestal — MaterialCraft Height-Blended Mossy Stone PBR Graph
pedestal = cyl(16.8, 3.2, 8, z0=0)
  | bevel(top_rim, 0.75, 2)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | pbr_mat("mossy_stone", size=256, scale=3, seed=11)

// 4. Precision Involute Brass Gear Collar — TextureCraft BVH-Baked Aged Brass (bright tips, dark cavity roots)
brass_gear = gear(20, 0.85, 2.4, bore=10.0)
  | move(0, 0, 13.8)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | smart_mat("aged_brass", size=256, scale=4, wear=0.72, dirt=0.58, ao_samples=12, seed=19)

// 5. Hammered Copper Core Orb hovering cleanly inside the gear collar
copper_orb = icosphere(3.8, 2)
  | smooth(60)
  | move(0, 0, 19.6)
  | unwrap("atlas", angle=52, margin=4, size=256)
  | pbr_mat("hammered_copper", size=256, scale=4, seed=23)

// 6. Sculpted Outer Hex-Armor Pillar Fins flanking the forge pedestal
_pillar_l = box(2.8, 4.4, 10.4) | bevel(all, 0.45, 2) | move(-11.4, 0.0, 8.8)
_pillar_r = box(2.8, 4.4, 10.4) | bevel(all, 0.45, 2) | move(11.4, 0.0, 8.8)
hex_left = _pillar_l
  | unwrap("atlas", angle=48, margin=4, size=256)
  | pbr_mat("hex_armor", size=256, scale=3, seed=31)
hex_right = _pillar_r
  | unwrap("atlas", angle=48, margin=4, size=256)
  | pbr_mat("forged_carbon", size=256, scale=4, seed=37)

// 7. Primary Composition: Weathered PBR Hero + Live TextureCraft Diagnostic Channel Monitors (AO / Curvature / Normal)
comp "material_forge" 1280x720 @24fps 3s {
  bg("#090c12")

  audio_fx(normalize=-14.0, comp_db=-12.0, eq_low=1.4, eq_high=1.2, reverb=0.14, limiter=-1.0)
  grade(preset="cinematic", exposure=0.05, contrast=0.06, saturation=-0.12, vignette=0.18, grain=0.025)

  seq "showcase" 3s {
    // Ambient Forge Polyphonic Soundtrack (-14 LUFS)
    score("Em9:h Cmaj7:h D6:h", patch="pad", name="forge_pad", at=0.0s, gain=0.48, duck_by="forge_bell", duck_db=-6.0)
    score("E4:q G4:q B4:q. D5:e B4:q A4:q", patch="bell", name="forge_bell", at=0.12s, gain=0.52)
    score("E2:h C2:h D2:h", patch="808", name="forge_sub", at=0.0s, gain=0.56)

    // Hero 3D Weathered PBR Stage (left-centered for clean editorial balance with diagnostic strip)
    stage3d(
      ["pedestal", "armor_core", "brass_gear", "copper_orb", "hex_left", "hex_right"],
      name="hero3d", view="iso", transparent=true,
      x=24, y=24, w=940, h=672, z=2
    )
    anim("hero3d", "camera_yaw", -42, 8, start=0s, dur=3s, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 22, 16, start=0s, dur=3s, ease="in_out_sine")
    anim("brass_gear", "rot_z", 0, 90, start=0s, dur=3s, ease="in_out_sine")
    anim("copper_orb", "rot_z", 0, -120, start=0s, dur=3s, ease="in_out_sine")

    // Right-Side TextureCraft Live Baked Channel Strip (AO / Curvature / Normal)
    rect(name="ch_panel", x=980, y=52, w=252, h=616, rx=16, fill="#0d121cd8", stroke="#38bdf844", stroke_w=1.2, backdrop_blur=10, z=6)
    text("BAKED MESH MAPS", name="ch_hdr", size=12, x=998, y=68, w=216, h=18, color="#f8fafc", z=7)

    // Tile 1: Ray-Traced Baked Ambient Occlusion
    rect(name="ao_box", x=996, y=94, w=220, h=164, rx=10, fill="#07090f", stroke="#27272a", stroke_w=1.0, z=7)
    stage3d(["armor_core", "brass_gear"], name="diag_ao", view="iso", channel="ao", transparent=true, x=1002, y=98, w=208, h=134, z=8)
    text("AMBIENT OCCLUSION (BVH)", name="ao_lbl", size=10, x=1006, y=236, w=200, h=16, color="#94a3b8", z=9)

    // Tile 2: Signed Dihedral Convex/Concave Curvature
    rect(name="curv_box", x=996, y=274, w=220, h=164, rx=10, fill="#07090f", stroke="#f59e0b55", stroke_w=1.0, z=7)
    stage3d(["armor_core", "brass_gear"], name="diag_curv", view="iso", channel="curvature", transparent=true, x=1002, y=278, w=208, h=134, z=8)
    text("EDGE CURVATURE (WEAR)", name="curv_lbl", size=10, x=1006, y=416, w=200, h=16, color="#fcd34d", z=9)

    // Tile 3: MikkTSpace Normal Map
    rect(name="nrm_box", x=996, y=454, w=220, h=164, rx=10, fill="#07090f", stroke="#38bdf855", stroke_w=1.0, z=7)
    stage3d(["pedestal", "armor_core", "copper_orb"], name="diag_nrm", view="iso", channel="normal", transparent=true, x=1002, y=458, w=208, h=134, z=8)
    text("TANGENT / WORLD NORMAL", name="nrm_lbl", size=10, x=1006, y=596, w=200, h=16, color="#7dd3fc", z=9)

    text("GLB + ORM TEXTURES EMBEDDED", name="ch_foot", size=9, x=1006, y=636, w=210, h=16, color="#64748b", z=8)

    // Minimal Editorial Header & Lower-Left Spectrum Badge
    text("MATERIAL + TEXTURE FORGE", name="title", split="words", enter="slide_up", stagger=0.06s, enter_dur=0.35s, size=34, x=52, y=48, w=760, h=46, color="#f8fafc", z=10)
    text("SEAMLESS PBR GRAPH  |  BVH BAKE  |  SMART WEAR  |  3D PAINT  |  TEXTURED GLB", name="sub", size=12, x=52, y=96, w=860, h=22, color="#7dd3fc", z=10)

    rect(name="hud_card", x=52, y=584, w=420, h=84, rx=14, fill="#0d121cd0", stroke="#f59e0b44", stroke_w=1.2, backdrop_blur=10, z=8)
    audio_bars(name="forge_spec", x=68, y=598, w=176, h=56, bands=14, gap=4, rx=3, mirror=true, gain=2.4, fill="#38bdf8", fill_to="#f59e0b", grad_dir="h", glow="#38bdf8", glow_blur=6, z=9)
    text("ZSTUDIO V0.3.0", name="hud_t", size=18, x=260, y=602, w=196, h=24, color="#f8fafc", z=10)
    text("MATERIALCRAFT + TEXTURECRAFT", name="hud_s", size=10, x=260, y=630, w=204, h=18, color="#fcd34d", z=10)
  }
}
