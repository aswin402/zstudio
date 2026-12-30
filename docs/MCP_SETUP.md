# ZStudio MCP & AI Agent Setup Guide (`v0.3.1`)

**`zstudio-mcp`** is a pure-Blood, zero-external-binary Model Context Protocol (MCP) server speaking newline-delimited JSON-RPC 2.0 over `stdio`. Its entire 5-tool schema fits in **`<= 4,400` characters** and its `.zs` core specification fits in **`<= 2,400` characters** — giving AI coding agents full 2D vector & photo finishing, kinetic video & NLE timelines, watertight 3D CAD, volumetric path tracing, polyphonic music, and **25-format** pure-Blood export powers (including layered `.psd` and `.fcpxml` v1.10) without bloating the context window.

---

## 1. Build `zstudio-mcp` (and `zstudio` CLI)

```sh
git clone https://github.com/aswin402/zstudio.git
cd zstudio
blood build apps/zstudio-cli --release -o target/zstudio
blood build apps/zstudio-mcp --release -o target/zstudio-mcp
```

*(Optional: copy `target/zstudio` and `target/zstudio-mcp` into `/usr/local/bin` or `~/.local/bin` so every client finds them on `PATH`.)*

---

## 2. Connect Your AI Agent Client

### Claude Code

Add ZStudio at project or user scope via CLI:

```sh
claude mcp add zstudio -- /abs/path/to/zstudio/target/zstudio-mcp --journal .zstudio/tx.journal
```

Or drop `.mcp.json` in your project root:

```json
{
  "mcpServers": {
    "zstudio": {
      "command": "/abs/path/to/zstudio/target/zstudio-mcp",
      "args": ["--journal", ".zstudio/tx.journal"]
    }
  }
}
```

### Cursor

Add to `.cursor/mcp.json` (project) or `~/.cursor/mcp.json` (global):

```json
{
  "mcpServers": {
    "zstudio": {
      "command": "/abs/path/to/zstudio/target/zstudio-mcp",
      "args": ["--journal", ".zstudio/tx.journal"]
    }
  }
}
```

### Claude Desktop

Add to `claude_desktop_config.json`:

- **Linux:** `~/.config/Claude/claude_desktop_config.json`
- **macOS:** `~/Library/Application Support/Claude/claude_desktop_config.json`

```json
{
  "mcpServers": {
    "zstudio": {
      "command": "/abs/path/to/zstudio/target/zstudio-mcp",
      "args": ["--journal", "/tmp/zstudio-tx.journal"]
    }
  }
}
```

### Antigravity / Generic Stdio MCP Clients

Add under `mcpServers` in your client's MCP configuration file:

```json
{
  "mcpServers": {
    "zstudio": {
      "command": "/abs/path/to/zstudio/target/zstudio-mcp",
      "args": ["--journal", ".zstudio/tx.journal"]
    }
  }
}
```

### Install the Bundled AI Agent Skill (`SKILL.md`)

ZStudio ships a ready-to-use agent skill at [`skills/zstudio/SKILL.md`](../skills/zstudio/SKILL.md) with token-efficient workflows, `.zs` quick reference, `SHOTBOOK` recipes, and CAD hygiene tips. Copy or symlink `skills/zstudio` into your agent's skills directory (e.g., `~/.claude/skills/zstudio`, `.cursor/skills/zstudio`, or `~/.gemini/config/skills/zstudio`).

---

## 3. The 5-Tool Delta-First Transactional Workflow

| Tool | Role | Notes |
|---|---|---|
| `eval` | Evaluate `.zs` `code` or `file`, optionally writing `out: [...]` renders/exports in **1 turn** | `strict: true` (default) auto-rolls back memory + `--journal` on DSL, manifold, or `Severity.Error` lint failure |
| `inspect` | Non-mutating queries: part manifold metrics, 4-state `clearance`, planar `section`, MRT `pick`, `recipes`, on-demand `topic` docs, perceptual `audit`, or SSIM `diff` | Topics: `core`, `2d`, `3d`, `motion`, `shaders`, `recipes`, `audio`, `color`, `gbnf`, `audit`, `diff` |
| `tx` | Instant copy-on-write `checkpoint`, `rollback`, `undo`, `redo`, `reset` | Synced atomically with `--journal` |
| `lint` | Static pre-render check across CAD manifold/contacts, layout/text overflow, timeline/rig cycles, audio clipping/LUFS, and `STALE_OVERRIDE_PATH` drift | Pass `overrides` to validate `.zs.overrides.json` |
| `export` | Export one `path` or batch `paths[]` across all **25** pure-Blood formats (including textured `.glb` with embedded PNG PBR maps, layered `.psd` & `.fcpxml`) | Supports `--mode pathtrace`, `channel`, `samples`, `bounces`, `frames`, `view`, `transparent` |

### Recommended Agent Loop

1. **Pull only the grammar slice you need:** `inspect(topic="core")` (<= 2,400 chars) or `inspect(topic="3d")`.
2. **Build + verify in one turn:** call `eval(code=..., strict=true, out=["out/preview.png", "out/part.glb"])`.
3. **Verify numbers before high-sample renders:** run `inspect(part=...)`, `inspect(clearance=["a","b"])`, and `inspect(topic="audit", at=0.95)` to verify watertightness (`WT=ok NM=0`), zero overlaps, visual contrast/gamut, and `-14 LUFS` audio compliance.
4. **Prevent visual regressions in CI or iteration loops:** compare frames via `inspect(topic="diff", a="out/before.png", b="out/after.png")` or CLI:
   ```sh
   ./target/zstudio audit --strict scene.zs --at 0.95 --json
   ./target/zstudio diff out/before.png out/after.png --heatmap out/diff.png --threshold 0.98 --json
   ```

---

## 4. Live Human + AI Agent Co-Editing (`--watch` & `--bridge`)

Run the native Vulkan desktop Studio side-by-side with your AI agent:

```sh
./target/zstudio-ui scene.zs --watch --bridge .zstudio/ui-state.json
```

- **Agent edits `scene.zs`:** `zstudio-ui` hot-reloads immediately while preserving the human's 360° camera orbit, playhead position, active panel tab (`Params` / `Scene` / `Mixer` / `Color` / `Lint`), broadcast scope mode, and work-area loop.
- **Human tweaks visuals in the UI:** Smart Material `Wear`/`Dirt`/`Dust`/`Glow`, 3D surface `paint_strokes`, R/G/B Curves & Levels, transform gizmos, Bezier curves, 2D Vector Pen paths, Puppet Warp pins, Timeline Markers, Dopesheet clip trims, and per-track Audio Mixer gain/pan/mute/solo changes save cleanly into `scene.zs.overrides.json` without clobbering the agent's `.zs` source code.
- **Agent reads human state:** Passing `overrides: "scene.zs.overrides.json"` to `eval` or `lint` applies the human's non-destructive tweaks directly in headless renders and flags any `STALE_OVERRIDE_PATH` if the agent renames a solid, layer, or audio track.
