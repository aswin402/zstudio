// ZStudio Showcase 7 — Editorial Vector+ Poster
// Pure-Blood Mesh Gradients, Pathfinder Booleans, Frosted Backdrop Blur, Glows & Curved Typography

_sun_ray = vrect(142, -3, 32, 6, 3)
_starburst = _sun_ray | prepeat_radial(16, 0, 0) | prot(11.25, 0, 0)

_outer_disc = vcircle(0, 0, 122)
_hero_star = vstar(0, 0, 152, 66, 8)
_inner_cut = vcircle(0, 0, 56)
_xor_ring = vcircle(0, 0, 92)
_crest_final = _outer_disc | punite(_hero_star) | psub(_inner_cut) | pxor(_xor_ring)

_orbit_seal = vcircle(0, 0, 196)
_badge_mark = vstar(0, 0, 10, 4.5, 5)

comp "poster" 1280x720 @30fps 2s {
  bg("#080b1f")

  // Vivid 3x3 linear-light Catmull-Rom mesh gradient backdrop
  rect(
    name="mesh_bg",
    x=0, y=0, w=1280, h=720,
    mesh_colors=[
      ["#090d28", "#1d1b5f", "#0b6e8a"],
      ["#1f124d", "#0096c7", "#ff4d6d"],
      ["#131c44", "#ff758f", "#ffbe0b"]
    ],
    z=0
  )

  // Subtle architectural drafting guides behind the emblem
  circle(name="guide_outer", cx=930, cy=360, r=244, stroke="#ffffff33", stroke_w=1.5, dash=[8, 8], cap="round", z=1)
  circle(name="guide_mid", cx=930, cy=360, r=196, stroke="#ffffff26", stroke_w=1.0, z=1)
  line(name="guide_h", x0=670, y0=360, x1=1200, y1=360, stroke="#ffffff1f", stroke_w=1.0, dash=[6, 6], z=1)
  line(name="guide_v", x0=930, y0=90, x1=930, y1=630, stroke="#ffffff1f", stroke_w=1.0, dash=[6, 6], z=1)

  // Hero VectorCraft Pathfinder emblem with radial starburst & outer cyan glow
  path(
    name="starburst",
    poly=_starburst,
    x=930, y=360,
    fill="#ffd166cc",
    glow="#ffbe0b",
    glow_blur=14,
    glow_intensity=0.8,
    z=2
  )
  path(
    name="emblem_crest",
    poly=_crest_final,
    x=930, y=360,
    fill="#f8fafc",
    fill_rule="evenodd",
    glow="#00e5ff",
    glow_blur=24,
    glow_intensity=1.35,
    z=4
  )
  polygon(
    name="emblem_core",
    cx=930, cy=360, r=42, sides=6,
    grad_stops=[[0.0, "#ff4d6d"], [0.55, "#ff8c42"], [1.0, "#ffd166"]],
    grad_type="linear",
    grad_dir="d",
    stroke="#ffffffcc",
    stroke_w=2.0,
    inner_glow="#ffffff",
    inner_glow_blur=10,
    z=5
  )
  circle(name="emblem_eye", cx=930, cy=360, r=13, fill="#090d28", stroke="#00e5ff", stroke_w=2.5, z=6)

  // Subtle decorative orbital nodes
  circle(name="node_ne", cx=1103, cy=188, r=8, fill="#00e5ff", glow="#00e5ff", glow_blur=12, z=5)
  circle(name="node_sw", cx=757, cy=532, r=6, fill="#ffd166", glow="#ffd166", glow_blur=10, z=5)
  star(name="spark_top", cx=1158, cy=144, outer=18, inner=6, points=4, fill="#ffffff", glow="#ffffff", glow_blur=14, z=5)

  // Curved circular seal typography following the orbital ring
  text_on_path(
    "ZSTUDIO  *  VECTOR+  *  PATHFINDER  *  PURE BLOOD",
    path=_orbit_seal,
    x=930, y=360,
    size=17,
    offset=0.51,
    spacing=1.6,
    color="#f8fafce6",
    z=7
  )

  // Floating frosted-glass editorial card with real backdrop blur
  rect(
    name="glass_card",
    x=72, y=104, w=574, h=512, rx=28,
    fill="#0c122e36",
    stroke="#ffffff60",
    stroke_w=1.5,
    backdrop_blur=16,
    shadow="#050817b8",
    shadow_x=0,
    shadow_y=22,
    shadow_blur=34,
    z=8
  )

  // Card header pill + inline SVG geometric diamond badge
  rect(
    name="kicker_pill",
    x=120, y=156, w=292, h=36, rx=18,
    fill="#ffffff22",
    stroke="#ffffff55",
    stroke_w=1.0,
    z=9
  )
  svg(
    name="kicker_icon",
    text="<svg width='24' height='24'><polygon points='12,2 22,12 12,22 2,12' fill='#00e5ff'/><circle cx='12' cy='12' r='4' fill='#090d28'/></svg>",
    x=134, y=162, w=24, h=24,
    z=10
  )
  text("ISSUE 07  /  VECTOR+ PHASE 1", name="kicker_text", x=168, y=167, w=232, h=24, size=14, color="#e2e8f0", z=10)

  // Editorial display headline
  text("PURE NATIVE", name="headline_a", x=120, y=218, w=480, h=82, size=62, color="#ffffff", z=10)
  text("VECTOR CRAFT", name="headline_b", x=120, y=290, w=480, h=82, size=62, color="#00e5ff", z=10)

  // Dashed editorial rule
  line(name="rule_dash", x0=120, y0=386, x1=598, y1=386, stroke="#ffffff66", stroke_w=2.0, dash=[10, 6], cap="round", z=10)

  // Feature specification rows inside frosted card
  path(name="dot_1", poly=_badge_mark, x=132, y=424, fill="#ffd166", z=10)
  text("3x3 Linear-Light Mesh Gradients", name="feat_1", x=156, y=414, w=430, h=28, size=20, color="#f1f5f9", z=10)

  polygon(name="dot_2", cx=132, cy=464, r=8, sides=6, fill="#00e5ff", z=10)
  text("Exact Pathfinder Booleans & Repeaters", name="feat_2", x=156, y=454, w=430, h=28, size=20, color="#f1f5f9", z=10)

  circle(name="dot_3", cx=132, cy=504, r=7, fill="#ff5d73", z=10)
  text("Frosted Backdrop Blur & Outer Glows", name="feat_3", x=156, y=494, w=430, h=28, size=20, color="#f1f5f9", z=10)

  // Multi-stop bottom gradient accent bar
  rect(
    name="accent_bar",
    x=120, y=546, w=478, h=8, rx=4,
    grad_stops=[[0.0, "#00e5ff"], [0.5, "#ff4d6d"], [1.0, "#ffd166"]],
    grad_type="linear",
    grad_dir="h",
    z=10
  )
  text("100% PURE BLOOD 0.0.24  |  ZERO C DEPS", name="footer_text", x=120, y=568, w=478, h=22, size=13, color="#cbd5e1", z=10)

  // Subtle living motion for video/preview scrubbing
  anim("emblem_crest", "rotation_deg", 0, 12, ease="in_out_sine", start=0s, dur=2s)
  anim("starburst", "rotation_deg", 0, -10, ease="in_out_sine", start=0s, dur=2s)
}
