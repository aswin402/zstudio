// Real-World Showcase 5: Organic Sculpt & Swept Ribbons Studio
// Demonstrates: General Polyhedral Curved Bevel + C2 Smooth SDF Booleans + 3D Bezier Sweep + Transparent Stage3D
// Open in GUI: ./target/zstudio-ui examples/organic-sculpt-studio/sculpt.zs
units("mm")

// 1. Machined titanium pedestal base built from a 2D sketch + general curved bevel
_base_sk = circle2d(18.0, 36)
  | cut2d(slot2d(10.0, 3.2, 12) | move2d(0, 12.5))
  | cut2d(slot2d(10.0, 3.2, 12) | move2d(0, -12.5))

pedestal = _base_sk
  | extrude2d(4.0, z0=0)
  | bevel(top_rim, 0.9, 3)
  | mat("titanium", metallic=0.90, roughness=0.24, texture="brushed", anisotropy=0.55)
  | mat("gold", metallic=0.96, roughness=0.22, texture="brushed", anisotropy=0.45, faces=top)

// 2. C2 Smooth SDF organic blended centerpiece seated cleanly above the pedestal
_orb = sphere(9.2, 24, 16) | mat("gold", metallic=0.96, roughness=0.16)
_spoke_x = cyl(3.4, 21.0, 20, rot=[0, 90, 0]) | mat("copper", metallic=0.94, roughness=0.20)
_spoke_y = cyl(3.4, 21.0, 20, rot=[90, 0, 0]) | mat("copper", metallic=0.94, roughness=0.20)
_bowl = sphere(6.0, 20, 14, at=[0, 0, 8.8]) | mat("steel", metallic=0.94, roughness=0.16)

organic_core = _orb
  | smooth_add(_spoke_x, k=3.0, res=44)
  | smooth_add(_spoke_y, k=3.0, res=44)
  | smooth_cut(_bowl, k=1.8, res=44)
  | smooth(60)
  | align_z0(5.2)

// 3. Twin parallel-transport 3D Bezier swept hexagonal ribbons orbiting the sculpture
_arc_a = bezier([[15.0, 0.0, 6.0], [16.0, 15.0, 14.0], [-4.0, 17.0, 21.0], [-14.0, 5.0, 25.0]], 28)
_arc_b = bezier([[-15.0, 0.0, 6.0], [-16.0, -15.0, 14.0], [4.0, -17.0, 21.0], [14.0, -5.0, 25.0]], 28)

ribbon_a = sweep(regpoly2d(6, 1.35), _arc_a, scale_end=0.55, twist=140)
  | mat("steel", metallic=0.94, roughness=0.18, iridescence=0.65, clearcoat=0.7)

ribbon_b = sweep(regpoly2d(6, 1.35), _arc_b, scale_end=0.55, twist=-140)
  | mat("copper", metallic=0.94, roughness=0.20)

comp "sculpt_studio" 1280x720 @30fps 2s {
  bg("#070b14")
  seq "hero" 2s {
    rect(name="bg_grad", x=0, y=0, w=1280, h=720, fill="#09101f", fill_to="#1b2440", grad_dir="d", z=0)
    rect(name="card", x=44, y=44, w=1192, h=632, rx=28, fill="#0d1526", fill_to="#16233b", grad_dir="d", stroke="#273957", stroke_w=3, z=1)
    text("ORGANIC SDF + SWEEP", name="title", size=44, x=80, y=76, w=640, h=60, color="#f8fafc", z=6)
    text("C2 SMOOTH BOOLEANS  ·  BEZIER SWEEP  ·  CURVED BEVEL", name="sub", size=20, x=80, y=140, w=800, h=32, color="#fbbf24", z=6)
    stage3d(["pedestal", "organic_core", "ribbon_a", "ribbon_b"], view="iso", transparent=true, x=280, y=84, w=920, h=580, z=4)
  }
}
