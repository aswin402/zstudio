// Real-World Showcase 2: SaaS / Creative Engine Launch Motion Video
// Open in GUI: ./target/zstudio-ui examples/product-launch-video/launch.zs
units("mm")

comp "launch_film" 640x360 @30fps 4s {
  bg("#070b14")

  // Scene 1: Bold Kinetic Hero Opening
  seq "hero" 1.2s {
    circle(name="glow_1", cx=520, cy=90, r=120, fill="#1d4ed8", opacity=0.22, blend="screen", z=1)
    circle(name="glow_2", cx=120, cy=280, r=110, fill="#0891b2", opacity=0.20, blend="screen", z=1)
    rect(name="pill_bg", x=228, y=68, w=184, h=28, rx=14, fill="#0f172a", stroke="#38bdf8", stroke_w=1.5, z=5)
    text("PURE BLOOD ENGINE", name="pill_txt", size=12, x=228, y=75, w=184, h=16, align="center", color="#38bdf8", z=6)
    text("ZSTUDIO 0.1", name="hero_title", size=54, x=40, y=122, w=560, h=70, align="center", color="#f8fafc", z=10)
    text("2D VECTOR  ·  3D CAD  ·  VIDEO", name="hero_sub", size=18, x=40, y=206, w=560, h=26, align="center", color="#94a3b8", z=10)
    rect(name="bar", x=250, y=252, w=140, h=5, rx=2.5, fill="#38bdf8", fill_to="#a78bfa", grad_dir="h", z=10)
    recipe("title_kinetic", rise_px=18, tracking=0.02)
    tone(freq=261.63, dur=0.45s, at=0.0s, wave="triangle", gain=0.20)
    tone(freq=329.63, dur=0.45s, at=0.15s, wave="sine", gain=0.16)
  }

  // Scene 2: Three-Column Feature Card Deck
  seq "features" after("hero", -0.15s) 1.4s {
    rect(name="hdr_line", x=40, y=34, w=48, h=4, rx=2, fill="#38bdf8", z=5)
    text("ONE ENGINE, EVERY MEDIUM", name="feat_hdr", size=24, x=40, y=48, w=560, h=32, color="#f8fafc", z=10)

    rect(name="card_1", x=40, y=102, w=174, h=200, rx=12, fill="#0f172a", fill_to="#172540", stroke="#38bdf8", stroke_w=1.5, z=4)
    circle(name="icon_1", cx=74, cy=136, r=16, fill="#0284c7", z=6)
    text("2D", name="icon_1_t", size=13, x=58, y=128, w=32, h=18, align="center", color="#f8fafc", z=7)
    text("VECTOR + UI", name="c1_title", size=16, x=56, y=170, w=142, h=22, color="#f8fafc", z=8)
    text("SVG, LOTTIE, AA", name="c1_body", size=12, x=56, y=202, w=142, h=18, color="#94a3b8", z=8)
    rect(name="c1_bar", x=56, y=268, w=110, h=6, rx=3, fill="#38bdf8", z=8)

    rect(name="card_2", x=233, y=102, w=174, h=200, rx=12, fill="#0f172a", fill_to="#1e1b4b", stroke="#a78bfa", stroke_w=1.5, z=4)
    circle(name="icon_2", cx=267, cy=136, r=16, fill="#7c3aed", z=6)
    text("3D", name="icon_2_t", size=13, x=251, y=128, w=32, h=18, align="center", color="#f8fafc", z=7)
    text("WATERTIGHT CAD", name="c2_title", size=16, x=249, y=170, w=142, h=22, color="#f8fafc", z=8)
    text("CSG, STEP, GLB", name="c2_body", size=12, x=249, y=202, w=142, h=18, color="#94a3b8", z=8)
    rect(name="c2_bar", x=249, y=268, w=126, h=6, rx=3, fill="#a78bfa", z=8)

    rect(name="card_3", x=426, y=102, w=174, h=200, rx=12, fill="#0f172a", fill_to="#064e3b", stroke="#34d399", stroke_w=1.5, z=4)
    circle(name="icon_3", cx=460, cy=136, r=16, fill="#059669", z=6)
    text("AV", name="icon_3_t", size=13, x=444, y=128, w=32, h=18, align="center", color="#f8fafc", z=7)
    text("VIDEO + AUDIO", name="c3_title", size=16, x=442, y=170, w=142, h=22, color="#f8fafc", z=8)
    text("MP4, MKV, FLAC", name="c3_body", size=12, x=442, y=202, w=142, h=18, color="#94a3b8", z=8)
    rect(name="c3_bar", x=442, y=268, w=96, h=6, rx=3, fill="#34d399", z=8)

    tone(freq=392.00, dur=0.45s, at=0.0s, wave="triangle", gain=0.18)
  }

  // Scene 3: Agent + Human Unified Workflow Diagram
  seq "pipeline" after("features", -0.15s) 0.9s {
    text("DUAL AGENT + HUMAN WORKFLOW", name="pipe_hdr", size=22, x=40, y=42, w=560, h=30, align="center", color="#f8fafc", z=10)
    rect(name="p1", x=36, y=132, w=120, h=76, rx=10, fill="#111c33", stroke="#38bdf8", stroke_w=2, z=5)
    text(".ZS DSL", name="p1_t", size=16, x=36, y=160, w=120, h=22, align="center", color="#f8fafc", z=8)
    path(name="arr1", d="M162 170 L186 170 L178 162 M186 170 L178 178", stroke="#38bdf8", stroke_w=2.5, z=7)

    rect(name="p2", x=192, y=132, w=120, h=76, rx=10, fill="#111c33", stroke="#a78bfa", stroke_w=2, z=5)
    text("TX IR", name="p2_t", size=16, x=192, y=160, w=120, h=22, align="center", color="#f8fafc", z=8)
    path(name="arr2", d="M318 170 L342 170 L334 162 M342 170 L334 178", stroke="#a78bfa", stroke_w=2.5, z=7)

    rect(name="p3", x=348, y=132, w=120, h=76, rx=10, fill="#111c33", stroke="#f59e0b", stroke_w=2, z=5)
    text("STUDIO UI", name="p3_t", size=16, x=348, y=160, w=120, h=22, align="center", color="#f8fafc", z=8)
    path(name="arr3", d="M474 170 L498 170 L490 162 M498 170 L490 178", stroke="#f59e0b", stroke_w=2.5, z=7)

    rect(name="p4", x=504, y=132, w=100, h=76, rx=10, fill="#064e3b", stroke="#34d399", stroke_w=2, z=5)
    text("16 OUTS", name="p4_t", size=15, x=504, y=160, w=100, h=22, align="center", color="#f8fafc", z=8)

    rect(name="foot_note", x=140, y=248, w=360, h=30, rx=8, fill="#0f172a", stroke="#334155", stroke_w=1, z=5)
    text("ZERO FFMPEG  ·  ZERO CHROMIUM  ·  3.3 MB", name="foot_t", size=12, x=140, y=256, w=360, h=16, align="center", color="#34d399", z=8)
    tone(freq=440.00, dur=0.40s, at=0.0s, wave="sine", gain=0.18)
  }

  // Scene 4: Outro CTA Card
  seq "outro" after("pipeline", -0.15s) 0.95s {
    rect(name="cta_card", x=90, y=72, w=460, h=216, rx=16, fill="#0f172a", fill_to="#172554", stroke="#38bdf8", stroke_w=2, z=4)
    text("BUILD WITH ZSTUDIO", name="cta_h", size=34, x=90, y=116, w=460, h=46, align="center", color="#f8fafc", z=10)
    text("6 MIT COMMUNITY BLOOD PACKAGES + STUDIO", name="cta_s", size=13, x=90, y=172, w=460, h=20, align="center", color="#94a3b8", z=10)
    rect(name="cta_btn", x=220, y=214, w=200, h=38, rx=19, fill="#38bdf8", fill_to="#2563eb", grad_dir="h", z=8)
    text("NATIVE BLOOD 0.0.24", name="cta_bt", size=14, x=220, y=224, w=200, h=20, align="center", color="#0b1120", z=10)
    tone(freq=523.25, dur=0.55s, at=0.0s, wave="triangle", gain=0.22)
    tone(freq=659.25, dur=0.55s, at=0.08s, wave="sine", gain=0.16)
  }
}
