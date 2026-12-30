#!/bin/sh
set -eu
script_dir="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
repo_root="$(CDPATH= cd -- "$script_dir/../.." && pwd)"
cd "$repo_root"

OUT="out/all-features-demo"
rm -rf "$OUT"
mkdir -p "$OUT/image_2d" "$OUT/3d_cad" "$OUT/3d_renders" "$OUT/video_nle" "$OUT/audio" "$OUT/pbr_textures"

echo "=== [1/6] Strict Lint & Perceptual/Broadcast Audio QA Audit ==="
./target/zstudio lint --strict examples/all-features-demo/poster_2d.zs
./target/zstudio audit --strict examples/all-features-demo/poster_2d.zs --at 0.8
./target/zstudio lint --strict examples/all-features-demo/master_studio.zs
./target/zstudio audit --strict examples/all-features-demo/master_studio.zs --at 0.95

echo "=== [2/6] Exporting 2D Image, Vector, Print, Animated APNG & Layered PSD Formats ==="
./target/zstudio eval --journal /tmp/zdemo_2d.journal --strict --at 0.8 \
  --out "$OUT/image_2d/poster_2d.png" \
  --out "$OUT/image_2d/poster_2d.exr" \
  --out "$OUT/image_2d/poster_2d.svg" \
  --out "$OUT/image_2d/poster_2d.pdf" \
  --out "$OUT/image_2d/poster_2d.psd" \
  --out "$OUT/image_2d/poster_2d.lottie.json" \
  examples/all-features-demo/poster_2d.zs
./target/zstudio render examples/all-features-demo/poster_2d.zs --frames 0..24 --size 640x360 --out "$OUT/image_2d/poster_2d_anim.apng"

echo "=== [3/6] Exporting 3D Render Modes, 4-View CAD Sheet & Diagnostic Baked Channels ==="
./target/zstudio render examples/all-features-demo/master_studio.zs --at 0.95 --out "$OUT/3d_renders/01_master_shaded.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --mode pathtrace --samples 32 --bounces 4 --at 0.95 --out "$OUT/3d_renders/02_master_volumetric_pathtrace.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --mode clay --out "$OUT/3d_renders/03_3d_clay.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --mode wireframe --out "$OUT/3d_renders/04_3d_wireframe.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --mode section --out "$OUT/3d_renders/05_3d_section.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --channel ao --out "$OUT/3d_renders/06_baked_ao.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --channel curvature --out "$OUT/3d_renders/07_baked_curvature.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view iso --size 1280x720 --channel normal --out "$OUT/3d_renders/08_baked_normal.png"
./target/zstudio render examples/all-features-demo/master_studio.zs --view quad --size 1280x720 --out "$OUT/3d_renders/09_3d_four_view.png"

echo "=== [4/6] Exporting Watertight 3D CAD, Textured GLB, Dimensioned Blueprints & PBR Texture Sets ==="
./target/zstudio eval --journal /tmp/zdemo_3d.journal --strict --view iso \
  --out "$OUT/3d_cad/master_textured.glb" \
  --out "$OUT/3d_cad/master.stl" \
  --out "$OUT/3d_cad/master.obj" \
  --out "$OUT/3d_cad/master.3mf" \
  --out "$OUT/3d_cad/master.step" \
  --out "$OUT/3d_cad/master_blueprint.svg" \
  --export-textures "$OUT/pbr_textures" --texture-preset gltf \
  examples/all-features-demo/master_studio.zs
./target/zstudio eval --journal /tmp/zdemo_bp.journal --strict --part forge_core \
  --out "$OUT/3d_cad/forge_core_blueprint.svg" \
  examples/all-features-demo/master_studio.zs

echo "=== [5/6] Exporting Video (H.264+FLAC MP4, FFV1 MKV, GIF), Audio (WAV/FLAC) & NLE (FCPXML/OTIO/EDL/SRT/VTT) ==="
./target/zstudio render examples/all-features-demo/master_studio.zs --frames 0..36 --out "$OUT/video_nle/master_h264_flac.mp4"
./target/zstudio render examples/all-features-demo/master_studio.zs --frames 0..24 --out "$OUT/video_nle/master_lossless_ffv1.mkv"
./target/zstudio render examples/all-features-demo/master_studio.zs --frames 0..24 --size 640x360 --out "$OUT/video_nle/master_preview.gif"
./target/zstudio eval --journal /tmp/zdemo_nle.journal --strict --at 0.95 \
  --out "$OUT/video_nle/master.psd" \
  --out "$OUT/video_nle/master.fcpxml" \
  --out "$OUT/video_nle/master.otio" \
  --out "$OUT/video_nle/master.edl" \
  --out "$OUT/video_nle/master.srt" \
  --out "$OUT/video_nle/master.vtt" \
  --out "$OUT/audio/master_soundtrack.wav" \
  --out "$OUT/audio/master_soundtrack.flac" \
  examples/all-features-demo/master_studio.zs

rm -f /tmp/zdemo_2d.journal /tmp/zdemo_3d.journal /tmp/zdemo_bp.journal /tmp/zdemo_nle.journal

echo "=== [6/6] Done! Generated Comparison Tree under $OUT ==="
find "$OUT" -type f | sort
