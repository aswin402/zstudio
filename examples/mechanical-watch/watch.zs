// Real-World Showcase 1: Precision Mechanical Watch Movement & Case
// Open in GUI: ./target/zstudio-ui examples/mechanical-watch/watch.zs
units("mm")

// Reusable parametric primitives
def bore(r, h) = cyl(r, h + 2, 24)
def lug(sx, sy) = box(4.4, 7.6, 5.0) | bevel(vertical, 0.8) | align_z0(0.8) | move(sx * 10.6, sy * 19.2, 0)

// Case body: hollowed titanium housing with 4 beveled strap lugs (z = 0..8.2mm)
_case_cavity = cyl(15.2, 7.0, 40) | align_z0(2.0)
_crystal_step = cyl(16.6, 2.2, 40) | align_z0(6.6)
_crown_tube_hole = cyl(2.0, 7.0, 20) | rot(y, 90) | move(16.5, 0, 4.1)

watch_case = cyl(18.5, 8.2, 48)
  | align_z0(0)
  | add(lug(-1, 1))
  | add(lug(1, 1))
  | add(lug(-1, -1))
  | add(lug(1, -1))
  | cut(_case_cavity)
  | cut(_crystal_step)
  | cut(_crown_tube_hole)
  | mat("titanium", metallic=0.90, roughness=0.24, texture="brushed", anisotropy=0.55)

// Chamfered 18K gold bezel ring seated flush on top of watch_case (z = 8.2..10.2mm)
bezel = revolve([[15.7, 0.0], [18.5, 0.0], [18.5, 0.9], [17.4, 2.0], [16.2, 2.0], [15.7, 1.5]], 48)
  | on(watch_case, 0.0)
  | mat("gold", metallic=0.96, roughness=0.14)

// Winding crown assembly on the 3-o'clock flank (knurled 18-tooth gold crown)
crown_stem = cyl(1.25, 1.8, 20)
  | rot(y, 90)
  | align(x, min, 18.5)
  | move(0, 0, 4.1)
  | mat("steel", metallic=0.92, roughness=0.22)

crown = gear(18, 0.17, 2.8)
  | rot(y, 90)
  | align(x, min, 20.3)
  | move(0, 0, 4.1)
  | mat("gold", metallic=0.96, roughness=0.16, texture="knurled")

// Mechanical movement gear train inside the case cavity (above z = 2.0mm caseback)
// Mainspring barrel (16T, m=0.65 => r_pitch=5.20) + Center pinion (10T, m=0.65 => r_pitch=3.25)
// Center distance = 5.20 + 3.25 = 8.45mm
_axle_lg = bore(1.7, 3.0)
_axle_sm = bore(1.15, 3.0)

mainspring_gear = gear(16, 0.65, 2.2)
  | cut(_axle_lg)
  | align_z0(2.15)
  | move(-3.8, 3.2, 0)
  | mat("steel", metallic=0.93, roughness=0.18)

center_pinion = gear(10, 0.65, 2.5)
  | cut(_axle_sm)
  | rot(z, 18)
  | align_z0(2.15)
  | move(4.65, 3.2, 0)
  | mat("brass", metallic=0.92, roughness=0.22)

// Escapement balance wheel (lower sub-dial) + ruby-copper jewel bearings
balance_ring = pipe(4.6, 3.5, 1.4, 36)
  | align_z0(2.6)
  | move(0.0, -7.8, 0)
  | mat("gold", metallic=0.95, roughness=0.16)

balance_hub = cyl(1.3, 2.2, 20)
  | align_z0(2.2)
  | move(0.0, -7.8, 0)
  | mat("copper", metallic=0.88, roughness=0.20)

jewel_main = cyl(1.4, 3.2, 20) | align_z0(2.2) | move(-3.8, 3.2, 0) | mat("copper", metallic=0.86, roughness=0.18)
jewel_pinion = cyl(0.9, 3.4, 20) | align_z0(2.2) | move(4.65, 3.2, 0) | mat("copper", metallic=0.86, roughness=0.18)

// Dial center pinion & floating watch hands
center_cap = cyl(1.15, 1.4, 20) | align_z0(5.6) | mat("gold", metallic=0.96, roughness=0.14)
hour_hand = box(1.1, 7.6, 0.45) | align_z0(5.85) | move(0.0, 5.05, 0) | rot(z, -42) | mat("steel", metallic=0.95, roughness=0.15)
minute_hand = box(0.85, 11.2, 0.45) | align_z0(6.45) | move(0.0, 6.85, 0) | rot(z, 28) | mat("gold", metallic=0.96, roughness=0.14)

// Watertight domed sapphire crystal seated cleanly inside the bezel bore (r=15.5 < 15.7)
crystal = cyl(15.5, 0.75, 48, z0=8.25)
  | mat("sapphire", transmission=0.92, ior=1.77, roughness=0.03, thickness=1.2, clearcoat=1.0, attenuation="#eef7ff")

comp "watch_showcase" 640x360 @24fps 3s {
  bg("#090d16")
  seq "hero" 1.6s {
    stage3d(["watch_case", "bezel", "crown_stem", "crown", "mainspring_gear", "center_pinion", "balance_ring", "balance_hub", "jewel_main", "jewel_pinion", "center_cap", "hour_hand", "minute_hand", "crystal"], view="iso", z=0)
    rect(name="title_card", x=20, y=266, w=276, h=72, rx=10, fill="#0b1120", fill_to="#152238", stroke="#f59e0b", stroke_w=1.5, opacity=0.92, z=8)
    text("CALIBRE Z-01", name="watch_title", size=22, x=34, y=278, w=248, h=30, color="#f8fafc", z=10)
    text("TITANIUM + 18K GOLD MOVEMENT", name="watch_sub", size=11, x=34, y=312, w=248, h=18, color="#fbbf24", z=10)
    tone(freq=1200, dur=0.04s, at=0.0s, wave="triangle", gain=0.18, attack=0.002, release=0.02)
    tone(freq=980, dur=0.04s, at=0.25s, wave="triangle", gain=0.15, attack=0.002, release=0.02)
    tone(freq=1200, dur=0.04s, at=0.50s, wave="triangle", gain=0.18, attack=0.002, release=0.02)
    tone(freq=980, dur=0.04s, at=0.75s, wave="triangle", gain=0.15, attack=0.002, release=0.02)
    tone(freq=1200, dur=0.04s, at=1.00s, wave="triangle", gain=0.18, attack=0.002, release=0.02)
    tone(freq=980, dur=0.04s, at=1.25s, wave="triangle", gain=0.15, attack=0.002, release=0.02)
  }
  seq "engineering" after("hero", -0.1s) 1.5s {
    stage3d(["watch_case", "bezel", "crown_stem", "crown", "mainspring_gear", "center_pinion", "balance_ring", "balance_hub", "jewel_main", "jewel_pinion", "center_cap", "hour_hand", "minute_hand", "crystal"], view="quad", z=0)
    rect(name="spec_pill", x=180, y=320, w=280, h=28, rx=8, fill="#0f172a", stroke="#38bdf8", stroke_w=1.5, opacity=0.94, z=8)
    text("37MM CASE  ·  16T + 10T GEAR TRAIN", name="spec_txt", size=11, x=180, y=327, w=280, h=16, align="center", color="#38bdf8", z=10)
    tone(freq=523.25, dur=0.35s, at=0.0s, wave="sine", gain=0.18)
  }
}
