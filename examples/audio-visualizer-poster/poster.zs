// Real-World Showcase 4: Studio Graphic Poster + 3D Gyroscope Core
// Open in GUI: ./target/zstudio-ui examples/audio-visualizer-poster/poster.zs
units("mm")

// 3D Nested Metallic Gyroscope Sculpture
outer_gimbal = torus(16.0, 1.6, 40, 18) | mat("titanium", metallic=0.90, roughness=0.22)
mid_gimbal = torus(12.2, 1.4, 36, 16) | rot(x, 62) | mat("gold", metallic=0.96, roughness=0.16)
inner_gimbal = torus(8.6, 1.2, 32, 16) | rot(y, 58) | rot(x, -30) | mat("copper", metallic=0.94, roughness=0.20)
core_orb = sphere(4.6, 28, 20) | mat("steel", metallic=0.96, roughness=0.12)

comp "studio_poster" 640x360 @30fps 2s {
  bg("#070b14")
  seq "poster" 2s {
    // Full-bleed subtle gradient canvas frame
    rect(name="bg_grad", x=0, y=0, w=640, h=360, fill="#09101f", fill_to="#111827", grad_dir="d", z=0)

    // Left editorial typography & graphic data panel
    rect(name="left_card", x=22, y=22, w=276, h=316, rx=14, fill="#0d1526", fill_to="#142038", stroke="#1e3a5f", stroke_w=1.5, z=2)
    rect(name="tag_pill", x=40, y=42, w=122, h=22, rx=11, fill="#0284c7", z=4)
    text("ISSUE 01 / 2026", name="tag_txt", size=10, x=40, y=47, w=122, h=14, align="center", color="#f8fafc", z=5)

    text("GYRO", name="big_1", size=52, x=38, y=78, w=240, h=66, color="#f8fafc", z=6)
    text("CORE", name="big_2", size=52, x=38, y=136, w=240, h=66, color="#38bdf8", z=6)

    // Stylized vector audio waveform accent using Bezier curves
    path(name="wave_1", d="M40 226 C70 202 100 250 130 226 C160 202 190 250 220 226 C240 210 260 232 278 226", stroke="#38bdf8", stroke_w=2.5, z=6)
    path(name="wave_2", d="M40 236 C74 256 106 212 138 236 C170 256 202 212 234 236 C252 248 266 228 278 236", stroke="#f59e0b", stroke_w=1.8, opacity=0.85, z=6)

    // Color swatch dots + caption
    circle(name="sw1", cx=48, cy=278, r=7, fill="#38bdf8", z=6)
    circle(name="sw2", cx=68, cy=278, r=7, fill="#f59e0b", z=6)
    circle(name="sw3", cx=88, cy=278, r=7, fill="#fb7185", z=6)
    circle(name="sw4", cx=108, cy=278, r=7, fill="#34d399", z=6)
    text("ZSTUDIO PURE BLOOD", name="foot_l", size=11, x=40, y=302, w=230, h=16, color="#94a3b8", z=6)

    // Right 3D sculpture showcase card (alpha-transparent 3D stage over gradient card)
    rect(name="right_frame", x=314, y=22, w=304, h=316, rx=14, fill="#0d1526", fill_to="#1d2b44", grad_dir="d", stroke="#334155", stroke_w=1.5, z=2)
    stage3d(["outer_gimbal", "mid_gimbal", "inner_gimbal", "core_orb"], view="iso", transparent=true, x=322, y=30, w=288, h=256, z=4)
    rect(name="cap_bar", x=328, y=296, w=276, h=28, rx=8, fill="#0f172a", stroke="#f59e0b", stroke_w=1, z=6)
    text("3-AXIS PBR GIMBAL  ·  STUDIO IBL", name="cap_t", size=11, x=328, y=303, w=276, h=16, align="center", color="#fbbf24", z=7)

    // Warm ambient triad chord
    tone(freq=220.0, dur=1.8s, at=0.0s, wave="sine", gain=0.14, attack=0.15, release=0.4)
    tone(freq=277.18, dur=1.8s, at=0.05s, wave="triangle", gain=0.10, attack=0.15, release=0.4)
    tone(freq=329.63, dur=1.8s, at=0.10s, wave="sine", gain=0.12, attack=0.15, release=0.4)
  }
}
