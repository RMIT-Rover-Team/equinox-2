#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
livekit_env="$repo_root/basestation/.env.livekit"

if [[ ! -f "$livekit_env" ]]; then
  echo "LiveKit credentials not found at $livekit_env" >&2
  echo "Run scripts/install-basestation.sh first." >&2
  exit 1
fi

source "$livekit_env"
cd "$repo_root/basestation/backend"
uv run --locked eq2-basestation
