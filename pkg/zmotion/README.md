# zmotion

Pure-Blood (`caps: []`) rational timeline, anchored DAG solver, easing and spring evaluator, additive multi-track choreography, 1D/2D/3D stagger calculators, deterministic gradient noise / wiggle, `BRAND.md`/`MOTION.md` parser, and `SHOTBOOK` shot recipe catalog.

## Modules

- `time.blood` — Exact `254_016_000_000` ticks/sec broadcast rational timebase (FilmCraft exact integer timebase), `Tick`, `FrameRate` (`24`, `25`, `30`, `50`, `60`, `120`, `23.976`, `29.97`, `59.94`), overflow-safe 128-bit frame/sample/tick conversion (`from_sample`/`to_sample`), and `zmedia.BeatAnalysis` beat-to-tick helpers.
- `easing.blood` — Standard easing curves, Newton-Raphson `CubicBezier`, damped harmonic oscillator `Spring`, `Steps`, `Keyframe`, `TrackBlend`, and `evaluate_tracks`.
- `edit.blood` — Deterministic interactive keyframe editing (`insert_or_update_keyframe`, `delete_keyframe_at`, `move_keyframe_at`, `set_keyframe_bezier_at`, `get_keyframe_bezier_handles`, `sample_track_curve`).
- `motion_path.blood` — Centripetal Catmull-Rom 3D spline evaluator with 256-step arc-length reparameterization, curvature-driven banking roll, and Z-up spherical `look_at_yaw_pitch`.
- `rig.blood` — Row-major 4×4 matrix utilities (`mat4_identity`, `mat4_mul`, `mat4_transform_point`, `mat4_transform_dir`, `mat4_from_trs_pivot`, `mat4_from_basis`), Kahn topological rig hierarchy evaluator (`evaluate_rig_hierarchy`), and exact analytical Law-of-Cosines 2-bone IK solver (`solve_ik_2bone`).
- `physics.blood` — Deterministic fixed-timestep 3D rigid-body simulator (`simulate_rigid_bodies_at`) using unit quaternions, 8-corner box and sphere floor contacts with projected Gauss-Seidel restitution/Coulomb friction, pairwise sphere/box collisions, damping, and sleep settling.
- `timeline.blood` — `Anchor`, `SequenceSpec`, `ResolvedSpan`, and Kahn topological DAG resolver with cycle, unknown anchor, negative start underflow, and zero-duration guards.
- `stagger.blood` — `StaggerFrom` and 1D/2D/3D stagger delay calculators.
- `noise.blood` — Deterministic SplitMix64 hash-based 1D/2D gradient noise and `wiggle`.
- `expr.blood` — Pure-Blood safe motion expression engine (`ExprContext`, `Expr`, `parse_expr`, `validate_expr`, `eval_expr`) with arithmetic, comparisons, ternary/if, pick-whip `@layer.prop` references, deterministic fBm `wiggle`, `loop_cycle`/`loop_pingpong`, and audio-reactive variables.
- `interchange.blood` — OpenTimelineIO (`.otio`) JSON and CMX 3600 (`.edl`) timeline interchange (`export_otio`, `import_otio`, `export_edl`, `import_edl`).
- `brand.blood` — Structured Markdown `BRAND.md`/`MOTION.md` parser using `std.OrderedMap`.
- `recipes.blood` — 16+ built-in `SHOTBOOK` shot recipes (`list_recipes`, `expand_recipe`).
