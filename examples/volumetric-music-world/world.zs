// Real-World Showcase 14 (v0.1.0 Flagship): Volumetric God Rays, Procedural Terrain, Voronoi Shatter & Polyphonic Music Studio
// Demonstrates v0.1.0 Flagship Capabilities in 100% Pure Native Blood (`caps: []` across all 9 packages):
//   - Volumetric Participating Media / God Rays (`fog(volumetric=true, anisotropy=0.72, steps=20)`) in BVH Path Tracer
//   - Procedural Watertight 3D Canyon Terrain (`terrain(..., kind="canyon")`) + Poisson Surface Scatter (`| scatter(...)`)
//   - Watertight 3D Voronoi Fracture (`| shatter(pieces=6, gap=0.32) | group("shard")`) driven by Deterministic 3D Physics
//   - Pure-Blood 4-Track Polyphonic Musical Score (`score(...)`: WarmPad + ElectricPiano + Bass808 + Pluck Arp)
//   - Multi-Track Broadcast Audio Mixer & Live BS.1770-4 LUFS / dBTP Meter (`--mixer` / `A`)
// Open in Broadcast Audio Mixer:  ./target/zstudio-ui examples/volumetric-music-world/world.zs --mixer --at 0.95
// Path-traced Volumetric beauty:  ./target/zstudio render examples/volumetric-music-world/world.zs --mode pathtrace --samples 48 --bounces 4 --at 0.95 --out out/volumetric_world.png
// Export H.264 P-slice + fLaC MP4: ./target/zstudio eval --strict --out out/world.mp4 examples/volumetric-music-world/world.zs
units("mm")

// 1. Dark moody dusk HDRI + backlit twin volumetric spotlight shafts (cyan + golden amber) + front softbox key
env("cyber", intensity=0.52, rot=22, bg=true, blur=0.35)
light(type="spot", pos=[-12, 18, 36], target=[2, -4, 6], color="#38bdf8", intensity=30.0, angle=32, penumbra=0.32, shadow=true)
light(type="spot", pos=[18, 16, 34], target=[-4, -3, 6], color="#f59e0b", intensity=32.0, angle=30, penumbra=0.34, shadow=true)
light(type="rect", pos=[26, -26, 26], target=[0, 0, 10], color="#e0f2fe", intensity=2.0, size=[14, 8])
fog(color="#091828", density=0.010, volumetric=true, anisotropy=0.74, steps=20)

// 2. Watertight procedural 3D canyon terrain + Poisson-disk scattered faceted glowing quartz crystals
landscape = terrain(42.0, 42.0, 7.2, res=30, scale=0.072, octaves=4, kind="canyon", seed=11)
  | mat("slate_terrain", color="#273244", metallic=0.22, roughness=0.62, texture="grain", tex_scale=0.35, tex_strength=0.24)

_crystal_proto = cone(0.92, 0.10, 4.6, 6, z0=0) | scale(1.0, 0.78, 1.0)
crystals = landscape
  | scatter(_crystal_proto, count=16, min_dist=5.2, scale_min=0.72, scale_max=1.35, align="normal", seed=19)
  | move(0, 0, 0.35)
  | mat("crystal_spire", color="#38bdf8", metallic=0.18, roughness=0.14, transmission=0.55, ior=1.55, emissive="#0ea5e9", emissive_strength=1.65)

// 3. Sculpted overhead portal ring with radial cathedral crown fins slicing the volumetric god-ray beams
_ring = torus(9.6, 1.15, 56, 20) | smooth(55)
_fin = box(1.3, 3.8, 1.3) | move(0, 11.2, 0)
_crown = _ring
  | add(_fin)
  | add(_fin | rot(z, 26))
  | add(_fin | rot(z, -26))
  | add(_fin | rot(z, 52))
  | add(_fin | rot(z, -52))
portal_ring = _crown
  | rot(x, 78)
  | rot(z, -20)
  | move(0, 3.8, 16.5)
  | mat("gold", color="#f6c76b", metallic=0.96, roughness=0.14, texture="brushed")

// Radiant inner energy core suspended cleanly at the heart of the portal ring
core_orb = icosphere(1.75, 2)
  | smooth(60)
  | move(0, 3.8, 16.5)
  | mat("core_glow", color="#e0f2fe", metallic=0.05, roughness=0.10, emissive="#38bdf8", emissive_strength=5.5)

// 4. Watertight 3D Voronoi-shattered floating monolith (6 clean watertight shards -> `shard_0..shard_5`)
_relic = box(5.4, 5.4, 5.4)
  | bevel(all, 0.35, 2)
  | move(0, -1.5, 15.8)
  | mat("gold_relic", color="#f5b841", metallic=0.92, roughness=0.16, clearcoat=0.75)

