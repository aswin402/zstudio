// ZStudio Showcase 3: Parametric Watertight CAD Gearbox
units("mm")

def bore_hole(r, h) = cyl(r, h + 2, 20) | move(0, 0, -1)

_axle_cut = bore_hole(3.0, 8.0)
_mount_hole = bore_hole(2.0, 4.0)

plate = box(40, 26, 4) | bevel(vertical, 0.4) | cut(_mount_hole, at=[[-15, -8, 0], [15, -8, 0], [-15, 8, 0], [15, 8, 0]]) | mat("anodized", metallic=0.85, roughness=0.32)
drive_gear = gear(12, 1.4, 6) | cut(_axle_cut) | move(-8, 0, 4) | mat("steel", metallic=0.92, roughness=0.22)
pinion = gear(8, 1.4, 6) | cut(_axle_cut) | move(10, 0, 4) | mat("brass", metallic=0.9, roughness=0.28)
