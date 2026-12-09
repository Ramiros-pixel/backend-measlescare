#!/usr/bin/env bash
set -euo pipefail

# Publikasikan hanya mount /api; backend tetap listen di loopback host pada port 8000.
HTTPS_PORT="${TAILSCALE_FUNNEL_HTTPS_PORT:-443}"
API_PATH="${TAILSCALE_FUNNEL_PATH:-/api}"
BACKEND_URL="${BACKEND_URL:-http://127.0.0.1:8000}"

usage() {
  cat <<'EOF'
Pemakaian: ./scripts/tailscale-funnel.sh {enable|status|disable}

Env opsional:
  BACKEND_URL                    default: http://127.0.0.1:8000
  TAILSCALE_FUNNEL_HTTPS_PORT    default: 443 (port Funnel yang didukung)
  TAILSCALE_FUNNEL_PATH          default: /api
EOF
}

command -v tailscale >/dev/null || { echo "tailscale CLI tidak ditemukan." >&2; exit 1; }

case "${1:-}" in
  enable)
    command -v curl >/dev/null || { echo "curl diperlukan untuk memeriksa backend." >&2; exit 1; }
    if ! curl --fail --silent --show-error "${BACKEND_URL%/}/" >/dev/null; then
      echo "Backend tidak merespons di ${BACKEND_URL}; jalankan backend lebih dulu." >&2
      exit 1
    fi
    tailscale funnel --bg --https="${HTTPS_PORT}" --set-path="${API_PATH}" "${BACKEND_URL}"
    ;;
  status)
    tailscale funnel status
    ;;
  disable)
    tailscale funnel --https="${HTTPS_PORT}" --set-path="${API_PATH}" off
    ;;
  *)
    usage >&2
    exit 2
    ;;
esac
