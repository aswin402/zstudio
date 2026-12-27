// Real-World Showcase 3: Parametric Quadcopter CNC Unibody Frame + Motors
// Open in GUI: ./target/zstudio-ui examples/drone-frame-cad/drone.zs
units("mm")

def hole_loop(cx, cy, r, n=16) = [[cx + r * cos(rad(i * 360 / n)), cy + r * sin(rad(i * 360 / n))] for i in range(n)]

// CNC-milled unibody carbon/titanium X-frame plate (z = 0..3.6mm) with flared motor pads + 5 machined cutouts
_frame_outer = [
  [15.0, 7.5],
  [23.2, 18.6], [29.0, 19.2], [32.4, 24.0], [31.8, 29.0], [29.0, 31.8], [24.0, 32.4], [19.2, 29.0], [18.6, 23.2],
  [7.5, 13.0], [-7.5, 13.0],
  [-18.6, 23.2], [-19.2, 29.0], [-24.0, 32.4], [-29.0, 31.8], [-31.8, 29.0], [-32.4, 24.0], [-29.0, 19.2], [-23.2, 18.6],
  [-15.0, 7.5], [-15.0, -7.5],
  [-23.2, -18.6], [-29.0, -19.2], [-32.4, -24.0], [-31.8, -29.0], [-29.0, -31.8], [-24.0, -32.4], [-19.2, -29.0], [-18.6, -23.2],
  [-7.5, -13.0], [7.5, -13.0],
  [18.6, -23.2], [19.2, -29.0], [24.0, -32.4], [29.0, -31.8], [31.8, -29.0], [32.4, -24.0], [29.0, -19.2], [23.2, -18.6],
  [15.0, -7.5]
]
_frame_holes = [
  hole_loop(0, 0, 4.6, 24),
  hole_loop(-10, -8, 1.2, 14),
  hole_loop(10, -8, 1.2, 14),
  hole_loop(-10, 8, 1.2, 14),
  hole_loop(10, 8, 1.2, 14)
]

frame_deck = extrude2d(_frame_outer, 3.6, _frame_holes)
  | align_z0(0)
  | mat("titanium", metallic=0.88, roughness=0.30)

// 4 hollow brass M3 FC standoffs seated flush on top of frame_deck (z = 3.6..8.2mm)
standoff_fl = pipe(2.1, 1.2, 4.6, 16) | align_z0(3.6) | move(-10, 8, 0) | mat("brass", metallic=0.92, roughness=0.22)
standoff_fr = pipe(2.1, 1.2, 4.6, 16) | align_z0(3.6) | move(10, 8, 0) | mat("brass", metallic=0.92, roughness=0.22)
standoff_rl = pipe(2.1, 1.2, 4.6, 16) | align_z0(3.6) | move(-10, -8, 0) | mat("brass", metallic=0.92, roughness=0.22)
standoff_rr = pipe(2.1, 1.2, 4.6, 16) | align_z0(3.6) | move(10, -8, 0) | mat("brass", metallic=0.92, roughness=0.22)

// Closed-top hollow aerodynamic canopy hood seated flush on the 4 standoffs (z = 8.2..14.6mm)
canopy = box(24, 18, 6.4)
  | bevel(vertical, 2.4)
  | shell(1.6, true)
  | rot(x, 180)
  | align_z0(8.2)
  | mat("steel", metallic=0.84, roughness=0.26)

// 4 brushless motors seated flush on the 4 motor pads (z = 3.6mm) + protective torus guards
def motor_stator(deg) = cyl(5.0, 4.2, 24) | align_z0(3.6) | move(cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0)
def motor_bell(deg) = pipe(6.4, 5.2, 4.6, 28) | align_z0(3.6) | move(cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0)
def prop_nut(deg) = cone(2.2, 0.7, 3.2, 20) | align_z0(7.8) | move(cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 0)
def prop_guard(deg) = torus(14.5, 1.1, 32, 12) | move(cos(rad(deg)) * 36.0, sin(rad(deg)) * 36.0, 8.8)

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

guard_1 = prop_guard(45) | mat("anodized", metallic=0.82, roughness=0.30)
guard_2 = prop_guard(135) | mat("anodized", metallic=0.82, roughness=0.30)
guard_3 = prop_guard(225) | mat("anodized", metallic=0.82, roughness=0.30)
guard_4 = prop_guard(315) | mat("anodized", metallic=0.82, roughness=0.30)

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
