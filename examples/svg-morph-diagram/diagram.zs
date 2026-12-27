// ZStudio Showcase 2: SVG Morph Diagram (vector primitives + Lottie export)

comp "diagram" 360x200 @30fps 2s {
  bg("#0f172a")
  seq "flow" 2s {
    rect(name="node_a", x=24, y=68, w=88, h=60, rx=8, fill="#1e293b", stroke="#38bdf8", stroke_w=2, z=4)
    text("DSL", name="lbl_a", size=18, x=24, y=89, w=88, h=24, align="center", color="#f8fafc", z=10)
    path(name="arrow_1", d="M116 98 L138 98 L132 92 M138 98 L132 104", stroke="#38bdf8", stroke_w=2, z=8)
    rect(name="node_b", x=142, y=68, w=88, h=60, rx=8, fill="#1e293b", stroke="#a78bfa", stroke_w=2, z=4)
    text("IR", name="lbl_b", size=18, x=142, y=89, w=88, h=24, align="center", color="#f8fafc", z=10)
    path(name="arrow_2", d="M234 98 L256 98 L250 92 M256 98 L250 104", stroke="#a78bfa", stroke_w=2, z=8)
    rect(name="node_c", x=260, y=68, w=76, h=60, rx=8, fill="#1e293b", stroke="#34d399", stroke_w=2, z=4)
    text("OUT", name="lbl_c", size=18, x=260, y=89, w=76, h=24, align="center", color="#f8fafc", z=10)
  }
}
