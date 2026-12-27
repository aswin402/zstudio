# zmotion

Pure-Blood (`caps: []`) rational timeline, anchored DAG solver, easing and spring evaluator, additive multi-track choreography, 1D/2D/3D stagger calculators, deterministic gradient noise / wiggle, `BRAND.md`/`MOTION.md` parser, and `SHOTBOOK` shot recipe catalog.

## Modules

- `time.blood` — Exact `141_120_000` ticks/sec rational timebase, `Tick`, `FrameRate`, overflow-safe 128-bit frame/tick conversion, and `zmedia.BeatAnalysis` beat-to-tick helpers.
- `easing.blood` — Standard easing curves, Newton-Raphson `CubicBezier`, damped harmonic oscillator `Spring`, `Steps`, `Keyframe`, `TrackBlend`, and `evaluate_tracks`.
- `timeline.blood` — `Anchor`, `SequenceSpec`, `ResolvedSpan`, and Kahn topological DAG resolver with cycle, unknown anchor, negative start underflow, and zero-duration guards.
- `stagger.blood` — `StaggerFrom` and 1D/2D/3D stagger delay calculators.
- `noise.blood` — Deterministic SplitMix64 hash-based 1D/2D gradient noise and `wiggle`.
- `brand.blood` — Structured Markdown `BRAND.md`/`MOTION.md` parser using `std.OrderedMap`.
- `recipes.blood` — 16+ built-in `SHOTBOOK` shot recipes (`list_recipes`, `expand_recipe`).