group("shard", _relic | shatter(pieces=6, seed=7, gap=0.32))

// 5. 3-second Volumetric Music World Composition (120 BPM Polyphonic Synth + Sidechain Ducking)
comp "volumetric_world" 1280x720 @24fps 3s {
  bg("#050912")

  // Broadcast mastering chain: 3-Band EQ + Compressor + Reverb + Limiter + -14 LUFS normalize
  audio_fx(normalize=-14.0, comp_db=-12.0, comp_ratio=2.8, eq_low=1.6, eq_mid=0.4, eq_high=1.4, reverb=0.18, limiter=-1.0)

  // Radial outward physics burst on the 6 watertight Voronoi shards
  physics_world(gravity=-34.0, floor_z=6.2, substeps=180)
  physics("shard_0", shape="box", mass=1.0, restitution=0.50, vel=[-6.2, -3.5, 6.2], ang_vel=[1.8, -1.2, 0.9], start=0.25s)
  physics("shard_1", shape="box", mass=1.0, restitution=0.50, vel=[6.5, -2.8, 7.0], ang_vel=[-1.5, 2.0, -1.1], start=0.25s)
  physics("shard_2", shape="box", mass=1.0, restitution=0.50, vel=[-4.8, 4.4, 8.2], ang_vel=[1.2, 1.6, -1.4], start=0.25s)
  physics("shard_3", shape="box", mass=1.0, restitution=0.50, vel=[5.2, 3.8, 7.2], ang_vel=[-2.0, -1.1, 1.5], start=0.25s)
  physics("shard_4", shape="box", mass=1.0, restitution=0.50, vel=[-2.2, -5.8, 9.2], ang_vel=[1.4, -1.8, 0.8], start=0.25s)
  physics("shard_5", shape="box", mass=1.0, restitution=0.50, vel=[2.8, 5.2, 5.4], ang_vel=[-1.3, 1.4, -1.6], start=0.25s)

  seq "overture" 3s {
    // 4-Track Pure-Blood Polyphonic Musical Score (zero external audio files!)
    score("Am7:h Fmaj7:h Cmaj7:h", patch="pad", name="warm_pad", at=0.0s, gain=0.46, duck_by="lead_keys", duck_db=-7.5, duck_thresh=-24.0)
    score("A4:q C5:q E5:q. G5:e F5:q E5:q", patch="epiano", name="lead_keys", at=0.10s, gain=0.58)
    score("A2:h F2:h C2:h", patch="808", name="bass_808", at=0.0s, gain=0.60)
    score("A4:e C5:e E5:e A5:e G5:e E5:e C5:e E5:e A4:e C5:e E5:e A5:e", patch="pluck", name="arp_pluck", at=0.0s, gain=0.34, pan=0.25)

    // Render hero world via Shaded interactive or Pathtrace volumetric god rays
    stage3d(["landscape", "crystals", "portal_ring", "core_orb", "shard_0", "shard_1", "shard_2", "shard_3", "shard_4", "shard_5"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero3d", "camera_yaw", -44, -8, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 21, 15, ease="in_out_sine")
    anim("hero3d", "camera_zoom", 1.24, 1.34, ease="in_out_sine")
    anim("portal_ring", "rot_z", 0, 75, ease="in_out_sine")

    // Minimal frosted lower-left spectrum & music HUD
    rect(name="hud_deck", x=48, y=574, w=480, h=96, rx=16, fill="#081020b8", stroke="#38bdf84d", stroke_w=1.2, backdrop_blur=12, z=7)
    audio_bars(name="music_spec", x=68, y=590, w=230, h=64, bands=16, gap=4, rx=3, mirror=true, gain=2.8, fill="#38bdf8", fill_to="#f59e0b", grad_dir="h", glow="#38bdf8", glow_blur=8, z=8)
    text("ZSTUDIO V0.1.0", name="hud_t", size=20, x=316, y=592, w=196, h=26, color="#f8fafc", z=9)
    text("VOLUMETRIC · MUSIC · SHATTER", name="hud_s", size=11, x=316, y=624, w=200, h=20, color="#38bdf8", z=9)

    text("VOLUMETRIC MUSIC WORLD", name="title", split="words", enter="slide_up", stagger=0.06s, enter_dur=0.35s, size=36, x=48, y=64, w=700, h=48, color="#f8fafc", z=10)
    text("GOD RAYS  ·  TERRAIN  ·  VORONOI SHATTER  ·  POLYPHONIC SYNTH", name="sub", size=14, x=48, y=114, w=700, h=24, color="#38bdf8", z=10)
  }

  grade(preset="cinematic", exposure=0.06, contrast=0.08, saturation=-0.10, halation=0.18, vignette=0.22, grain=0.04)
  timecode(name="smpte_hud", x=1088, y=646, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
}
