#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-build/nc}"
TMP="$(mktemp -d)"
PIDS=()

cleanup() {
  local pid
  for pid in "${PIDS[@]:-}"; do
    kill "$pid" >/dev/null 2>&1 || true
  done
  rm -rf "$TMP"
}
trap cleanup EXIT

pick_port() {
  python3 - <<'PY'
import socket
s = socket.socket()
s.bind(("127.0.0.1", 0))
print(s.getsockname()[1])
s.close()
PY
}

assert_contains() {
  local needle="$1"
  local file="$2"
  if ! grep -Fq "$needle" "$file"; then
    echo "expected '$needle' in $file" >&2
    echo "--- $file ---" >&2
    cat "$file" >&2 || true
    exit 1
  fi
}

"$BIN" -h >"$TMP/help.out" 2>&1 || true
assert_contains "usage:" "$TMP/help.out"

if "$BIN" -c example.com 443 >"$TMP/tls.out" 2>&1; then
  echo "-c unexpectedly succeeded" >&2
  exit 1
fi
assert_contains "TLS support not built in" "$TMP/tls.out"

PORT="$(pick_port)"
(printf 'server-to-client\n' | "$BIN" -l 127.0.0.1 "$PORT" >"$TMP/tcp-server.out") &
TCP_SERVER_PID="$!"
PIDS+=("$TCP_SERVER_PID")
sleep 0.3
printf 'client-to-server\n' | "$BIN" -N -w 2 127.0.0.1 "$PORT" >"$TMP/tcp-client.out"
wait "$TCP_SERVER_PID"
assert_contains "server-to-client" "$TMP/tcp-client.out"
assert_contains "client-to-server" "$TMP/tcp-server.out"

PORT="$(pick_port)"
("$BIN" -u -l 127.0.0.1 "$PORT" >"$TMP/udp-server.out" & echo $! >"$TMP/udp.pid")
PIDS+=("$(cat "$TMP/udp.pid")")
sleep 0.3
printf 'udp-client\n' | "$BIN" -u -w 1 127.0.0.1 "$PORT" >"$TMP/udp-client.out" || true
sleep 0.3
assert_contains "udp-client" "$TMP/udp-server.out"

PORT="$(pick_port)"
"$BIN" -d -l -k 127.0.0.1 "$PORT" >"$TMP/concurrent-server.out" &
SERVER_PID="$!"
PIDS+=("$SERVER_PID")
sleep 0.3
(printf 'concurrent-one\n' | "$BIN" -N -w 2 127.0.0.1 "$PORT" >/dev/null) &
C1="$!"
(printf 'concurrent-two\n' | "$BIN" -N -w 2 127.0.0.1 "$PORT" >/dev/null) &
C2="$!"
wait "$C1"
wait "$C2"
sleep 0.5
kill "$SERVER_PID" >/dev/null 2>&1 || true
wait "$SERVER_PID" 2>/dev/null || true
assert_contains "concurrent-one" "$TMP/concurrent-server.out"
assert_contains "concurrent-two" "$TMP/concurrent-server.out"

echo "smoke tests passed"
