#!/usr/bin/env bash
set -euo pipefail

URL="https://dl.google.com/android/repository/android-ndk-r27d-linux.zip"
SHA1="22105e410cf29afcf163760cc95522b9fb981121"
ROOT="${RUNNER_TEMP:-/tmp}/android-ndk-r27d"
ZIP="${RUNNER_TEMP:-/tmp}/android-ndk-r27d-linux.zip"

if [[ ! -f "$ZIP" ]]; then
  curl -fL "$URL" -o "$ZIP"
fi

printf '%s  %s\n' "$SHA1" "$ZIP" | sha1sum -c -

if [[ ! -d "$ROOT/android-ndk-r27d" ]]; then
  rm -rf "$ROOT"
  mkdir -p "$ROOT"
  unzip -q "$ZIP" -d "$ROOT"
fi

NDK_HOME="$ROOT/android-ndk-r27d"
if [[ ! -x "$NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/armv7a-linux-androideabi21-clang" ]]; then
  echo "Installed NDK is missing the armv7 API 21 compiler" >&2
  exit 1
fi

echo "ANDROID_NDK_HOME=$NDK_HOME" >> "${GITHUB_ENV:-/dev/null}"
printf '%s\n' "$NDK_HOME"
