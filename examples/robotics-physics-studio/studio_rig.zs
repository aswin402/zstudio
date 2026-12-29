// Real-World Showcase 13: Articulated 2-Bone IK Robotics, Rigid-Body Physics & Interactive 2D Pen Studio
// Demonstrates v0.0.9 Superpowers in 100% Pure Native Blood (`caps: []` in all engine packages):
//   - Analytical 2-Bone Inverse Kinematics (`ik(...)`) with animated tracking target (`anim("arm_ik", ...)`)
//   - Hierarchical 3D Rigging (`rig(...)`) parenting rotating beacon & gimbal rings onto moving joints
//   - Deterministic 3D Rigid-Body Drop, Bounce & Corner-Tumble Physics (`physics_world(...)`, `physics(...)`)
//   - Interactive 2D Vector Pen & Cubic-Bezier Node Editor (`--gizmo pen`, draggable anchors & handles)
// Open in Interactive 2D Pen Editor: ./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --gizmo pen --at 1.15
// Open in Dopesheet Animation View:  ./target/zstudio-ui examples/robotics-physics-studio/studio_rig.zs --dopesheet --at 0.55
// Export H.264 P-slice + fLaC MP4:   ./target/zstudio eval --strict --out out/robotics.mp4 examples/robotics-physics-studio/studio_rig.zs
units("mm")

env("cyber", intensity=1.15, bg=true, blur=0.30)
light(type="rect", pos=[24, -26, 30], target=[0, 0, 10], color="#38bdf8", intensity=3.8, size=[20, 12])
light(type="point", pos=[-24, -18, 22], color="#f59e0b", intensity=4.0)
fog(color="#050812", density=0.0040)

// 1. Stationary carbon-fiber robotics stage & pedestal (clean non-overlapping rest assembly)
stage_base = cyl(19.5, 2.6, 56, z0=0)
  | bevel(top_rim, 0.7, 3)
  | mat("carbon", tex_scale=0.60, clearcoat=0.72, clearcoat_roughness=0.08)

turret = cyl(5.0, 2.8, 40, at=[-7.5, 0, 0], z0=2.64)
  | bevel(top_rim, 0.5, 3)
  | mat("titanium", color="#1e293b", metallic=0.88, roughness=0.22)

// 2. Articulated 2-Bone IK Industrial Arm (cleanly stacked in rest pose -> zero overlap on CAD lint!)
upper_arm = cyl(1.35, 11.0, 32, at=[-7.5, 0, 0], z0=5.55)
  | bevel(top_rim, 0.3, 2)
  | mat("gold", color="#f5b841", metallic=0.95, roughness=0.18, texture="brushed")

forearm = cyl(1.05, 9.5, 32, at=[-7.5, 0, 0], z0=16.65)
  | bevel(top_rim, 0.25, 2)
  | mat("steel", color="#cbd5e1", metallic=0.92, roughness=0.20)

_cells = voronoi(0.60, edges=true)
_glow = smoothstep(0.10, 0.88, _cells) * "#38bdf8"
gripper_head = sphere(1.75, 32, 20, at=[-7.5, 0, 0], z0=26.25)
  | smooth(60)
  | mat("sensor", color="#0c1524", metallic=0.80, roughness=0.18)
  | shader(color="#0a1628", emissive=_glow + fresnel(2.2) * "#38bdf8", emissive_strength=4.2)

// 3. Hierarchical 3D Rig: rotating orbital ring & crystal beacon parented cleanly on the right pedestal
rig_pedestal = cyl(3.4, 2.0, 36, at=[9.5, 6.2, 0], z0=2.64)
  | bevel(top_rim, 0.35, 2)
  | mat("obsidian", color="#0f172a", metallic=0.85, roughness=0.25)

rig_ring = torus(4.0, 0.55, 40, 16)
  | smooth(55)
  | rot(x, 22)
  | move(9.5, 6.2, 7.6)
  | mat("gold", metallic=0.96, roughness=0.16)

rig_beacon = sphere(1.4, 28, 18)
  | smooth(55)
  | move(13.5, 6.2, 10.6)
  | mat("cyan_beacon", color="#38bdf8", emissive="#22d3ee", emissive_strength=3.6)

// 4. Deterministic Rigid-Body Dropped Product Cubes & Sapphire Sphere (starting airborne above stage!)
drop_cube_a = box(3.6, 3.6, 3.6)
  | bevel(all, 0.35, 2)
  | rot(x, 24)
  | rot(y, 18)
  | move(5.0, -5.2, 16.5)
  | mat("amber_cube", color="#f59e0b", metallic=0.72, roughness=0.22, clearcoat=0.6)

drop_cube_b = box(3.2, 3.2, 3.2)
  | bevel(all, 0.32, 2)
  | rot(x, -20)
  | rot(z, 32)
  | move(10.8, -3.4, 21.5)
  | mat("cobalt_cube", color="#38bdf8", metallic=0.78, roughness=0.20, clearcoat=0.7)

drop_sphere = sphere(2.1, 32, 22)
  | smooth(60)
  | move(1.2, -7.8, 19.5)
  | mat("glass", transmission=0.94, ior=1.54, dispersion=0.45, roughness=0.03, thickness=4.2)

