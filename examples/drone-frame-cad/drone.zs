// Real-World Showcase 3: Parametric Quadcopter CNC Unibody Frame + Motors
// Built with 2D Parametric Sketch Booleans + Inline Placement + Curved Polyhedral Bevels
// Open in GUI: ./target/zstudio-ui examples/drone-frame-cad/drone.zs
units("mm")

// CNC-milled unibody titanium X-frame plate (z = 0..3.6mm) built via 2D sketch booleans
_arm_len = 80.5
_pad_d = 36.0 * cos(rad(45))

_frame_sketch = rect2d(30.0, 24.0, r=5.0)
  | union2d(slot2d(_arm_len, 8.8, 16) | rot2d(45))
  | union2d(slot2d(_arm_len, 8.8, 16) | rot2d(-45))
  | union2d(circle2d(8.4, 24) | move2d(_pad_d, _pad_d))
  | union2d(circle2d(8.4, 24) | move2d(-_pad_d, _pad_d))
  | union2d(circle2d(8.4, 24) | move2d(-_pad_d, -_pad_d))
  | union2d(circle2d(8.4, 24) | move2d(_pad_d, -_pad_d))
  | cut2d(circle2d(4.6, 24))
  | cut2d(circle2d(1.2, 14) | move2d(-10, -8))
  | cut2d(circle2d(1.2, 14) | move2d(10, -8))
  | cut2d(circle2d(1.2, 14) | move2d(-10, 8))
  | cut2d(circle2d(1.2, 14) | move2d(10, 8))

frame_deck = _frame_sketch
  | extrude2d(3.6, z0=0)
  | mat("carbon", tex_scale=0.65)

// 4 hollow brass M3 FC standoffs seated flush on top of frame_deck (z = 3.6..8.2mm)
standoff_fl = pipe(2.1, 1.2, 4.6, 16, z0=3.6, at=[-10, 8, 0]) | mat("brass", metallic=0.92, roughness=0.22)
standoff_fr = pipe(2.1, 1.2, 4.6, 16, z0=3.6, at=[10, 8, 0]) | mat("brass", metallic=0.92, roughness=0.22)
standoff_rl = pipe(2.1, 1.2, 4.6, 16, z0=3.6, at=[-10, -8, 0]) | mat("brass", metallic=0.92, roughness=0.22)
standoff_rr = pipe(2.1, 1.2, 4.6, 16, z0=3.6, at=[10, -8, 0]) | mat("brass", metallic=0.92, roughness=0.22)

// Closed-top hollow aerodynamic canopy hood seated flush on the 4 standoffs (z = 8.2..14.6mm)
canopy = box(24, 18, 6.4)
  | bevel(vertical, 2.4)
  | shell(1.6, true)
  | rot(x, 180)
  | align_z0(8.2)
  | mat("steel", metallic=0.84, roughness=0.26)

// 4 brushless motors seated flush on the 4 motor pads (z = 3.6mm) + protective torus guards
def motor_stator(deg) = cyl(5.0, 4.2, 24, z0=3.6, at=[cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0])
def motor_bell(deg) = pipe(6.4, 5.2, 4.6, 28, z0=3.6, at=[cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0])
def prop_nut(deg) = cone(2.2, 0.7, 3.2, 20, z0=7.8, at=[cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0])
def prop_guard(deg) = torus(14.5, 1.1, 32, 12, at=[cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 8.8])

stator_1 = motor_stator(45) | mat("copper", metallic=0.94, roughness=0.20)
stator_2 = motor_stator(135) | mat("copper", metallic=0.94, roughness=0.20)
stator_3 = motor_stator(225) | mat("copper", metallic=0.94, roughness=0.20)
stator_4 = motor_stator(315) | mat("copper", metallic=0.94, roughness=0.20)

bell_1 = motor_bell(45) | mat("steel", metallic=0.92, roughness=0.20)
bell_2 = motor_bell(135) | mat("steel", metallic=0.92, roughness=0.20)
bell_3 = motor_bell(225) | mat("steel", metallic=0.92, roughness=0.20)
bell_4 = motor_bell(315) | mat("steel", metallic=0.92, roughness=0.20)

nut_1 = prop_nut(45) | mat("gold", metallic=0.96, roughness=0.14)
nut_2 = prop_nut(135) | mat("gold", metallic=0.96, roughness=0.14)
nut_3 = prop_nut(225) | mat("gold", metallic=0.96, roughness=0.14)
nut_4 = prop_nut(315) | mat("gold", metallic=0.96, roughness=0.14)

guard_1 = prop_guard(45) | mat("anodized", metallic=0.85, roughness=0.22, clearcoat=0.65, iridescence=0.40)
guard_2 = prop_guard(135) | mat("anodized", metallic=0.85, roughness=0.22, clearcoat=0.65, iridescence=0.40)
guard_3 = prop_guard(225) | mat("anodized", metallic=0.85, roughness=0.22, clearcoat=0.65, iridescence=0.40)
guard_4 = prop_guard(315) | mat("anodized", metallic=0.85, roughness=0.22, clearcoat=0.65, iridescence=0.40)

// Under-slung curved tubular landing skids seated flush under frame_deck (z <= 0)
skid_left = arc_tube(16, 1.15, 90, 20, 12)
  | rot(z, -135)
  | rot(x, 90)
  | align(z, max, 0.0)
  | move(0, 9.5, 0)
  | mat("titanium", metallic=0.88, roughness=0.28)

skid_right = arc_tube(16, 1.15, 90, 20, 12)
  | rot(z, -135)
  | rot(x, 90)
  | align(z, max, 0.0)
  | move(0, -9.5, 0)
  | mat("titanium", metallic=0.88, roughness=0.28)
