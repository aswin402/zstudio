// Real-World Showcase 15 (v0.2.0 Flagship): PhotoCraft + FilmCraft Pro Finishing & NLE Studio
// Demonstrates v0.2.0 Capabilities in 100% Pure Native Blood (`caps: []` across all 9 engine packages):
//   - PhotoCraft: 27 ISO/PSD Blend Modes (`color_dodge`, `screen`, `luminosity`), SDF `bevel_emboss` & `inner_shadow`,
//                 Animated MLS `puppet_pins` Warp, `liquify` Twirl, `smart_sharpen`, OkLab `color_match`,
//                 Per-Channel `curve_r`/`curve_g`/`curve_b` + `levels`, and Layered `.psd` Export (24th format)
//   - FilmCraft:  Named Timeline `marker(...)`, `multicam(...)` Angle Switching, STFT Voice Polish (`denoise`/`gate_db`/`deess`),
//                 Animated Mixer `gain`/`pan` Curves, J/L-Cut Offsets, and Apple/Resolve `.fcpxml` v1.10 Export (25th format)
// Open Curves & Markers UI:   ./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --color --curve r --dopesheet --at 0.85
// Open Puppet Warp Pin UI:    ./target/zstudio-ui examples/photocraft-filmcraft-studio/studio_pro.zs --gizmo warp --layer warp_ribbon --at 0.85
// Export PNG + PSD + FCPXML:  ./target/zstudio eval --strict --out out/studio_pro.png --out out/studio_pro.psd --out out/studio_pro.fcpxml examples/photocraft-filmcraft-studio/studio_pro.zs
units("mm")

// 1. Studio Showroom HDRI + Dual Cyan/Amber Softbox Lighting
env("showroom", intensity=0.82, rot=28, bg=false, blur=0.25)
light(type="rect", pos=[-20, -24, 24], target=[0, 0, 10], color="#38bdf8", intensity=4.2, size=[18, 10])
light(type="rect", pos=[22, -16, 22], target=[0, 0, 10], color="#f59e0b", intensity=3.8, size=[16, 9])
light(type="point", pos=[0, 18, 28], color="#e0f2fe", intensity=2.6)

// 2. Watertight 3D Machined Cinema Lens & Optical Prism Centerpiece (zero rest-pose overlaps)
base_plinth = cyl(15.5, 2.8, 56, z0=0)
  | bevel(top_rim, 0.7, 3)
  | mat("carbon_base", color="#111620", metallic=0.25, roughness=0.34, texture="carbon", tex_scale=0.55, clearcoat=0.72)

lens_barrel = cyl(9.2, 8.6, 56, z0=3.2)
  | bevel(top_rim, 0.55, 2)
  | bevel(bottom_rim, 0.45, 2)
  | mat("titanium_barrel", color="#262e3d", metallic=0.92, roughness=0.20, texture="brushed")

gold_collar = torus(9.6, 0.85, 52, 20)
  | smooth(55)
  | move(0, 0, 12.7)
  | mat("gold_ring", color="#f6c76b", metallic=0.96, roughness=0.14, texture="brushed")

optical_prism = icosphere(4.6, 2)
  | smooth(60)
  | move(0, 0, 18.8)
  | mat("prism_glass", color="#7dd3fc", metallic=0.05, roughness=0.04, transmission=0.90, ior=1.58, dispersion=0.45, thickness=2.2)

