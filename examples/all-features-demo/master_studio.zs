// ZStudio Grand Unified All-Features Demo (`master_studio.zs`)
// Exercises EVERY ZStudio pillar together in one strict-linted pure-Blood script:
//   - 3D CAD & Worlds: Watertight terrain, Poisson scatter, curved bevels, involute gear, Voronoi shatter
//   - MaterialCraft + TextureCraft: Atlas UV, 16-core BVH Bake, Smart Wear/Dirt, PBR graphs, seam-free 3D Paint
//   - Volumetric Path Tracing: Backlit dual-color volumetric god rays (`--mode pathtrace`)
//   - Animation, IK & Physics: 2-bone IK arm, deterministic Voronoi shard rigid-body burst, spline camera orbit
//   - PhotoCraft + EffectCraft: 27 blends, SDF Bevel & Emboss, MLS Puppet Warp, Liquify, RGB Curves + Levels, Particles
//   - FilmCraft NLE & Music: Markers, Multicam A/B PiP, ZoomBlur cut, 4-track Polyphonic Synth, STFT DSP, Karaoke SRT, Timecode
// Run full comparison export: ./examples/all-features-demo/run_all_comparisons.sh
units("mm")

// 1. Lighting & Volumetric Participating Media (dark fog color keeps Shaded high-contrast & Pathtrace god rays vivid!)
env("cyber", intensity=0.58, rot=24, bg=false, blur=0.30)
light(type="spot", pos=[-14, 18, 38], target=[0, -2, 8], color="#38bdf8", intensity=28.0, angle=34, penumbra=0.34, shadow=true)
light(type="spot", pos=[20, 16, 36], target=[-2, -2, 8], color="#f59e0b", intensity=28.0, angle=32, penumbra=0.36, shadow=true)
light(type="rect", pos=[-18, -24, 24], target=[0, 0, 10], color="#f1f5f9", intensity=3.2, size=[18, 10])
fog(color="#081424", density=0.008, volumetric=true, anisotropy=0.72, steps=18)

// 2. Watertight Procedural Canyon Terrain + MaterialCraft Mossy Stone PBR + Poisson Scattered Crystals
ground = terrain(40.0, 40.0, 4.6, res=24, scale=0.075, octaves=4, kind="canyon", seed=11)
  | unwrap("atlas", angle=52, margin=4, size=256)
  | pbr_mat("mossy_stone", size=256, scale=3, seed=11)

_crystal_proto = cone(0.85, 0.12, 3.8, 6, z0=0) | scale(1.0, 0.80, 1.0)
crystals = ground
  | scatter(_crystal_proto, count=12, min_dist=6.2, scale_min=0.72, scale_max=1.22, align="normal", seed=19)
  | move(0, 0, 0.45)
  | mat("crystal_spire", color="#38bdf8", metallic=0.18, roughness=0.14, transmission=0.55, ior=1.55, emissive="#0ea5e9", emissive_strength=1.5)

// 3. BVH-Baked Smart Worn-Titanium Mechanical Core + Seam-Free 3D Paint + Aged Brass Gear + Hammered Copper Orb
_slot = box(14.5, 4.0, 3.2) | move(0, 0, 8.6)
_bore = cyl(3.8, 4.6, 28, z0=10.5)
forge_core = box(11.6, 11.6, 7.6)
  | move(0, 0, 9.0)
  | bevel(vertical, 1.3, 3)
  | bevel(top_rim, 0.65, 2)
  | cut(_slot)
  | cut(_bore)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | bake(size=256, ao_samples=12, thickness_samples=10, curvature=1.25, dilation=8, seed=7)
  | smart_mat("worn_titanium", size=256, scale=4, wear=0.76, dirt=0.60, dust=0.12, ao_samples=12, seed=7)
  | paint3d(pos=[4.6, -5.6, 10.2], dir=[-0.4, 0.9, -0.1], radius=2.4, color="#f59e0b", opacity=0.92, hardness=0.55)
  | paint3d(pos=[-4.6, -5.6, 7.6], dir=[0.4, 0.9, -0.1], radius=2.2, color="#38bdf8", opacity=0.88, hardness=0.55)

brass_gear = gear(18, 0.78, 2.2, bore=8.8)
  | move(0, 0, 14.3)
  | unwrap("atlas", angle=48, margin=4, size=256)
  | smart_mat("aged_brass", size=256, scale=4, wear=0.70, dirt=0.55, ao_samples=10, seed=19)

copper_orb = icosphere(3.1, 2)
  | smooth(60)
  | move(0, 0, 19.2)
  | unwrap("atlas", angle=52, margin=4, size=256)
  | pbr_mat("hammered_copper", size=256, scale=4, seed=23)

