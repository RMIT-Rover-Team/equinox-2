#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

sudo apt-get update
sudo apt-get install -y curl ca-certificates python3 python3-venv openssl

if ! command -v livekit-server >/dev/null 2>&1; then
  echo "==> Installing LiveKit Server"
  curl -fsSL https://get.livekit.io | bash
fi

if ! command -v livekit-server >/dev/null 2>&1; then
  echo "livekit-server was installed but is not available in PATH." >&2
  exit 1
fi

if ! command -v uv >/dev/null 2>&1; then
  curl -LsSf https://astral.sh/uv/install.sh | sh
  export PATH="$HOME/.local/bin:$PATH"
fi

cd "$repo_root/basestation/backend"
uv python install 3.12
uv sync --locked

if ! command -v bun >/dev/null 2>&1; then
  curl -fsSL https://bun.sh/install | bash
  export BUN_INSTALL="$HOME/.bun"
  export PATH="$BUN_INSTALL/bin:$PATH"
fi

cd "$repo_root/basestation/cameras-mvp"
bun install --frozen-lockfile

livekit_env="$repo_root/basestation/.env.livekit"
livekit_config="$repo_root/basestation/livekit.yaml"

if [[ ! -f "$livekit_env" ]]; then
  umask 077
  livekit_api_key="dev_$(openssl rand -hex 8)"
  livekit_api_secret="$(openssl rand -hex 32)"

  cat > "$livekit_env" <<EOF
LIVEKIT_API_KEY=$livekit_api_key
LIVEKIT_API_SECRET=$livekit_api_secret
EOF

  cat > "$livekit_config" <<EOF
port: 7880
rtc:
  tcp_port: 7881
  port_range_start: 50000
  port_range_end: 50100
keys:
  $livekit_api_key: $livekit_api_secret
EOF

  chmod 600 "$livekit_env" "$livekit_config"
else
  echo "Using existing LiveKit credentials: $livekit_env"
  source "$livekit_env"
fi

if [[ ! -f "$livekit_config" ]]; then
  cat > "$livekit_config" <<EOF
port: 7880
rtc:
  tcp_port: 7881
  port_range_start: 50000
  port_range_end: 50100
keys:
  $LIVEKIT_API_KEY: $LIVEKIT_API_SECRET
EOF
  chmod 600 "$livekit_config"
fi

echo "Basestation development setup complete."
echo "LiveKit environment: $livekit_env"
echo "LiveKit server config: $livekit_config"
