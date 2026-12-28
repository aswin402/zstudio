// ZStudio Showcase 8 — Photographic Color+ Studio (LightCraft 32-bit Linear + OkLCh Grading)
// Demonstrates: Hybrid 3D optical lens hero + HDRI sunset studio + frosted glass editorial card
//   + Kodak Portra preset, OkLCh Lift/Gain wheels, optical halation, vignette, physical grain,
//   + composable radial local mask grade.
// Open in GUI: ./target/zstudio-ui examples/photo-color-studio/studio.zs
units("mm")

// 1. Warm golden-hour studio environment & sculptural key/rim lighting
env("sunset", intensity=1.18, rot=24, bg=true, blur=0.35)
light(type="rect", pos=[24, -22, 24], target=[0, 0, 10], color="#ffd6a5", intensity=3.0, size=[18, 12])
light(type="point", pos=[-20, -14, 18], color="#93c5fd", intensity=2.2)
light(type="point", pos=[0, 22, 16], color="#ff9f68", intensity=2.4)
fog(color="#18121c", density=0.0045)

// 2. Machined obsidian lens barrel mount & pedestal plinth seated on z=0
base_plinth = cyl(15.5, 2.6, 56, z0=0)
  | bevel(top_rim, 0.7, 3)
  | mat("obsidian", color="#11131a", metallic=0.84, roughness=0.26, clearcoat=0.45, clearcoat_roughness=0.14)

barrel_lower = cyl(11.6, 4.4, 56, z0=2.6)
  | bevel(top_rim, 0.4, 2)
  | mat("anodized", color="#141720", metallic=0.88, roughness=0.30, texture="brushed", anisotropy=0.50)

// 3. Brushed gold aperture ring collar (machined chamfered brass)
aperture_gold = cyl(12.2, 2.0, 56, z0=7.0)
  | bevel(top_rim, 0.3, 2)
  | bevel(bottom_rim, 0.3, 2)
  | mat("gold", color="#e6be74", metallic=0.98, roughness=0.19, texture="brushed", anisotropy=0.62)

// 4. Knurled anodized focus barrel
focus_ring = cyl(11.9, 5.2, 56, z0=9.0)
  | bevel(top_rim, 0.35, 2)
  | mat("knurl", color="#181b25", metallic=0.82, roughness=0.36, texture="knurled", tex_scale=1.15)

// 5. Hollow recessed front hood bezel & warm sapphire-gold trim ring
hood_bezel = pipe(11.3, 8.6, 2.6, 56, z0=14.2)
  | bevel(outer_rim, 0.45, 2)
  | mat("obsidian", color="#0d1018", metallic=0.90, roughness=0.22, clearcoat=0.55, clearcoat_roughness=0.10)

trim_ring = torus(9.95, 0.40, 56, 20)
  | smooth(55)
  | move(0, 0, 17.22)
  | mat("gold", color="#f0c980", metallic=1.0, roughness=0.14, clearcoat=0.6, clearcoat_roughness=0.06)

// 6. Optical sapphire convex front element with subtle warm-cyan dichroic coating
_fres = fresnel(2.8)
_coat = _fres * "#ffe8c2" + (1.0 - _fres) * "#38bdf8"
lens_glass = sphere(7.1, 40, 28)
  | scale(1.0, 1.0, 0.36)
  | smooth(60)
  | move(0, 0, 16.85)
  | mat("sapphire", transmission=0.92, ior=1.76, dispersion=0.52, roughness=0.03, thickness=2.4)
  | shader(color="#0a2540", roughness=0.04, metallic=0.15, emissive=_coat, emissive_strength=0.22)

// 7. Inner dark-gold optical iris baffle ring seated cleanly between glass and hood inner wall
iris_ring = torus(7.85, 0.34, 48, 16)
  | smooth(55)
  | move(0, 0, 16.85)
  | mat("brass_accent", color="#c89f55", metallic=0.95, roughness=0.24)

