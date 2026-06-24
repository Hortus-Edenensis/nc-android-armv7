#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION="${VERSION:-${GITHUB_REF_NAME:-local}}"
PKG_ROOT="$ROOT/build/package/nc-android-armv7"

"$ROOT/scripts/build_android_armv7.sh"

rm -rf "$PKG_ROOT"
mkdir -p "$PKG_ROOT"
cp "$ROOT/dist/nc-android-armv7" "$PKG_ROOT/nc"
cp "$ROOT/README.md" "$PKG_ROOT/README.md"
cp "$ROOT/UPSTREAM.md" "$PKG_ROOT/UPSTREAM.md"

cat > "$PKG_ROOT/BUILDINFO" <<EOF
name=nc-android-armv7
version=$VERSION
upstream=openbsd/src usr.bin/nc
upstream_commit=2fd051cec50ede7791bff55dc2b486261340d384
target=armv7a-linux-androideabi21
tls=disabled
concurrency=fork-per-connection for -l -k stream listeners
EOF

tar -C "$ROOT/build/package" -czf "$ROOT/dist/nc-android-armv7.tar.gz" nc-android-armv7
(
  cd "$ROOT/dist"
  if command -v sha256sum >/dev/null 2>&1; then
    sha256sum nc-android-armv7 nc-android-armv7.tar.gz > SHA256SUMS
  else
    shasum -a 256 nc-android-armv7 nc-android-armv7.tar.gz > SHA256SUMS
  fi
)

cat "$ROOT/dist/SHA256SUMS"
