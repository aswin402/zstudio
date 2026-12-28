// Real-World Showcase 11: Modular Spline Cinema Launch & Interactive Direct-Manipulation Studio
// Demonstrates v0.0.7 Superpowers in 100% Pure Native Blood:
//   - Modular `.zs` multi-file `import "lib/studio_theme.zs"` (shared palette, HDRI, lights & `def` macros)
//   - 3D Catmull-Rom Arc-Length Spline Camera Rail (`follow_path(..., look_at="core", bank=6.0)`)
//   - Editable Cubic-Bezier Curves (`--graph --graph-track 0`) & Interactive Viewport Gizmos (`--gizmo move`)
//   - Universal Pure-Blood ITU-T H.264 Constrained Baseline CAVLC `.mp4` Export (zero FFmpeg)
//   - AI-Agent Visual/Broadcast QA (`zstudio audit`) & Perceptual SSIM Diff (`zstudio diff`)
// Open with Interactive Gizmo:  ./target/zstudio-ui examples/spline-cinema-launch/launch.zs --gizmo move --at 1.65
// Open with Editable Curves:    ./target/zstudio-ui examples/spline-cinema-launch/launch.zs --graph --graph-track 0 --at 1.65
// Export universal H.264 MP4:   ./target/zstudio eval --strict --out out/launch.mp4 examples/spline-cinema-launch/launch.zs
// Run automated QA audit:       ./target/zstudio audit --strict examples/spline-cinema-launch/launch.zs --at 1.65
import "lib/studio_theme.zs"

// Watertight 3D precision gyroscope core built with imported `bezel_ring` macro
plinth = cyl(15.5, 2.8, 48, z0=0)
  | bevel(top_rim, 0.7, 3)
  | mat("carbon", tex_scale=0.62, clearcoat=0.76, clearcoat_roughness=0.08)

gyro_outer = bezel_ring(11.6, 1.15, 16, -8, 12.2)
  | mat("gold", metallic=0.96, roughness=0.18, texture="brushed", anisotropy=0.55)

gyro_glass = bezel_ring(14.4, 0.80, -14, 12, 12.2)
  | mat("glass", transmission=0.92, ior=1.55, dispersion=0.45, roughness=0.04, thickness=1.6)

_cells = voronoi(0.46, edges=true)
_veins = smoothstep(0.08, 0.88, _cells)
_rim = fresnel(2.5)
core = sphere(6.6, 36, 24, z0=5.6)
  | smooth(60)
  | mat("titanium", color="#0a1220", metallic=0.86, roughness=0.20)
  | shader(
      color=mix(_veins, "#08101c", "#0ea5e9"),
      roughness=mix(_veins, 0.30, 0.08),
      emissive=(_veins * 0.88 + _rim * 0.55) * BRAND_ACCENT,
      emissive_strength=4.0,
      bump=_cells,
      bump_strength=0.18
    )

