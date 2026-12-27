// ZStudio Showcase 1: Kinetic Promo (2D typography + anchored timeline)
units("mm")

comp "promo" 320x180 @15fps 2s {
  bg("#0b1120")
  seq "intro" 1.0s {
    rect(name="accent_bar", x=24, y=28, w=72, h=6, rx=3, fill="#38bdf8", z=5)
    text("ZSTUDIO 0.1", name="title", size=34, split="words", x=24, y=56, w=272, h=64, color="#f8fafc", z=10)
    recipe("title_kinetic", rise_px=24, tracking=0.04)
    tone(freq=261.63, dur=0.4s, wave="triangle", gain=0.22)
  }
  seq "feature" after("intro", -0.2s) 1.2s {
    rect(name="card", x=24, y=42, w=272, h=96, rx=8, fill="#111c33", stroke="#38bdf8", stroke_w=2, z=2)
    text("PURE BLOOD ENGINE", name="subtitle", size=20, x=40, y=72, w=240, h=40, color="#38bdf8", z=10)
    rect(name="pulse", x=40, y=112, w=120, h=6, rx=3, fill="#f59e0b", z=12)
    tone(freq=392.0, dur=0.5s, wave="sine", gain=0.22)
  }
}
