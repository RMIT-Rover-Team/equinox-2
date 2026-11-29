#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

[[ "$(uname -s)" == "Linux" ]] || { echo "This script requires Linux with apt." >&2; exit 1; }
command -v apt-get >/dev/null 2>&1 || { echo "apt-get was not found; this script requires Debian/Ubuntu-based Linux." >&2; exit 1; }

sudo apt-get update
sudo apt-get install -y \
  build-essential curl ca-certificates pkg-config clang \
  rustc cargo \
  libglib2.0-dev \
  libgstreamer1.0-dev libgstreamer-plugins-base1.0-dev \
  libgstreamer-plugins-bad1.0-dev libnice-dev \
  gstreamer1.0-tools gstreamer1.0-libcamera \
  gstreamer1.0-plugins-base gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad gstreamer1.0-nice

if apt-cache show libcamera-dev >/dev/null 2>&1; then
  sudo apt-get install -y libcamera-dev
fi

cd "$repo_root/onboard/cameras"
cargo fetch --locked

echo "Onboard development setup complete."