// 3. Primary Composition (defined FIRST so zstudio-ui / CLI render selects it by default)
comp "studio_pro" 1280x720 @24fps 3s {
  bg("#070a12")

  // FilmCraft Color-Coded Timeline Markers (rendered on UI ruler & exported to .fcpxml / .otio)
  marker(at=0.0s, label="Intro", color="#38bdf8", dur=0.2s, kind="chapter")
  marker(at=0.85s, label="Warp Peak", color="#f59e0b", dur=0.15s, kind="point")
  marker(at=1.65s, label="Cam Cut B", color="#a855f7", dur=0.2s, kind="chapter")
  marker(at=2.50s, label="Resolve", color="#10b981", dur=0.15s, kind="comment")

  // FilmCraft STFT Spectral Voice Denoise + Gate + LR4 De-Esser + Broadcast -14 LUFS Master
  audio_fx(normalize=-14.0, denoise=0.20, gate_db=-52.0, deess=0.25, comp_db=-12.0, comp_ratio=2.8, eq_low=1.4, eq_mid=0.3, eq_high=1.2, reverb=0.16, limiter=-1.0)

  // PhotoCraft Per-Channel R/G/B Curves + Levels Split-Tone Film Grade (broadcast-safe gamut)
  grade(
    curve_r=[[0.0, 0.0], [0.25, 0.23], [0.55, 0.59], [0.80, 0.85], [1.0, 1.0]],
    curve_g=[[0.0, 0.0], [0.50, 0.50], [1.0, 1.0]],
    curve_b=[[0.0, 0.0], [0.25, 0.29], [0.65, 0.63], [1.0, 0.95]],
    levels=[0.0, 1.04, 0.98],
    levels_out=[0.025, 0.98],
    saturation=-0.22,
    halation=0.14,
    vignette=0.18,
    grain=0.03
  )

  // PhotoCraft Liquify Twirl Atmospheric Backdrop (`blend="screen"`)
  rect(
    name="liquify_aura",
    x=180, y=60, w=920, h=600, rx=280, z=1,
    fill="#103654", fill_to="#42200a", grad_dir="h",
    opacity=0.40, blend="screen",
    liquify=[["twirl", 460, 300, 260, 0.55]]
  )

  // 3D Cinema Lens & Dispersive Prism Hero with PhotoCraft Smart Sharpen
  stage3d(
    ["base_plinth", "lens_barrel", "gold_collar", "optical_prism"],
    name="hero3d", view="iso", transparent=true,
    x=160, y=10, w=960, h=640, z=2,
    sharpen=0.35, sharpen_radius=1.4
  )
  anim("hero3d", "camera_yaw", -38, 12, start=0s, dur=3s, ease="in_out_cubic")
  anim("hero3d", "camera_pitch", 20, 15, start=0s, dur=3s, ease="in_out_sine")
  anim("optical_prism", "rot_z", 0, 140, start=0s, dur=3s, ease="in_out_sine")

  // PhotoCraft 27-Mode Color Dodge Luminous Halo Accent (`blend="color_dodge"`)
  circle(
    name="dodge_flare",
    cx=640, cy=255, r=140, z=3,
    fill="#244d8f", opacity=0.32, blur=36,
    blend="color_dodge"
  )

  // PhotoCraft Animated MLS Puppet Warp Ribbon (interactive via `--gizmo warp --layer warp_ribbon`)
  rect(
    name="warp_ribbon",
    x=180, y=496, w=920, h=48, rx=24, z=4,
    fill="#2484b5", fill_to="#cf8630", grad_dir="h",
    opacity=0.88,
    bevel_emboss=true, bevel_depth=4, bevel_size=6, bevel_angle=125, bevel_altitude=36,
    puppet_pins=[[260, 520, 260, 496], [510, 520, 510, 558], [770, 520, 770, 482], [1020, 520, 1020, 536]]
  )
  anim("warp_ribbon", "pin_1_y", 558, 488, start=0s, dur=3s, ease="in_out_sine", yoyo=true)
  anim("warp_ribbon", "pin_2_y", 482, 552, start=0s, dur=3s, ease="in_out_sine", yoyo=true)

  // PhotoCraft SDF Bevel & Emboss + Inner Shadow Sculptural Studio Badge
  rect(
    name="emblem_badge",
    x=52, y=578, w=452, h=96, rx=18, z=7,
    fill="#111827d8", stroke="#38bdf866", stroke_w=1.4,
    backdrop_blur=10,
    bevel_emboss=true, bevel_depth=5, bevel_size=7, bevel_angle=125, bevel_altitude=38, bevel_hi="#e0f2fe", bevel_sh="#020617",
    inner_shadow="#000000a8", inner_shadow_x=2, inner_shadow_y=3, inner_shadow_blur=8
  )
  audio_bars(name="music_spec", x=72, y=594, w=196, h=64, bands=16, gap=4, rx=3, mirror=true, gain=2.6, fill="#38bdf8", fill_to="#f59e0b", grad_dir="h", glow="#38bdf8", glow_blur=8, z=8)
  text("ZSTUDIO V0.2.0", name="badge_t", size=20, x=284, y=596, w=206, h=26, color="#f8fafc", z=9)
  text("PHOTOCRAFT + FILMCRAFT", name="badge_s", size=11, x=284, y=628, w=206, h=20, color="#7dd3fc", z=9)

  // FilmCraft Multicam Picture-in-Picture Monitor (switches from Angle A -> Angle B at 1.65s!)
  rect(
    name="pip_frame",
    x=888, y=52, w=274, h=172, rx=14, z=7,
    fill="#090d16d8", stroke="#f59e0b55", stroke_w=1.4,
    inner_shadow="#000000a0", inner_shadow_x=0, inner_shadow_y=3, inner_shadow_blur=8
  )
  multicam(
    ["cam_wide", "cam_macro"],
    cuts=[[0s, 0], [1.65s, 1]],
    name="cam_pip", x=898, y=62, w=254, h=130, z=8
  )
  text("MULTICAM FEED  A / B", name="pip_lbl", size=11, x=902, y=198, w=244, h=18, color="#e4e4e7", z=9)

  // Hero Editorial Typography
  text("PHOTOCRAFT + FILMCRAFT", name="title", split="words", enter="slide_up", stagger=0.06s, enter_dur=0.35s, size=36, x=52, y=54, w=760, h=48, color="#f8fafc", z=10)
  text("27 BLENDS  |  PUPPET WARP  |  RGB CURVES  |  OPTICAL FLOW  |  PSD + FCPXML", name="sub", size=13, x=52, y=104, w=820, h=24, color="#7dd3fc", z=10)

  // Pure-Blood 3-Track Polyphonic Score with Automated Gain/Pan Curves & J/L-Cut Offsets
  score("Dm9:h Bbmaj7:h C6:h", patch="pad", name="warm_pad", at=0.0s, gain=0.48, j_cut=-0.04s, l_cut=0.08s, duck_by="lead_keys", duck_db=-6.5, duck_thresh=-24.0)
  score("D4:q F4:q A4:q. C5:e A4:q G4:q", patch="epiano", name="lead_keys", at=0.10s, gain=0.56)
  score("D2:h Bb1:h C2:h", patch="808", name="bass_808", at=0.0s, gain=0.58)
  anim("warm_pad", "gain", 0.34, 0.62, start=0s, dur=3s, ease="in_out_sine")
  anim("lead_keys", "pan", -0.35, 0.35, start=0s, dur=3s, ease="in_out_sine")

  // Two Adjacent Trimmable NLE Sequences for Dopesheet + FCPXML Cut Verification
  seq "act_1_warp" 1.65s {
    rect(
      name="act1_pill",
      x=526, y=600, w=292, h=52, rx=14, z=8,
      fill="#162032d8", stroke="#38bdf866", stroke_w=1.2,
      color_match="hero3d", color_match_strength=0.35,
      bevel_emboss=true, bevel_depth=3, bevel_size=4
    )
    text("ACT 1  |  PUPPET WARP + CAM A", name="act1_txt", size=12, x=546, y=619, w=258, h=18, color="#e0f2fe", z=9)
  }

  seq "act_2_cut" after("act_1_warp", 0s) 1.35s {
    rect(
      name="match_pill",
      x=526, y=600, w=292, h=52, rx=14, z=8,
      fill="#1e293bd8", stroke="#a855f766", stroke_w=1.2,
      color_match="hero3d", color_match_strength=0.35,
      bevel_emboss=true, bevel_depth=3, bevel_size=4
    )
    text("ACT 2  |  CAM B + OKLAB MATCH", name="match_txt", size=12, x=546, y=619, w=258, h=18, color="#f8fafc", z=9)
  }

  timecode(name="smpte_hud", x=1084, y=642, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
}

// 4. Multicam Angle Precomps (defined AFTER primary comp)
comp "cam_wide" 254x130 @24fps 3s {
  bg("#0b1829")
  rect(name="cw_grid", x=12, y=12, w=230, h=106, rx=10, fill="#112640", stroke="#38bdf866", stroke_w=1.5, z=1)
  circle(name="cw_dot", cx=127, cy=65, r=28, fill="#1a85b8", glow="#38bdf8", glow_blur=14, z=2)
  text("ANGLE A  |  WIDE", name="cw_lbl", size=12, x=24, y=22, w=180, h=18, color="#bae6fd", z=3)
}

comp "cam_macro" 254x130 @24fps 3s {
  bg("#21140b")
  rect(name="cm_grid", x=12, y=12, w=230, h=106, rx=10, fill="#331d0e", stroke="#f59e0b88", stroke_w=1.5, z=1)
  circle(name="cm_dot", cx=127, cy=65, r=32, fill="#d98626", glow="#f59e0b", glow_blur=16, z=2)
  text("ANGLE B  |  MACRO", name="cm_lbl", size=12, x=24, y=22, w=180, h=18, color="#fde68a", z=3)
}
