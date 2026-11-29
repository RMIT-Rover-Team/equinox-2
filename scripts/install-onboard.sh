#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

[[ "$(uname -s)" == "Linux" ]] || { echo "This script requires Linux with apt." >&2; exit 1; }
command -v apt-get >/dev/null 2>&1 || { echo "apt-get was not found; this script requires Debian/Ubuntu-based Linux." >&2; exit 1; }

sudo apt-get update
sudo apt-get install -y \
  build-essential curl ca-certificates pkg-config clang git libssl-dev \
  libglib2.0-dev \
  libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
  libgstreamer-plugins-bad1.0-dev libnice-dev \
  gstreamer1.0-tools gstreamer1.0-libcamera \
  gstreamer1.0-plugins-base gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad gstreamer1.0-nice

if ! command -v rustup >/dev/null 2>&1; then
  echo "==> Installing Rust via rustup"
  curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y --profile minimal
  export PATH="$HOME/.cargo/bin:$PATH"
fi

rustup toolchain install stable --profile minimal

if apt-cache show libcamera-dev >/dev/null 2>&1; then
  sudo apt-get install -y libcamera-dev
fi

cd "$repo_root/onboard/cameras"
rustup override set stable
cargo fetch --locked

plugin_dir="${XDG_DATA_HOME:-$HOME/.local/share}/gstreamer-1.0/plugins"
build_dir="$(mktemp -d)"
echo "==> Building GStreamer LiveKit plugin"
git clone --depth 1 https://github.com/gstreamer/gst-plugins-rs.git "$build_dir/gst-plugins-rs"
cd "$build_dir/gst-plugins-rs"
cargo build --release -p gst-plugin-webrtc --no-default-features --features livekit
mkdir -p "$plugin_dir"
install -m 755 target/release/libgstrswebrtc.so "$plugin_dir/"
rm -rf "$build_dir"

if ! gst-inspect-1.0 livekitwebrtcsink >/dev/null 2>&1; then
  echo "LiveKit GStreamer plugin was installed but gst-inspect-1.0 cannot find it." >&2
  echo "Restart the terminal and verify: gst-inspect-1.0 livekitwebrtcsink" >&2
  exit 1
fi

echo "Onboard development setup complete."
