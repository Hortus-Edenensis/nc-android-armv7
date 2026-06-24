#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
API="${ANDROID_API:-21}"
OUT="${OUT:-$ROOT/dist/nc-android-armv7}"

find_ndk() {
  if [[ -n "${ANDROID_NDK_HOME:-}" && -d "${ANDROID_NDK_HOME:-}" ]]; then
    printf '%s\n' "$ANDROID_NDK_HOME"
    return 0
  fi
  if [[ -n "${ANDROID_NDK_ROOT:-}" && -d "${ANDROID_NDK_ROOT:-}" ]]; then
    printf '%s\n' "$ANDROID_NDK_ROOT"
    return 0
  fi

  local candidates=(
    "${ANDROID_HOME:-}/ndk/27.3.13750724"
    "${ANDROID_SDK_ROOT:-}/ndk/27.3.13750724"
    "$HOME/Library/Android/sdk/ndk/27.3.13750724"
    "$HOME/Library/Android/sdk/ndk/android-ndk-r27d"
    "$HOME/Library/Android/sdk/ndk/android-ndk-r27c"
    "/usr/local/lib/android/sdk/ndk/27.3.13750724"
    "/usr/local/lib/android/sdk/ndk/android-ndk-r27d"
  )

  local ndk
  for ndk in "${candidates[@]}"; do
    if [[ -d "$ndk/toolchains/llvm/prebuilt" ]]; then
      printf '%s\n' "$ndk"
      return 0
    fi
  done
  return 1
}

host_tag() {
  case "$(uname -s)-$(uname -m)" in
    Linux-x86_64) printf '%s\n' linux-x86_64 ;;
    Darwin-arm64) printf '%s\n' darwin-arm64 ;;
    Darwin-x86_64) printf '%s\n' darwin-x86_64 ;;
    *) return 1 ;;
  esac
}

NDK="$(find_ndk)" || {
  echo "Android NDK r27d/r27c not found. Set ANDROID_NDK_HOME." >&2
  exit 1
}
HOST_TAG="${ANDROID_NDK_HOST_TAG:-$(host_tag)}"
TOOLCHAIN="$NDK/toolchains/llvm/prebuilt/$HOST_TAG"
CC_BIN="$TOOLCHAIN/bin/armv7a-linux-androideabi${API}-clang"

if [[ ! -x "$CC_BIN" ]]; then
  for HOST_TAG in linux-x86_64 darwin-arm64 darwin-x86_64; do
    TOOLCHAIN="$NDK/toolchains/llvm/prebuilt/$HOST_TAG"
    CC_BIN="$TOOLCHAIN/bin/armv7a-linux-androideabi${API}-clang"
    if [[ -x "$CC_BIN" ]]; then
      break
    fi
  done
fi

if [[ ! -x "$CC_BIN" ]]; then
  echo "Compiler not found: $CC_BIN" >&2
  exit 1
fi

mkdir -p "$ROOT/dist"
make -C "$ROOT" \
  BUILD_DIR="$ROOT/build/android-armv7" \
  PROG=nc \
  CC="$CC_BIN" \
  CFLAGS="-O2 -g -fPIE" \
  LDFLAGS="-pie -Wl,--build-id" \
  all

cp "$ROOT/build/android-armv7/nc" "$OUT"
chmod 0755 "$OUT"
file "$OUT"
