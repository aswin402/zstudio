// Shared modular studio theme & parametric macros imported by `launch.zs`
units("mm")

BRAND_ACCENT = "#38bdf8"
BRAND_WARM = "#f59e0b"
BRAND_INK = "#f8fafc"

env("cyber", intensity=1.15, bg=true, blur=0.30)
light(type="rect", pos=[24, -22, 26], target=[0, 0, 10], color=BRAND_ACCENT, intensity=3.5, size=[18, 10])
light(type="point", pos=[-22, -16, 18], color=BRAND_WARM, intensity=3.8)
fog(color="#050812", density=0.0042)

def bezel_ring(r, tube, tilt_x, tilt_y, z_pos) = torus(r, tube, 48, 20) | smooth(55) | rot(x, tilt_x) | rot(y, tilt_y) | move(0, 0, z_pos)
