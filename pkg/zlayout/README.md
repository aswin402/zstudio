# zlayout

Pure-Blood, zero-FFI (`caps: []`) Flexbox and CSS Grid layout engine for ZStudio and standalone Blood applications. Zero external dependencies (`std` only) and deterministic floating-point geometry.

## Install

```sh
blood pkg add github:aswin402/zstudio@v0.9.0 --path pkg/zlayout
```

Zero runtime capabilities (`caps: []`), zero C/C++ FFI.

## Highlights

- **Arena-Backed Tree:** Copyable `NodeId` handles with O(1) lookup and dirty-subtree tracking across incremental mutations.
- **CSS Flexbox:** `Row`, `RowReverse`, `Column`, `ColumnReverse`, wrapping, `flex_grow`, `flex_shrink`, `flex_basis`, `justify`, `align_items`, `align_self`, and `gap_x`/`gap_y`.
- **CSS Grid:** `Px`, `Percent`, `Fr`, and `Auto` tracks, auto-placement, `grid_col_span`, `grid_row_span`, and `gap_x`/`gap_y`.
- **Block & Positioning:** `Display.Block`, hidden subtrees (`Display.None`), and `Position.Absolute` inset resolution out of sibling flow.
- **Intrinsic Measurement & Overflow:** Custom leaf measurement via `Tree.compute_with`, exact content extent calculation, and `overflow_x`/`overflow_y` detection (used by ZStudio's static linter to catch clipped UI cards and text).
- **Strict Validation:** Non-finite inputs fail `Error.Kind.NonFiniteInput`, invalid handles fail `Error.Kind.InvalidNode`, and parent cycles fail `Error.Kind.CycleDetected`.

## Quickstart (Blood `0.0.24`)

```blood
import zlayout

pub fn compute_row_boxes() -> (zlayout.Rect, zlayout.Rect) fails { zlayout.Error } {
    let tree = zlayout.Tree.new()
    let root_style = zlayout.Style.flex_row()
    let root = tree.new_node(root_style)
    let left = tree.new_node(zlayout.Style.fixed(120.0, 48.0))
    let right = tree.new_node(zlayout.Style.fixed(200.0, 48.0))
    tree.add_child(root, left)?
    tree.add_child(root, right)?
    tree.compute(root, 400.0, 100.0)?
    (tree.layout(left)?, tree.layout(right)?)
}
```

## Verification

```sh
blood check pkg/zlayout && blood lint pkg/zlayout && blood test pkg/zlayout
```
