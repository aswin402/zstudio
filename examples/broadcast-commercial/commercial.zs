// Real-World Showcase 10: Broadcast Product Commercial & VFX Composite
// Demonstrates v0.0.6 FilmCraft + EffectCraft Superpowers in 100% Pure Native Blood:
//   - 254,016,000,000 ticks/sec exact broadcast timebase
//   - Nested Precomp (`hud_display`) perspective-warped onto angled screen via 4-point `corner_pin`
//   - True Shutter-Angle Motion Blur (`motion_blur(shutter=180, samples=5)`) in linear light
//   - Pure-Blood Safe Motion Expressions (`wiggle`, `sin`, `bass`, `@title_card.y` pick-whip)
//   - Beat-Reactive Particle Bursts (`particles`), Procedural `fractal_noise`, & `adjust` Grading Layer
//   - Broadcast Audio Channel Strip: Sidechain Ducking (`duck_by`), Compressor, 3-Band EQ & -14 LUFS
//   - Native `.srt` Karaoke Captions (`subs.srt`), SMPTE Timecode HUD, & `.otio`/`.edl` Interchange
// Open with Broadcast Scopes: ./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope vectorscope --at 1.90
// Open with RGB Parade:       ./target/zstudio-ui examples/broadcast-commercial/commercial.zs --scope parade --at 0.65
// Live Agent Co-Edit Watch:   ./target/zstudio-ui examples/broadcast-commercial/commercial.zs --watch
units("mm")

// 1. Dark cyber studio HDRI, warm+cool practical lights & subtle atmospheric fog
env("cyber", intensity=1.12, bg=true, blur=0.30)
light(type="rect", pos=[24, -22, 26], target=[0, 0, 10], color="#38bdf8", intensity=3.4, size=[18, 10])
light(type="point", pos=[-22, -16, 18], color="#f59e0b", intensity=3.8)
fog(color="#050812", density=0.0045)

// 2. Watertight 3D studio hardware hero (zero intersection clearances)
base = cyl(16.0, 3.0, 48, z0=0)
  | bevel(top_rim, 0.75, 3)
  | mat("carbon", tex_scale=0.6, clearcoat=0.72, clearcoat_roughness=0.08)

collar = torus(11.0, 1.35, 48, 20)
  | smooth(55)
  | move(0, 0, 4.6)
  | mat("gold", metallic=0.96, roughness=0.18, texture="brushed", anisotropy=0.55)

_cells = voronoi(0.45, edges=true)
_glow_mask = smoothstep(0.08, 0.88, _cells)
_rim = fresnel(2.5)
core = sphere(6.4, 36, 24, z0=6.2)
  | smooth(60)
  | mat("titanium", color="#0c1322", metallic=0.88, roughness=0.20)
  | shader(
      color=mix(_glow_mask, "#09101d", "#0ea5e9"),
      roughness=mix(_glow_mask, 0.30, 0.08),
      emissive=(_glow_mask * 0.85 + _rim * 0.55) * "#38bdf8",
      emissive_strength=3.8,
      bump=_cells,
      bump_strength=0.18
    )

optic_ring = torus(9.6, 0.85, 48, 20)
  | smooth(55)
  | rot(x, 22)
  | rot(y, -12)
  | move(0, 0, 12.8)
  | mat("glass", transmission=0.92, ior=1.54, dispersion=0.42, roughness=0.04, thickness=1.6)

