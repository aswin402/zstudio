// Real-World Showcase 4: Studio Graphic Poster + 3D Gyroscope Core
// Open in GUI: ./target/zstudio-ui examples/audio-visualizer-poster/poster.zs
units("mm")

// 3D Nested Metallic Gyroscope Sculpture
outer_gimbal = torus(16.0, 1.6, 40, 18) | mat("titanium", metallic=0.90, roughness=0.22)
mid_gimbal = torus(12.2, 1.4, 36, 16) | rot(x, 62) | mat("gold", metallic=0.96, roughness=0.16)
inner_gimbal = torus(8.6, 1.2, 32, 16) | rot(y, 58) | rot(x, -30) | mat("copper", metallic=0.94, roughness=0.20)
core_orb = sphere(4.6, 28, 20) | mat("steel", metallic=0.96, roughness=0.12)

comp "studio_poster" 1280x720 @30fps 2s {
  bg("#070b14")
  seq "poster" 2s {
    // Full-bleed subtle gradient canvas frame
    rect(name="bg_grad", x=0, y=0, w=1280, h=720, fill="#09101f", fill_to="#111827", grad_dir="d", z=0)

    // Left editorial typography & graphic data panel
    rect(name="left_card", x=44, y=44, w=552, h=632, rx=28, fill="#0d1526", fill_to="#142038", stroke="#1e3a5f", stroke_w=3, z=2)
    rect(name="tag_pill", x=80, y=84, w=244, h=44, rx=22, fill="#0284c7", z=4)
    text("ISSUE 01 / 2026", name="tag_txt", size=20, x=80, y=94, w=244, h=28, align="center", color="#f8fafc", z=5)

    text("GYRO", name="big_1", size=104, x=76, y=156, w=480, h=132, color="#f8fafc", z=6)
    text("CORE", name="big_2", size=104, x=76, y=272, w=480, h=132, color="#38bdf8", z=6)

    // Stylized vector audio waveform accent using Bezier curves
    path(name="wave_1", d="M80 452 C140 404 200 500 260 452 C320 404 380 500 440 452 C480 420 520 464 556 452", stroke="#38bdf8", stroke_w=5, z=6)
    path(name="wave_2", d="M80 472 C148 512 212 424 276 472 C340 512 404 424 468 472 C504 496 532 456 556 472", stroke="#f59e0b", stroke_w=3.6, opacity=0.85, z=6)

    // Color swatch dots + caption
    circle(name="sw1", cx=96, cy=556, r=14, fill="#38bdf8", z=6)
    circle(name="sw2", cx=136, cy=556, r=14, fill="#f59e0b", z=6)
    circle(name="sw3", cx=176, cy=556, r=14, fill="#fb7185", z=6)
    circle(name="sw4", cx=216, cy=556, r=14, fill="#34d399", z=6)
    text("ZSTUDIO PURE BLOOD", name="foot_l", size=22, x=80, y=604, w=460, h=32, color="#94a3b8", z=6)

    // Right 3D sculpture showcase card (alpha-transparent 3D stage over gradient card)
    rect(name="right_frame", x=628, y=44, w=608, h=632, rx=28, fill="#0d1526", fill_to="#1d2b44", grad_dir="d", stroke="#334155", stroke_w=3, z=2)
    stage3d(["outer_gimbal", "mid_gimbal", "inner_gimbal", "core_orb"], view="iso", transparent=true, x=644, y=60, w=576, h=512, z=4)
    rect(name="cap_bar", x=656, y=592, w=552, h=56, rx=16, fill="#0f172a", stroke="#f59e0b", stroke_w=2, z=6)
    text("3-AXIS PBR GIMBAL  ·  STUDIO IBL", name="cap_t", size=22, x=656, y=606, w=552, h=32, align="center", color="#fbbf24", z=7)

    // Warm ambient triad chord
    tone(freq=220.0, dur=1.8s, at=0.0s, wave="sine", gain=0.14, attack=0.15, release=0.4)
    tone(freq=277.18, dur=1.8s, at=0.05s, wave="triangle", gain=0.10, attack=0.15, release=0.4)
    tone(freq=329.63, dur=1.8s, at=0.10s, wave="sine", gain=0.12, attack=0.15, release=0.4)
  }
}