// 4. Sculpted Cathedral Portal Arch behind the forge core
_ring = torus(10.6, 0.95, 48, 18) | smooth(55)
_fin = box(1.2, 3.2, 1.2) | move(0, 11.8, 0)
portal_arch = (_ring | add(_fin) | add(_fin | rot(z, 28)) | add(_fin | rot(z, -28)))
  | rot(x, 80)
  | rot(z, -16)
  | move(0, 10.6, 16.2)
  | mat("gold_arch", color="#f6c76b", metallic=0.95, roughness=0.16, texture="brushed")

// 5. Analytical 2-Bone IK Articulated Robot Arm positioned boldly in the left foreground
ik_base = cyl(2.4, 1.8, 24, z0=5.2)
  | move(-13.5, -8.5, 0.0)
  | mat("arm_base", color="#1e293b", metallic=0.82, roughness=0.28)
arm_upper = cyl(0.85, 6.2, 20, z0=7.4)
  | move(-13.5, -8.5, 0.0)
  | mat("arm_upper", color="#e2e8f0", metallic=0.88, roughness=0.22)
arm_lower = cyl(0.72, 5.6, 20, z0=14.0)
  | move(-13.5, -8.5, 0.0)
  | mat("arm_lower", color="#f59e0b", metallic=0.90, roughness=0.20)
arm_tip = sphere(1.05, 18, 12)
  | move(-13.5, -8.5, 20.8)
  | mat("arm_tip", color="#38bdf8", metallic=0.20, roughness=0.15, emissive="#38bdf8", emissive_strength=3.0)

// 6. Watertight 3D Voronoi-Shattered Relic (4 shards driven by deterministic 3D rigid-body physics)
_relic = box(3.8, 3.8, 3.8)
  | bevel(all, 0.28, 1)
  | move(11.8, -1.5, 13.5)
  | mat("glass_relic", color="#7dd3fc", metallic=0.12, roughness=0.06, transmission=0.86, ior=1.54, dispersion=0.40)
group("shard", _relic | shatter(pieces=4, seed=7, gap=0.26))

