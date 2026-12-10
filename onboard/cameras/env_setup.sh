#!/usr/bin/env bash
set -euo pipefail

LIVEKIT_TOKEN_URL="${LIVEKIT_TOKEN_URL:-http://192.168.0.2:7880/token}"

livekit_info="$(curl -fsS -X POST "$LIVEKIT_TOKEN_URL")"
export LIVEKIT_WS_URL="$(python3 -c 'import json,sys; print(json.load(sys.stdin)["server_url"])' <<<"$livekit_info")"
export LIVEKIT_AUTH_TOKEN="$(python3 -c 'import json,sys; print(json.load(sys.stdin)["participant_token"])' <<<"$livekit_info")"

cargo run
