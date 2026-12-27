#!/bin/sh
set -eu
script_dir="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
repo_root="$(CDPATH= cd -- "$script_dir/.." && pwd)"
cd "$repo_root"

# Blood's external `ui` package compiles with `-I/usr/local/include` and
# `-L/usr/local/lib -Wl,-rpath,/usr/local/lib` on Linux and enforces that
# external-package headers live inside the package or a system prefix.
if [ ! -f /usr/local/include/webgpu/webgpu.h ] || [ ! -f /usr/local/include/webgpu/wgpu.h ] || [ ! -f /usr/local/lib/libwgpu_native.so ]; then
  stage="$repo_root/target/wgpu-native"
  if [ ! -f "$stage/include/webgpu/webgpu.h" ] || [ ! -f "$stage/lib/libwgpu_native.so" ]; then
    arch="$(uname -m)"
    case "$arch" in
      x86_64) asset="wgpu-linux-x86_64-release.zip" ;;
      aarch64) asset="wgpu-linux-aarch64-release.zip" ;;
      *) echo "Unsupported Linux arch for prebuilt wgpu-native: $arch" >&2; exit 1 ;;
    esac
    url="https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/$asset"
    echo "Downloading wgpu-native v29.0.1.1 ($asset) into $stage..."
    mkdir -p "$stage"
    tmp_zip="$(mktemp /tmp/wgpu-native-XXXXXX.zip)"
    trap 'rm -f "$tmp_zip"' EXIT
    curl -fsSL -L "$url" -o "$tmp_zip"
    unzip -qo "$tmp_zip" -d "$stage"
  fi
  echo "wgpu-native v29.0.1.1 is staged at: $stage"
  echo "Install it into /usr/local (required by Blood's external ui package on Linux):"
  echo "  sudo install -d /usr/local/include/webgpu /usr/local/lib && \\"
  echo "  sudo cp \"$stage\"/include/webgpu/*.h /usr/local/include/webgpu/ && \\"
  echo "  sudo cp \"$stage\"/lib/libwgpu_native.* /usr/local/lib/ && \\"
  echo "  sudo ldconfig"
  echo "Then re-run: ./scripts/build-ui-linux.sh"
  exit 1
fi

blood build apps/zstudio-ui -o "$repo_root/target/zstudio-ui"
echo "Built $repo_root/target/zstudio-ui with native Linux wgpu-native v29 Vulkan renderer."