// 5. 3-second Robotics + Physics + Interactive 2D Vector Bezier Composition
comp "robotics_studio" 1280x720 @24fps 3s {
  bg("#050811")
  audio_fx(normalize=-14.0, comp_db=-12.0, eq_low=1.8, eq_high=1.4, reverb=0.14, limiter=-1.0)
  vfx(flare=0.24, flare_x=0.36, flare_y=0.42, flare_color="#38bdf8", flare_len=0.58)

  // Deterministic 3D rigid-body world (floor sits right on stage_base top z = 2.62 mm!)
  physics_world(gravity=-165.0, floor_z=2.62, substeps=240)
  physics("drop_cube_a", shape="box", mass=1.2, restitution=0.56, friction=0.45, vel=[-3.0, 2.0, 0.0], ang_vel=[2.2, -1.8, 1.4], start=0.0s)
  physics("drop_cube_b", shape="box", mass=1.0, restitution=0.60, friction=0.42, vel=[-4.5, -1.5, 0.0], ang_vel=[-1.6, 2.5, -1.2], start=0.15s)
  physics("drop_sphere", shape="sphere", mass=0.9, restitution=0.72, friction=0.30, vel=[4.0, 3.0, 0.0], start=0.08s)

  // Analytical 2-Bone IK chain anchored on top of turret (-7.5, 0, 5.44)
  ik("arm_ik", upper="upper_arm", lower="forearm", end="gripper_head", root=[-7.5, 0.0, 5.44], len_upper=11.0, len_lower=9.5, target=[2.5, -5.0, 12.0], pole=[-7.5, -8.0, 18.0])

  // Hierarchical 3D parent-child rig (rotating rig_ring automatically orbits rig_beacon!)
  rig("rig_ring", pivot=[9.5, 6.2, 7.6])
  rig("rig_beacon", parent="rig_ring", pivot=[9.5, 6.2, 7.6])

  seq "demo" 3s {
    sfx("chord", name="bed", at=0.0s, dur=2.9s, freq=220.0, gain=0.42, duck_by="hits", duck_db=-8.0)
    sfx("impact", name="hits", at=0.42s, dur=0.55s, freq=82.0, gain=0.72)
    sfx("chime", at=0.62s, dur=0.70s, freq=528.0, gain=0.52)
    sfx("kick", at=0.0s, dur=0.25s, freq=108.0, gain=0.68)
    sfx("kick", at=1.0s, dur=0.25s, freq=108.0, gain=0.68)
    sfx("snare", at=1.5s, dur=0.20s, freq=180.0, gain=0.50)
    sfx("kick", at=2.0s, dur=0.25s, freq=108.0, gain=0.68)

    stage3d(["stage_base", "turret", "upper_arm", "forearm", "gripper_head", "rig_pedestal", "rig_ring", "rig_beacon", "drop_cube_a", "drop_cube_b", "drop_sphere"], name="hero3d", view="iso", x=0, y=0, w=1280, h=720, z=1)
    anim("hero3d", "camera_yaw", -46, -12, ease="in_out_cubic")
    anim("hero3d", "camera_pitch", 26, 20, ease="in_out_sine")
    anim("hero3d", "camera_zoom", 1.55, 1.62, ease="in_out_sine")

    // Smoothly drive the 2-bone IK gripper target across the studio!
    anim("arm_ik", "target_x", 6.5, 0.5, ease="in_out_cubic", yoyo=true)
    anim("arm_ik", "target_y", -6.0, 2.5, ease="in_out_sine", yoyo=true)
    anim("arm_ik", "target_z", 14.5, 7.2, ease="in_out_cubic", yoyo=true)

    // Rotate parent rig_ring — child rig_beacon orbits automatically!
    anim("rig_ring", "rot_z", 0, 360, ease="linear")

    // Editable cubic-Bezier 2D vector telemetry curve (open with `--gizmo pen` to drag nodes & handles!)
    path(name="ik_arc_curve", d="M 86 588 C 210 512 318 624 446 534 C 556 456 676 586 806 516", stroke="#38bdf8", stroke_w=3.2, cap="round", join="round", glow="#38bdf8", glow_blur=10, z=8)

    // Minimal editorial studio header & readout
    text("IK RIGGING & PHYSICS STUDIO", name="title", split="words", enter="slide_up", stagger=0.06s, enter_dur=0.35s, size=36, x=48, y=68, w=720, h=48, color="#f8fafc", z=10)
    text("2-BONE IK  ·  HIERARCHICAL RIG  ·  RIGID-BODY PHYSICS  ·  2D VECTOR PEN", name="subtitle", size=14, x=48, y=118, w=740, h=24, color="#38bdf8", z=10)
  }

  grade(preset="cinematic", exposure=0.05, contrast=0.08, saturation=-0.16, halation=0.16, vignette=0.22, grain=0.05)
  timecode(name="smpte_hud", x=1088, y=646, mode="nondrop", size=16, color="#e4e4e7", bg="#09090bcc", z=12)
}
