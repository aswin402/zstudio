// Real-World Showcase 9: Motion VFX & Audio-Reactive Product Film
// Demonstrates: Video & Audio+ Phases 1-3 (120 BPM Synthesized Trailer Soundtrack + -14 LUFS DSP Mastering +
//   ZoomBlur Sequence Transition + Anamorphic Lens Flare + Camera Shake + Kinetic Staggered Text +
//   Self-Drawing SVG Path + Audio-Reactive 16-Band Spectrum Visualizer + LightCraft Cyber Grade + Graph Editor)
// Open in Graph Editor: ./target/zstudio-ui examples/motion-vfx-reel/reel.zs --graph --at 1.9
// Open in Dopesheet:    ./target/zstudio-ui examples/motion-vfx-reel/reel.zs --dopesheet --at 0.45
units("mm")

// 1. Cyber HDRI lighting, colored practical lights & atmospheric fog
env("cyber", intensity=1.15, bg=true, blur=0.32)
light(type="rect", pos=[26, -24, 28], target=[0, 0, 12], color="#22d3ee", intensity=3.4, size=[18, 10])
light(type="point", pos=[-24, -14, 18], color="#e879f9", intensity=3.8)
fog(color="#060914", density=0.0055)

// 2. Watertight 3D hero assembly (strict zero-intersection clearances)
plinth = cyl(18.0, 3.2, 48, z0=0)
  | bevel(top_rim, 0.8, 3)
  | mat("carbon", tex_scale=0.65, clearcoat=0.75, clearcoat_roughness=0.08)

_cells = voronoi(0.42, edges=true)
_veins = smoothstep(0.05, 0.90, _cells)
_rim = fresnel(2.6)
_pulse = 0.65 + 0.35 * wave(z, 0.45, 3.0)
_glow = (_veins * _pulse + _rim * 0.52) * "#00f5ff"

orb = sphere(7.2, 36, 24, z0=5.5)
  | smooth(60)
  | mat("obsidian", color="#070c16", metallic=0.82, roughness=0.22)
  | shader(
      color=mix(_veins, "#060b14", "#0ea5e9"),
      roughness=mix(_veins, 0.36, 0.08),
      emissive=_glow,
      emissive_strength=4.4,
      bump=_cells,
      bump_strength=0.20
    )

halo_gold = torus(11.8, 1.2, 48, 20)
  | smooth(55)
  | rot(x, 16)
  | rot(y, -8)
  | move(0, 0, 12.7)
  | mat("gold", metallic=0.96, roughness=0.18, texture="brushed", anisotropy=0.55)

halo_glass = torus(14.8, 0.85, 48, 20)
  | smooth(55)
  | rot(x, -14)
  | rot(y, 12)
  | move(0, 0, 12.7)
  | mat("glass", transmission=0.92, ior=1.55, dispersion=0.45, roughness=0.04, thickness=1.8)