comp "spline_launch" 1280x720 @24fps 3s {
  bg("#050810")
  audio_fx(normalize=-14.0, comp_db=-12.0, comp_ratio=3.0, eq_low=2.0, eq_high=1.6, reverb=0.15, limiter=-1.0)
  vfx(flare=0.30, flare_x=0.42, flare_y=0.44, flare_color=BRAND_ACCENT, flare_len=0.66)
  react("vfx", "flare", band="bass", gain=0.32)

  seq "flythrough" 3s {
    sfx("chord", name="pad_bed", at=0.0s, dur=2.9s, freq=220.0, gain=0.46, duck_by="lead_hit", duck_db=-8.5, duck_thresh=-24.0)
    sfx("kick", at=0.0s, dur=0.28s, freq=108.0, gain=0.72)
    sfx("kick", at=0.5s, dur=0.28s, freq=108.0, gain=0.72)
    sfx("chime", name="lead_hit", at=0.75s, dur=0.85s, freq=528.0, gain=0.64)
    sfx("kick", at=1.0s, dur=0.28s, freq=108.0, gain=0.72)
    sfx("impact", at=1.5s, dur=0.72s, freq=72.0, gain=0.78)
    sfx("snare", at=2.0s, dur=0.20s, freq=180.0, gain=0.55)
    sfx("kick", at=2.5s, dur=0.28s, freq=108.0, gain=0.72)

    stage3d(["plinth", "gyro_outer", "gyro_glass", "core"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)

    // 3D Catmull-Rom arc-length spline camera rail sweeping around the hero while locked onto `core`
    follow_path("hero3d", points=[[-36, -42, 24], [-10, -52, 28], [28, -40, 22], [44, -12, 18], [32, 26, 26]], look_at="core", bank=5.0)

    // Smooth cubic-Bezier per-part & floating card tracks (directly editable in the Graph Editor!)
    anim("gyro_outer", "rot_z", 0, 360, ease="bezier(0.22, 0.90, 0.36, 1.00)")
    anim("gyro_glass", "rot_y", 0, -270, ease="bezier(0.65, 0.00, 0.35, 1.00)")
    anim("core", "move_z", 0.0, 1.5, ease="in_out_sine", yoyo=true)

    particles(name="sparks", preset="sparks", count=95, seed=21, origin_x=0.44, origin_y=0.48, spread_x=0.38, spread_y=0.28, speed=190, gravity=95, size=6.0, color=BRAND_WARM, color2=BRAND_ACCENT, burst="beat", trail=0.14, x=0, y=0, w=1280, h=720, opacity=0.85, blend="add", z=5)

    // Floating frosted-glass spec card (default selectable 2D layer for direct-manipulation gizmos!)
    rect(name="spec_card", x=812, y=156, w=404, h=220, rx=18, fill="#081020b4", stroke="#38bdf870", stroke_w=1.5, backdrop_blur=14, shadow="#00000077", shadow_y=12, shadow_blur=24, z=8)
    anim("spec_card", "y", 44.0, 0.0, ease="bezier(0.22, 0.90, 0.36, 1.00)", dur=1.4s)
    text("ZSTUDIO V0.0.7", name="card_title", size=24, x=840, y=184, w=350, h=32, color=BRAND_INK, z=9)
    text("PURE-BLOOD H.264  ·  SPLINE RAILS", name="card_sub", size=14, x=840, y=222, w=350, h=22, color=BRAND_ACCENT, z=9)
    rect(name="card_div", x=840, y=258, w=348, h=2, rx=1, fill="#38bdf844", z=9)
    text("AVC CONSTRAINED BASELINE", name="m1", size=14, x=840, y=278, w=350, h=22, color="#e2e8f0", z=9)
    text("DIRECT GIZMOS + BEZIER HANDLES", name="m2", size=14, x=840, y=306, w=350, h=22, color="#94a3b8", z=9)
    text("OPTICAL TRACKER + SSIM AUDIT", name="m3", size=14, x=840, y=334, w=350, h=22, color=BRAND_WARM, z=9)

    text("SPLINE CINEMA LAUNCH", name="hero_title", split="words", enter="slide_up", stagger=0.07s, enter_dur=0.38s, size=38, x=48, y=72, w=680, h=52, color=BRAND_INK, z=9)
    text("MODULAR IMPORT  ·  FOLLOW PATH  ·  LIVE AUDIO", name="hero_sub", size=15, x=48, y=126, w=660, h=24, color=BRAND_ACCENT, z=9)
  }

  grade(preset="cinematic", exposure=0.05, contrast=0.08, saturation=-0.18, halation=0.16, vignette=0.22, grain=0.05)
  timecode(name="smpte_hud", x=1088, y=646, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
  captions(file="subs.srt", name="subs", style="karaoke", size=28, color=BRAND_INK, accent=BRAND_ACCENT, bg="#09090bd8", y=0.88, z=12)
}