// 8. 1280x720 editorial still finished with LightCraft 32-bit linear + OkLCh pipeline
comp "photo_studio" 1280x720 @24fps 2s {
  bg("#120e16")

  stage3d(
    ["base_plinth", "barrel_lower", "aperture_gold", "focus_ring", "hood_bezel", "trim_ring", "lens_glass", "iris_ring"],
    name="lens_hero",
    view="iso",
    x=0, y=0, w=1280, h=720,
    z=1
  )

  // Subtle camera corner reticle markings
  line(name="tl_h", x0=44, y0=40, x1=86, y1=40, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="tl_v", x0=44, y0=40, x1=44, y1=82, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="tr_h", x0=1194, y0=40, x1=1236, y1=40, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="tr_v", x0=1236, y0=40, x1=1236, y1=82, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="bl_h", x0=44, y0=680, x1=86, y1=680, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="bl_v", x0=44, y0=638, x1=44, y1=680, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="br_h", x0=1194, y0=680, x1=1236, y1=680, stroke="#f8fafc99", stroke_w=1.5, z=9)
  line(name="br_v", x0=1236, y0=638, x1=1236, y1=680, stroke="#f8fafc99", stroke_w=1.5, z=9)

  // Corner optical metadata
  text("35MM · f/1.4 · OkLCh LINEAR", name="cam_meta_tr", x=920, y=50, w=296, h=24, size=14, align="right", color="#f8fafcd8", z=10)
  text("SHOWCASE 08  ·  PORTRA 400 EMULATION", name="cam_meta_br", x=840, y=648, w=376, h=24, size=13, align="right", color="#f5e1c2cc", z=10)

  // Frosted-glass editorial film-stock callout card with backdrop blur
  rect(
    name="film_card",
    x=64, y=148, w=416, h=424, rx=22,
    fill="#14101c58",
    stroke="#ffffff55",
    stroke_w=1.25,
    backdrop_blur=14,
    shadow="#07050cb0",
    shadow_x=0,
    shadow_y=18,
    shadow_blur=30,
    z=8
  )
  rect(
    name="stock_pill",
    x=96, y=184, w=206, h=30, rx=15,
    fill="#f5c98230",
    stroke="#f5c98290",
    stroke_w=1.0,
    z=9
  )
  text("LIGHTCRAFT  ·  COLOR+", name="stock_kicker", x=112, y=192, w=180, h=20, size=12, color="#fde6bd", z=10)

  text("KODAK", name="hero_title_a", x=96, y=236, w=352, h=70, size=52, color="#ffffff", z=10)
  text("PORTRA", name="hero_title_b", x=96, y=296, w=352, h=70, size=52, color="#f5c982", z=10)

  line(name="card_rule", x0=96, y0=374, x1=448, y1=374, stroke="#ffffff40", stroke_w=1.2, dash=[8, 5], z=10)

  text("32-bit Scene-Referred Linear + OkLCh", name="spec_1", x=96, y=398, w=352, h=26, size=16, color="#f8fafc", z=10)
  text("3-Way Lift / Gamma / Gain Wheels", name="spec_2", x=96, y=432, w=352, h=26, size=16, color="#e2e8f0", z=10)
  text("Optical Halation · Grain · Local Masks", name="spec_3", x=96, y=466, w=352, h=26, size=16, color="#e2e8f0", z=10)

  rect(
    name="swatch_bar",
    x=96, y=514, w=352, h=8, rx=4,
    grad_stops=[[0.0, "#3b5998"], [0.42, "#d8a878"], [0.78, "#f5d7a1"], [1.0, "#fff4e0"]],
    grad_type="linear",
    grad_dir="h",
    z=10
  )
  text("EXP +0.12  ·  HAL 0.28  ·  VIG 0.32  ·  GRN 0.12", name="grade_readout", x=96, y=534, w=352, h=20, size=11, color="#cbd5e1", z=10)

  // Gentle studio turntable orbit (offset camera target left so lens frames right of card)
  anim("lens_hero", "camera_yaw", -44, -22, ease="in_out_sine")
  anim("lens_hero", "camera_pan_x", -0.68, -0.68, ease="linear")

  // LightCraft 32-bit Linear + OkLCh Film Grade + Radial Hero Subject Spotlight Mask
  grade(
    preset="kodak_portra",
    exposure=0.12,
    contrast=0.14,
    highlights=-0.18,
    shadows=0.22,
    vibrance=0.16,
    lift=[215, 0.10, -0.02],
    gain=[38, 0.12, 0.03],
    halation=0.28,
    vignette=0.32,
    grain=0.12
  )
  mask_grade(
    kind="radial",
    cx=0.66, cy=0.50,
    rx=0.34, ry=0.44,
    feather=0.50,
    exposure=0.18,
    clarity=0.20
  )
}
