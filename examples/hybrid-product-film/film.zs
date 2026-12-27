// ZStudio Showcase 4: Hybrid 2D + 3D Product Film
units("mm")

_bore = cyl(4, 16, 24) | move(0, 0, -1)
housing = box(28, 28, 10) | bevel(vertical, 0.8) | cut(_bore) | mat("titanium", metallic=0.88, roughness=0.28)

comp "film" 320x180 @15fps 2s {
  bg("#0b1120")
  seq "open" 1.0s {
    stage3d("housing", view="iso", z=0)
    rect(name="lower_bar", x=16, y=134, w=200, h=30, rx=6, fill="#0f172a", stroke="#38bdf8", stroke_w=1, z=8)
    text("Z-DRIVE CORE", name="product_title", size=16, x=26, y=141, w=180, h=20, color="#f8fafc", z=10)
    tone(freq=220, dur=0.45s, wave="triangle", gain=0.22)
  }
  seq "detail" after("open", -0.2s) 1.2s {
    stage3d("housing", view="quad", z=0)
    rect(name="badge", x=92, y=152, w=136, h=20, rx=6, fill="#38bdf8", z=8)
    text("WATERTIGHT CAD", name="badge_text", size=12, x=92, y=156, w=136, h=14, align="center", color="#0b1120", z=10)
    tone(freq=330, dur=0.45s, wave="sine", gain=0.22)
  }
}