// 3. Primary Composition: Broadcast Commercial (1280x720 @ 24fps, 3s)
comp "broadcast_commercial" 1280x720 @24fps 3s {
  bg("#050810")

  // True shutter-angle linear motion blur (skipped automatically in fast interactive preview)
  motion_blur(shutter=180, samples=5)

  // Broadcast Audio Channel Strip: 3-Band EQ + Compressor + Reverb + Limiter + -14 LUFS
  audio_fx(normalize=-14.0, comp_db=-12.0, comp_ratio=3.0, eq_low=2.0, eq_mid=0.5, eq_high=1.8, reverb=0.14, limiter=-1.0)

  // Subtle global anamorphic flare & camera shake driven by audio
  vfx(flare=0.28, flare_x=0.38, flare_y=0.40, flare_color="#38bdf8", flare_len=0.62, shake=0.8, shake_freq=7.0)
  react("vfx", "flare", band="bass", gain=0.35)

  // Sequence 1: Opening reveal with sidechain-ducked bed + kinetic title
  seq "open" 1.55s {
    sfx("chord", name="music_bed", at=0.0s, dur=1.55s, freq=220.0, gain=0.48, duck_by="lead_voice", duck_db=-9.0, duck_thresh=-24.0)
    sfx("chime", name="lead_voice", at=0.25s, dur=0.75s, freq=528.0, gain=0.68)
    sfx("kick", at=0.0s, dur=0.28s, freq=108.0, gain=0.72)
    sfx("kick", at=0.5s, dur=0.28s, freq=108.0, gain=0.72)
    sfx("riser", at=0.4s, dur=1.05s, freq=150.0, gain=0.42)

    stage3d(["base", "collar", "core", "optic_ring"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero3d", "camera_yaw", -48, 8, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 20, 28, ease="in_out_sine")
    anim("hero3d", "camera_pan_x", 0.48, 0.48, ease="linear")
    anim("hero3d", "camera_zoom", 0.96, 1.02, ease="in_out_sine")
    anim("optic_ring", "rot_z", 0, 180, ease="in_out_cubic")
    expr("hero3d", "camera_yaw", "value + wiggle(1.2, 3.0)")

    fractal_noise(name="atmo", kind="fbm", scale=140, octaves=3, evo=0.2, evo_speed=0.4, contrast=1.25, color="#040814", color2="#0ea5e9", x=0, y=0, w=1280, h=720, opacity=0.14, blend="screen", z=2)
    particles(name="sparks", preset="sparks", count=90, seed=17, origin_x=0.38, origin_y=0.48, spread_x=0.35, spread_y=0.28, speed=180, gravity=90, size=6.0, color="#f59e0b", color2="#38bdf8", burst="beat", trail=0.14, x=0, y=0, w=1280, h=720, opacity=0.85, blend="add", z=6)

    // Perspective-warped nested precomp HUD floating beside the 3D hero
    precomp("hud_display", name="holo_screen", x=0, y=0, w=1280, h=720, corner_pin=[[762, 132], [1224, 174], [1206, 488], [774, 454]], opacity=0.95, z=8)
    expr("holo_screen", "opacity", "clamp(0.86 + 0.10 * sin(time * 5.0) + bass * 0.12, 0.78, 1.0)")

    // Kinetic header + pick-whip linked subtitle tag
    text("ZSTUDIO V0.0.6", name="title_card", split="words", enter="slide_up", stagger=0.07s, enter_dur=0.35s, size=42, x=48, y=94, w=680, h=56, color="#f8fafc", z=9)
    text("FILMCRAFT + EFFECTCRAFT COMPOSITOR", name="badge_tag", size=16, x=48, y=148, w=640, h=24, color="#f59e0b", z=9)
    expr("badge_tag", "y", "@title_card.y + wiggle(1.8, 1.5)")
  }

  // Sequence 2: ZoomBlur cut into hero commercial showcase with bokeh + full broadcast grade
  seq "feature" after("open", -0.30s) 1.75s {
    transition("zoom_blur", dur=0.30s)

    sfx("chord", name="bed2", at=0.0s, dur=1.70s, freq=261.6, gain=0.46, duck_by="accent_chime", duck_db=-9.0, duck_thresh=-24.0)
    sfx("impact", at=0.12s, dur=0.72s, freq=70.0, gain=0.80)
    sfx("kick", at=0.25s, dur=0.28s, freq=108.0, gain=0.76)
    sfx("chime", name="accent_chime", at=0.55s, dur=0.85s, freq=659.2, gain=0.64)
    sfx("snare", at=0.75s, dur=0.20s, freq=180.0, gain=0.58)
    sfx("kick", at=1.25s, dur=0.28s, freq=108.0, gain=0.76)

    stage3d(["base", "collar", "core", "optic_ring"], name="hero_feat", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero_feat", "camera_yaw", 8, 68, ease="out_cubic")
    anim("hero_feat", "camera_pitch", 28, 19, ease="in_out_sine")
    anim("hero_feat", "camera_pan_x", 0.48, 0.48, ease="linear")
    anim("hero_feat", "camera_zoom", 1.02, 0.96, ease="in_out_sine")
    anim("optic_ring", "rot_z", 180, 420, ease="in_out_cubic")
    anim("collar", "rot_z", 0, 120, ease="in_out_sine")

    fractal_noise(name="atmo2", kind="turbulent", scale=128, octaves=3, evo=1.2, evo_speed=0.45, contrast=1.3, color="#050814", color2="#f59e0b", x=0, y=0, w=1280, h=720, opacity=0.14, blend="screen", z=2)
    particles(name="bokeh_field", preset="bokeh", count=48, seed=99, origin_x=0.50, origin_y=0.50, spread_x=0.90, spread_y=0.80, speed=42, gravity=-12, size=18.0, color="#38bdf8", color2="#f59e0b", burst="beat", x=0, y=0, w=1280, h=720, opacity=0.55, blend="add", z=5)
    particles(name="sparks_drop", preset="sparks", count=110, seed=31, origin_x=0.38, origin_y=0.48, spread_x=0.38, spread_y=0.30, speed=210, gravity=110, size=6.5, color="#f59e0b", color2="#22d3ee", burst="beat", trail=0.18, x=0, y=0, w=1280, h=720, opacity=0.90, blend="add", z=6)

    precomp("hud_display", name="holo_feat", x=0, y=0, w=1280, h=720, offset=-0.4s, corner_pin=[[748, 118], [1230, 166], [1208, 496], [762, 462]], opacity=0.96, z=8)
    text("BROADCAST COMMERCIAL ENGINE", name="feat_title", size=34, x=48, y=94, w=680, h=46, color="#f8fafc", z=9)
    text("CORNER-PIN PRECOMP  ·  DUCKED AUDIO  ·  SRT KARAOKE", name="feat_sub", size=15, x=48, y=144, w=680, h=24, color="#38bdf8", z=9)
  }

  // Non-destructive Adjustment Layer finishing pass applied cleanly under captions/HUD
  adjust(name="master_grade", preset="cinematic", exposure=0.05, contrast=0.10, halation=0.20, vignette=0.24, grain=0.06, z=10)

  // Broadcast SMPTE Timecode HUD (bottom-right safe corner) + Karaoke `.srt` Captions
  timecode(name="smpte_hud", x=1088, y=646, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
  captions(file="subs.srt", name="karaoke_subs", style="karaoke", size=28, color="#f8fafc", accent="#38bdf8", bg="#09090bd8", y=0.88, z=12)
}

// 4. Nested Precomp: Live Holographic Broadcast Telemetry Screen (warped via corner_pin above)
comp "hud_display" 640x360 @24fps 3s {
  bg("#070d1a")
  fractal_noise(name="hud_bg", kind="ridged", scale=72, octaves=3, evo=0.4, evo_speed=0.65, contrast=1.35, color="#060c18", color2="#0284c7", x=0, y=0, w=640, h=360, opacity=0.42, z=1)
  rect(name="hud_frame", x=14, y=14, w=612, h=332, rx=20, fill="#091122b8", stroke="#38bdf8", stroke_w=3.0, glow="#38bdf8", glow_blur=14, z=2)
  text("ZSTUDIO BROADCAST CORE", name="hud_title", size=28, x=38, y=38, w=560, h=40, color="#f8fafc", z=5)
  text("254.016 GHz EXACT TICKS  ·  REC.709 LINEAR", name="hud_sub", size=15, x=38, y=82, w=560, h=24, color="#38bdf8", z=5)

  // Live animated signal bars inside the precomp
  rect(name="bar1_bg", x=38, y=132, w=564, h=20, rx=10, fill="#1e293b", z=4)
  rect(name="bar1_fg", x=38, y=132, w=460, h=20, rx=10, fill="#22d3ee", fill_to="#a855f7", grad_dir="h", glow="#22d3ee", glow_blur=8, z=5)
  anim("bar1_fg", "scale_x", 0.35, 1.0, ease="in_out_cubic", yoyo=true)

  rect(name="bar2_bg", x=38, y=170, w=564, h=20, rx=10, fill="#1e293b", z=4)
  rect(name="bar2_fg", x=38, y=170, w=380, h=20, rx=10, fill="#f59e0b", fill_to="#f43f5e", grad_dir="h", glow="#f59e0b", glow_blur=8, z=5)
  anim("bar2_fg", "scale_x", 0.45, 0.96, ease="in_out_sine", yoyo=true)

  // Glowing waveform accent line
  path(name="hud_wave", d="M 38 268 L 120 268 L 154 222 L 192 302 L 234 240 L 278 278 L 328 214 L 376 296 L 424 248 L 474 268 L 602 268", stroke="#38bdf8", stroke_w=4.0, cap="round", join="round", glow="#38bdf8", glow_blur=10, z=6)
  anim("hud_wave", "draw_end", 0.0, 1.0, ease="in_out_cubic", dur=1.4s)
  text("CORNER-PIN PRECOMP  ·  LIVE SYNC", name="hud_foot", size=16, x=38, y=312, w=560, h=24, color="#94a3b8", z=5)
}