// 3. 3-second Motion VFX & Audio-Reactive Reel (72 frames @ 24fps)
comp "motion_reel" 1280x720 @24fps 3s {
  bg("#050811")

  // Master broadcast audio mastering & global VFX / LightCraft grade
  audio_fx(normalize=-14.0, reverb=0.18, limiter=-1.0)
  vfx(flare=0.34, flare_x=0.64, flare_y=0.34, flare_color="#38bdf8", flare_len=0.72, shake=1.0, shake_freq=9.0)
  grade(preset="cyber_grade", exposure=0.06, halation=0.22, vignette=0.26, grain=0.07)

  // Live FFT audio-reactive modulation
  react("vfx", "flare", band="bass", gain=0.45)
  react("orb", "move_z", band="energy", gain=1.4)

  // Scene 1: Kinetic intro with self-drawing SVG accent & synthesized riser
  seq "intro" 1.6s {
    sfx("kick", at=0.0s, dur=0.28s, freq=110.0, gain=0.72)
    sfx("hihat", at=0.25s, dur=0.10s, gain=0.25)
    sfx("kick", at=0.5s, dur=0.28s, freq=110.0, gain=0.72)
    sfx("snare", at=0.75s, dur=0.18s, gain=0.42)
    sfx("kick", at=1.0s, dur=0.28s, freq=110.0, gain=0.72)
    sfx("riser", at=0.05s, dur=1.35s, freq=140.0, gain=0.46)
    sfx("whoosh", at=1.15s, dur=0.42s, gain=0.52)

    stage3d(["plinth", "orb", "halo_gold", "halo_glass"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero3d", "camera_yaw", -56, 12, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 22, 32, ease="in_out_quad")
    anim("halo_gold", "rot_z", 0, 180, ease="out_back")
    anim("halo_glass", "rot_y", 0, -180, ease="in_out_sine")
    anim("orb", "move_z", 0.0, 1.4, ease="in_out_sine", yoyo=true)

    text("ZSTUDIO MOTION VFX", name="title", split="words", enter="slide_up", stagger=0.08s, enter_dur=0.40s, size=44, x=64, y=54, w=760, h=64, color="#f8fafc", z=10)
    text("TRANSITIONS  ·  SYNTH AUDIO  ·  GRAPH EDITOR", name="sub", size=17, x=64, y=116, w=760, h=28, color="#38bdf8", z=10)
    path(name="circuit", d="M 64 156 L 360 156 L 386 138 L 548 138", stroke="#22d3ee", stroke_w=2.4, cap="round", join="round", glow="#22d3ee", glow_blur=8, z=9)
    anim("circuit", "draw_end", 0.0, 1.0, ease="in_out_cubic", dur=1.1s)
  }

  // Scene 2: ZoomBlur whip transition into impact drop + live 16-band spectrum HUD
  seq "drop" after("intro", -0.35s) 1.75s {
    transition("zoom_blur", dur=0.35s)

    sfx("impact", at=0.18s, dur=0.75s, freq=72.0, gain=0.82)
    sfx("kick", at=0.25s, dur=0.28s, freq=110.0, gain=0.74)
    sfx("chord", at=0.22s, dur=1.45s, freq=220.0, gain=0.42)
    sfx("snare", at=0.65s, dur=0.22s, gain=0.65)
    sfx("kick", at=0.68s, dur=0.30s, freq=110.0, gain=0.80)
    sfx("chime", at=0.68s, dur=0.80s, freq=528.0, gain=0.45)
    sfx("kick", at=1.25s, dur=0.28s, freq=110.0, gain=0.74)

    stage3d(["plinth", "orb", "halo_gold", "halo_glass"], name="hero_drop", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero_drop", "camera_yaw", 12, 84, ease="out_cubic")
    anim("hero_drop", "camera_pitch", 32, 20, ease="in_out_sine")
    anim("halo_gold", "rot_z", 180, 420, ease="in_out_cubic")
    anim("halo_glass", "rot_y", -180, -420, ease="in_out_sine")

    // Frosted-glass bottom spectrum & telemetry deck
    rect(name="deck", x=56, y=548, w=1168, h=116, rx=18, fill="#0a102096", stroke="#38bdf848", stroke_w=1.2, backdrop_blur=14, shadow="#00000066", shadow_y=10, shadow_blur=22, z=7)
    audio_bars(name="spec_bars", x=84, y=566, w=480, h=80, bands=16, gap=7, rx=4, mirror=true, gain=3.2, fill="#22d3ee", fill_to="#a855f7", grad_dir="h", glow="#22d3ee", glow_blur=10, z=9)
    text("AUDIO-REACTIVE STUDIO", name="drop_title", size=28, x=604, y=572, w=580, h=36, color="#f8fafc", z=10)
    text("120 BPM SYNTH  ·  -14 LUFS  ·  ZOOM BLUR  ·  PURE BLOOD", name="drop_meta", size=15, x=604, y=616, w=590, h=24, color="#94a3b8", z=10)
  }
}
