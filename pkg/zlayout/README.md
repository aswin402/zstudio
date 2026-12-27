# zlayout

Pure-Blood Flexbox and CSS Grid layout engine for ZStudio. Zero external dependencies (`std` only, `caps: []`), zero C FFI, deterministic floating-point geometry.

## Features

- Arena-backed `Tree` using copyable `NodeId` handles
- CSS Flexbox layout (`Row`, `RowReverse`, `Column`, `ColumnReverse`, wrapping, `flex_grow`, `flex_shrink`, `flex_basis`, `justify`, `align_items`, `align_self`, `gap_x`/`gap_y`)
- CSS Grid layout (`Px`, `Percent`, `Fr`, `Auto` tracks, auto-placement, `grid_col_span`, `grid_row_span`, `gap_x`/`gap_y`)
- Block layout (`Display.Block`) and hidden subtrees (`Display.None`)
- `Position.Absolute` inset resolution out of sibling flow
- Intrinsic leaf measurement via `Tree.compute_with`
- Dirty-subtree tracking across mutations
- Content extent and `overflow_x`/`overflow_y` detection (including zero-width viewports)
- Strict input validation: non-finite values fail `Error.Kind.NonFiniteInput`, invalid handles fail `Error.Kind.InvalidNode`, and parent cycles fail `Error.Kind.CycleDetected`

## Verification

```sh
blood test pkg/zlayout && blood check pkg/zlayout && blood lint pkg/zlayout
```
