# zmotion

Pure-Blood, zero-FFI (`caps: []`) broadcast rational timeline engine, anchored DAG solver, cubic-Bezier & spring evaluator, safe motion expression engine, 3D Catmull-Rom spline rails, hierarchical 3D rigging & 2-bone IK, deterministic 3D rigid-body physics, OpenTimelineIO (`.otio`) / CMX 3600 (`.edl`) interchange, `BRAND.md` parser, and `SHOTBOOK` recipe catalog.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.9.2 --path pkg/zmotion
```

Zero runtime capabilities (`caps: []`), zero C/C++ FFI, 100% deterministic across scrubbing and parallel rendering.

## Highlights

- **Exact Broadcast Rational Timebase (`time.blood`):** `254_016_000_000` ticks/sec integer timebase dividing evenly across `24`, `25`, `30`, `48`, `50`, `60`, `120`, NTSC drop-frame (`23.976` / `29.97` / `59.94`), and `44.1k` / `48k` / `96k` Hz audio with overflow-safe 128-bit frame/sample conversions and `zmedia.BeatAnalysis` beat-to-tick sync.
- **Easing, Springs & Interactive Curve Editor (`easing.blood`, `edit.blood`):** Penner curves, Newton-Raphson `CubicBezier`, damped harmonic oscillator `Spring`, `Steps`, additive multi-track `evaluate_tracks`, and interactive keyframe/tangent editing (`insert_or_update_keyframe`, `move_keyframe_at`, `set_keyframe_bezier_at`, `sample_track_curve`).
- **3D Spline Camera/Object Rails (`motion_path.blood`):** Centripetal Catmull-Rom 3D splines with 256-step arc-length reparameterization, curvature banking roll, and Z-up spherical `look_at_yaw_pitch`.
- **Hierarchical 3D Rigging & Analytical 2-Bone IK (`rig.blood`):** Kahn topological parent-child joint hierarchy (`evaluate_rig_hierarchy`) and exact Law-of-Cosines 2-bone inverse kinematics (`solve_ik_2bone`) with pole vectors and over-/under-extension clamping.
- **Deterministic 3D Rigid-Body Physics (`physics.blood`):** Fixed-timestep unit-quaternion impulse simulator (`simulate_rigid_bodies_at`) with 6-iteration projected Gauss-Seidel floor contacts, 15-axis SAT Box-Box / Box-Sphere / Sphere-Sphere collisions, Coulomb friction, corner-impact tumble torque, and sleep settling.
- **FilmCraft NLE Edit Algebra, Markers & Multicam (`nle_edit.blood`):** Formal `Tick`-exact **Razor split**, **Ripple trim/delete**, **Roll**, **Slip**, **Slide**, **Rate stretch**, **Lift**, and **J/L-cut split audio/video trim** operations; color-coded `TimelineMarker` navigation; and audio-envelope cross-correlation **Multicam sync (`sync_multicam_audio_offset`)** & angle switching.
- **Safe Motion Expressions, Timeline DAG & Interchange (`expr.blood`, `timeline.blood`, `stagger.blood`, `noise.blood`, `interchange.blood`, `brand.blood`, `recipes.blood`):** Deterministic `wiggle`/`loop_cycle`/`@layer.prop` expressions, Kahn topological sequence DAG, 1D/2D/3D stagger grids, **Apple/DaVinci FCPXML v1.10**, **OpenTimelineIO `.otio` (with `Marker.1`)**, and **CMX 3600 `.edl`** import/export, `BRAND.md` tokens, and 16 built-in `SHOTBOOK` shot recipes.

## Quickstart (Blood `0.0.24`)

```blood
import zmotion

pub fn solve_robot_arm() -> zmotion.Ik2BoneSolution {
    zmotion.solve_ik_2bone(
        [0.0, 0.0, 0.0],
        [10.0, 4.0, 8.0],
        [0.0, -1.0, 0.0],
        9.0,
        8.0,
    )
}
```

## Verification

```sh
blood check pkg/zmotion && blood lint pkg/zmotion && blood test pkg/zmotion
```