// 7. Primary 3-Second All-Features Video, Motion, PhotoCraft, NLE & Polyphonic Music Composition
comp "master_studio" 1280x720 @24fps 3s {
  bg("#070b14")

  // Color-coded FilmCraft Timeline Markers
  marker(at=0.0s, label="Intro", color="#38bdf8", dur=0.15s, kind="chapter")
  marker(at=0.95s, label="IK + Burst", color="#f59e0b", dur=0.15s, kind="point")
  marker(at=1.65s, label="Multicam B", color="#a855f7", dur=0.20s, kind="chapter")
  marker(at=2.55s, label="Resolve", color="#10b981", dur=0.15s, kind="comment")

  // STFT Spectral Voice Polish + Broadcast -14 LUFS Mastering Chain
  audio_fx(normalize=-14.0, denoise=0.18, gate_db=-52.0, deess=0.22, comp_db=-12.0, comp_ratio=2.8, eq_low=1.4, eq_high=1.2, reverb=0.16, limiter=-1.0)

  // PhotoCraft R/G/B Curves + Levels Broadcast-Safe Cinema Split-Tone
  grade(
    curve_r=[[0.0, 0.0], [0.25, 0.23], [0.55, 0.59], [0.80, 0.85], [1.0, 1.0]],
    curve_g=[[0.0, 0.0], [0.50, 0.50], [1.0, 1.0]],
    curve_b=[[0.0, 0.0], [0.25, 0.28], [0.65, 0.63], [1.0, 0.95]],
    levels=[0.0, 1.04, 0.98],
    levels_out=[0.025, 0.98],
    saturation=-0.20,
    halation=0.14,
    vignette=0.18,
    grain=0.025
  )

  // Analytical 2-Bone IK Chain reaching dynamically toward the forge core
  ik("robot_ik", upper="arm_upper", lower="arm_lower", end="arm_tip", root=[-13.5, -8.5, 7.2], len_upper=6.2, len_lower=5.6, target=[-5.8, -6.5, 14.4], pole=[-14.0, -14.5, 14.5])
  anim("robot_ik", "target_z", 12.2, 16.8, start=0s, dur=3s, ease="in_out_sine", yoyo=true)
  anim("robot_ik", "target_y", -9.5, -3.5, start=0s, dur=3s, ease="in_out_sine", yoyo=true)

  // Deterministic 3D Rigid-Body Burst on Voronoi Shards
  physics_world(gravity=-36.0, floor_z=5.6, substeps=160)
  physics("shard_0", shape="box", mass=1.0, restitution=0.52, vel=[-3.2, -2.8, 6.0], ang_vel=[1.6, -1.2, 0.8], start=0.25s)
  physics("shard_1", shape="box", mass=1.0, restitution=0.52, vel=[4.2, -2.2, 6.8], ang_vel=[-1.4, 1.8, -1.0], start=0.25s)
  physics("shard_2", shape="box", mass=1.0, restitution=0.52, vel=[-2.6, 3.6, 7.2], ang_vel=[1.2, 1.4, -1.3], start=0.25s)
  physics("shard_3", shape="box", mass=1.0, restitution=0.52, vel=[3.6, 3.2, 5.8], ang_vel=[-1.8, -1.0, 1.4], start=0.25s)

  // PhotoCraft Liquify Atmospheric Backdrop (soft radial glow, zero hard pill outline)
  rect(
    name="liquify_bg", x=180, y=50, w=920, h=620, rx=280, z=1,
    fill="#0f3452", fill_to="#3f1e08", grad_dir="h",
    opacity=0.28, blur=54, blend="screen",
    liquify=[["twirl", 460, 310, 260, 0.50]]
  )

  // Unified 3D World Stage (Terrain + PBR Forge + Baked Gear + IK Arm + Shattered Shards + Portal)
  stage3d(
    ["ground", "crystals", "forge_core", "brass_gear", "copper_orb", "portal_arch", "ik_base", "arm_upper", "arm_lower", "arm_tip", "shard_0", "shard_1", "shard_2", "shard_3"],
    name="hero3d", view="iso", transparent=true,
    x=140, y=-10, w=1000, h=620, z=2,
    sharpen=0.25
  )
  anim("hero3d", "camera_yaw", -42, 10, start=0s, dur=3s, ease="in_out_cubic")
  anim("hero3d", "camera_pitch", 22, 16, start=0s, dur=3s, ease="in_out_sine")
  anim("brass_gear", "rot_z", 0, 90, start=0s, dur=3s, ease="in_out_sine")
  anim("copper_orb", "rot_z", 0, -120, start=0s, dur=3s, ease="in_out_sine")

  // PhotoCraft 27-Mode Color Dodge Glow + Beat-Reactive Sparks Particles
  circle(name="dodge_glow", cx=640, cy=255, r=135, z=3, fill="#1f4987", opacity=0.28, blur=34, blend="color_dodge")
  particles(name="beat_sparks", preset="sparks", count=65, color="#f59e0b", color2="#38bdf8", burst="beat", x=120, y=20, w=1040, h=600, blend="add", z=4)

  // PhotoCraft Animated MLS Puppet Warp + SDF Bevel & Emboss Accent Ribbon (positioned cleanly above HUD deck)
  rect(
    name="warp_ribbon", x=48, y=528, w=440, h=24, rx=12, z=5,
    fill="#2484b5", fill_to="#cf8630", grad_dir="h",
    opacity=0.88,
    bevel_emboss=true, bevel_depth=4, bevel_size=4, bevel_angle=125, bevel_altitude=36,
    puppet_pins=[[96, 540, 96, 530], [210, 540, 210, 554], [330, 540, 330, 526], [444, 540, 444, 544]]
  )
  anim("warp_ribbon", "pin_1_y", 554, 526, start=0s, dur=3s, ease="in_out_sine", yoyo=true)
  anim("warp_ribbon", "pin_2_y", 526, 552, start=0s, dur=3s, ease="in_out_sine", yoyo=true)

  // Lower-Left Frosted Spectrum HUD with SDF Bevel & Inner Shadow
  rect(
    name="hud_deck", x=48, y=578, w=440, h=94, rx=16, z=7,
    fill="#0c1220d8", stroke="#38bdf855", stroke_w=1.3,
    backdrop_blur=10,
    bevel_emboss=true, bevel_depth=4, bevel_size=6,
    inner_shadow="#000000a8", inner_shadow_x=2, inner_shadow_y=3, inner_shadow_blur=8
  )
  audio_bars(name="music_spec", x=66, y=594, w=188, h=62, bands=16, gap=4, rx=3, mirror=true, gain=2.6, fill="#38bdf8", fill_to="#f59e0b", grad_dir="h", glow="#38bdf8", glow_blur=8, z=8)
  text("ZSTUDIO V0.4.0", name="hud_t", size=20, x=270, y=596, w=206, h=26, color="#f8fafc", z=9)
  text("ALL-IN-ONE PURE BLOOD ENGINE", name="hud_s", size=10, x=270, y=628, w=210, h=18, color="#7dd3fc", z=9)

  // Top-Right Multicam Monitor (Angle A -> Angle B at 1.65s) + Live Baked Curvature Preview
  rect(name="pip_frame", x=900, y=48, w=264, h=164, rx=14, z=7, fill="#090e18d8", stroke="#f59e0b55", stroke_w=1.2)
  multicam(["cam_ao", "cam_curv"], cuts=[[0s, 0], [1.65s, 1]], name="cam_pip", x=910, y=58, w=244, h=122, z=8)
  text("LIVE DIAGNOSTIC  AO / CURV", name="pip_lbl", size=10, x=914, y=188, w=236, h=16, color="#e4e4e7", z=9)

  // Kinetic Staggered Header Typography
  text("ZSTUDIO ALL-FEATURES DEMO", name="title", split="words", enter="slide_up", stagger=0.05s, enter_dur=0.35s, size=34, x=48, y=48, w=780, h=46, color="#f8fafc", z=10)
  text("3D CAD  |  PBR BAKE  |  IK + PHYSICS  |  PHOTOCRAFT  |  NLE VIDEO  |  POLYPHONIC SYNTH", name="sub", size=11, x=48, y=96, w=820, h=20, color="#7dd3fc", z=10)

  // 4-Track Pure-Blood Polyphonic Music Score with Sidechain Ducking & Automated Gain/Pan
  score("Am9:h Fmaj7:h Cmaj7:h", patch="pad", name="warm_pad", at=0.0s, gain=0.46, j_cut=-0.04s, l_cut=0.08s, duck_by="lead_keys", duck_db=-6.5, duck_thresh=-24.0)
  score("A4:q C5:q E5:q. G5:e F5:q E5:q", patch="epiano", name="lead_keys", at=0.10s, gain=0.56)
  score("A2:h F2:h C2:h", patch="808", name="bass_808", at=0.0s, gain=0.58)
  score("A4:e C5:e E5:e A5:e G5:e E5:e C5:e E5:e A4:e C5:e E5:e A5:e", patch="bell", name="bell_arp", at=0.0s, gain=0.30)
  anim("warm_pad", "gain", 0.32, 0.62, start=0s, dur=3s, ease="in_out_sine")
  anim("bell_arp", "pan", -0.45, 0.45, start=0s, dur=3s, ease="in_out_sine")

  // Two Adjacent NLE Sequences (trimmable in Dopesheet & exported to .fcpxml / .otio / .edl)
  // Positioned cleanly in upper-left under subtitle so bottom-center karaoke captions have full breathing room!
  seq "act_1_forge" 1.65s {
    rect(name="pill_1", x=48, y=132, w=292, h=42, rx=12, z=8, fill="#162032d8", stroke="#38bdf866", stroke_w=1.2, color_match="hero3d", color_match_strength=0.30, bevel_emboss=true, bevel_depth=3, bevel_size=4)
    text("ACT 1  |  PBR + IK + PHYSICS", name="pill_1_t", size=11, x=68, y=147, w=256, h=16, color="#e0f2fe", z=9)
  }

  seq "act_2_resolve" after("act_1_forge", 0s) 1.35s {
    rect(name="pill_2", x=48, y=132, w=292, h=42, rx=12, z=8, fill="#1e293bd8", stroke="#a855f766", stroke_w=1.2, color_match="hero3d", color_match_strength=0.30, bevel_emboss=true, bevel_depth=3, bevel_size=4)
    text("ACT 2  |  CURVATURE + RESOLVE", name="pill_2_t", size=11, x=68, y=147, w=256, h=16, color="#f8fafc", z=9)
  }

  // Karaoke Captions + SMPTE Timecode HUD
  captions(cues=[[0.0s, 1.5s, "Pure Native Blood 3D CAD, PBR Baking & Physics"], [1.5s, 3.0s, "PhotoCraft Warps, H.264 Video & Polyphonic Music"]], style="karaoke", size=18, z=11)
  timecode(name="smpte_hud", x=1088, y=642, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
}

// 8. Multicam Live Diagnostic Precomps (defined AFTER primary comp)
comp "cam_ao" 244x122 @24fps 3s {
  bg("#070a12")
  stage3d(["forge_core", "brass_gear"], name="ao_feed", view="iso", channel="ao", transparent=true, x=10, y=4, w=224, h=114, z=1)
  text("BAKED AO", name="ao_tag", size=10, x=12, y=8, w=120, h=16, color="#7dd3fc", z=2)
}

comp "cam_curv" 244x122 @24fps 3s {
  bg("#0c0912")
  stage3d(["forge_core", "brass_gear"], name="curv_feed", view="iso", channel="curvature", transparent=true, x=10, y=4, w=224, h=114, z=1)
  text("CURVATURE", name="curv_tag", size=10, x=12, y=8, w=120, h=16, color="#fcd34d", z=2)
}
