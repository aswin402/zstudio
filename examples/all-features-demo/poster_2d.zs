// ZStudio Pure 2D Image / Vector / Print / PhotoCraft Comparison (`poster_2d.zs`)
// Exports cleanly to: .png, .apng (animated), .exr (HDR float), .svg, .pdf (Vector PDF 1.7), .psd (Layered Photoshop v1 RLE), .lottie.json
// Compare outputs:
//   ./target/zstudio eval --strict --at 0.8 --out out/all-features-demo/image_2d/poster_2d.png --out out/all-features-demo/image_2d/poster_2d.exr --out out/all-features-demo/image_2d/poster_2d.svg --out out/all-features-demo/image_2d/poster_2d.pdf --out out/all-features-demo/image_2d/poster_2d.psd --out out/all-features-demo/image_2d/poster_2d.lottie.json examples/all-features-demo/poster_2d.zs

_ray = vrect(136, -3, 30, 6, 3)
_burst = _ray | prepeat_radial(16, 0, 0) | prot(11.25, 0, 0)
_badge_outer = vcircle(0, 0, 118)
_badge_star = vstar(0, 0, 134, 64, 8)
_badge_cut = vcircle(0, 0, 56)
_badge_ring = _badge_outer | punite(_badge_star) | psub(_badge_cut)
_orbit_seal = vcircle(0, 0, 186)

comp "poster_2d" 1280x720 @24fps 2s {
  bg("#0b101c")

  // 3x3 Linear-Light Catmull-Rom Mesh Gradient Backdrop
  rect(
    name="mesh_backdrop", x=0, y=0, w=1280, h=720, z=1,
    mesh_colors=[
      ["#0b1326", "#143054", "#1b1d36"],
      ["#132640", "#1e4b6e", "#3d2238"],
      ["#090e1c", "#16283e", "#2d1d16"]
    ]
  )

  // Subtle architectural drafting guides behind emblem
  circle(name="guide_outer", cx=930, cy=350, r=222, stroke="#ffffff2a", stroke_w=1.2, dash=[8, 8], cap="round", z=1)
  circle(name="guide_mid", cx=930, cy=350, r=186, stroke="#ffffff22", stroke_w=1.0, z=1)

  // PhotoCraft Liquify Swirl Aura (`blend="screen"`, soft atmospheric blur)
  circle(
    name="liquify_orb", cx=930, cy=350, r=230, z=2,
    fill="#1d6fa3", fill_to="#c97a24", grad_dir="h",
    opacity=0.46, blur=48, blend="screen",
    liquify=[["twirl", 930, 350, 210, 0.55]]
  )

  // Exact 2D Pathfinder Boolean Emblem (`punite` + `psub` + `prepeat_radial`) + SDF Bevel & Emboss
  path(
    name="pathfinder_burst",
    poly=_burst,
    x=930, y=350, z=3,
    fill="#f59e0bcc",
    glow="#f59e0b", glow_blur=10
  )
  path(
    name="pathfinder_emblem",
    poly=_badge_ring,
    x=930, y=350, z=4,
    fill="#38bdf8", fill_to="#f59e0b", grad_dir="h",
    fill_rule="evenodd",
    bevel_emboss=true, bevel_depth=5, bevel_size=7, bevel_angle=125, bevel_altitude=38,
    glow="#38bdf8", glow_blur=14
  )
  circle(name="emblem_core", cx=930, cy=350, r=32, fill="#0b1326", stroke="#38bdf8", stroke_w=2.5, z=5)

  // Curved Vector Typography along Orbital Seal (`text_on_path`)
  text_on_path(
    "PURE BLOOD VECTOR  *  SVG  *  PDF 1.7  *  LAYERED PSD",
    path=_orbit_seal,
    x=930, y=350,
    size=15, offset=0.51, spacing=1.5,
    color="#e0f2fe", z=5
  )

  // Animated MLS Puppet-Warped Ribbon Banner
  rect(
    name="puppet_ribbon", x=86, y=506, w=560, h=42, rx=21, z=5,
    fill="#1f85b8", fill_to="#d6852a", grad_dir="h",
    bevel_emboss=true, bevel_depth=4, bevel_size=5,
    puppet_pins=[[150, 527, 150, 512], [310, 527, 310, 552], [460, 527, 460, 506], [590, 527, 590, 536]]
  )
  anim("puppet_ribbon", "pin_1_y", 552, 508, start=0s, dur=2s, ease="in_out_sine", yoyo=true)

  // Frosted Glass Editorial Feature Card with SDF Bevel & Inner Shadow
  rect(
    name="glass_card", x=76, y=88, w=580, h=374, rx=22, z=6,
    fill="#0c1322cc", stroke="#38bdf855", stroke_w=1.5,
    backdrop_blur=14,
    bevel_emboss=true, bevel_depth=4, bevel_size=6,
    inner_shadow="#000000a0", inner_shadow_x=2, inner_shadow_y=3, inner_shadow_blur=8
  )

  text("2D IMAGE + VECTOR LAB", name="card_kicker", size=13, x=112, y=126, w=480, h=22, color="#7dd3fc", z=7)
  text("ZSTUDIO V0.4.0", name="card_title", size=44, x=112, y=160, w=500, h=56, color="#f8fafc", z=7)
  text("Mesh Gradients  |  Pathfinder Booleans  |  Curved Text", name="card_l1", size=14, x=112, y=238, w=510, h=24, color="#cbd5e1", z=7)
  text("27 ISO Blend Modes  |  SDF Bevel  |  MLS Puppet Warp", name="card_l2", size=14, x=112, y=274, w=510, h=24, color="#cbd5e1", z=7)
  text("RGB Curves  |  Levels  |  PatchMatch  |  Guided Matting", name="card_l3", size=14, x=112, y=310, w=510, h=24, color="#cbd5e1", z=7)
  text("EXPORTS: PNG  |  APNG  |  EXR  |  SVG  |  PDF  |  PSD  |  LOTTIE", name="card_l4", size=12, x=112, y=366, w=510, h=22, color="#fcd34d", z=7)

  // Self-Drawing Accent Line
  path(name="accent_rule", d="M 112 412 L 598 412", stroke="#38bdf8", stroke_w=2.5, z=7)
  anim("accent_rule", "draw_end", 0.25, 1.0, start=0s, dur=1.4s, ease="in_out_cubic")

  // PhotoCraft R/G/B Curves + Levels Broadcast-Safe Grade
  grade(
    curve_r=[[0.0, 0.0], [0.55, 0.58], [1.0, 1.0]],
    curve_b=[[0.0, 0.0], [0.25, 0.28], [1.0, 0.96]],
    levels=[0.0, 1.02, 0.98],
    levels_out=[0.02, 0.98],
    saturation=-0.12,
    vignette=0.18
  )
}
