# OpenBSD nc for Android armv7

Concurrent Android `armeabi-v7a` build of OpenBSD `nc`, extracted from
`openbsd/src` and packaged as a command-line ELF binary.

## Features

- Android armv7 target: `armv7a-linux-androideabi21`.
- OpenBSD `nc` source pinned to commit
  `2fd051cec50ede7791bff55dc2b486261340d384`.
- `nc -l -k` stream listeners handle clients concurrently with one child
  process per accepted connection.
- TLS is intentionally disabled in this v1 build; TLS flags fail with
  `TLS support not built in`.

## Build

Host build:

```sh
make
make test
```

Android armv7 build:

```sh
ANDROID_NDK_HOME=/path/to/android-ndk-r27d make android
```

The Android binary is written to `dist/nc-android-armv7`.

## Release

Push a `v*` tag or run the release workflow manually. The workflow downloads
Android NDK r27d, verifies the official SHA1 checksum, builds the armv7 binary,
and publishes these GitHub Release assets:

- `nc-android-armv7`
- `nc-android-armv7.tar.gz`
- `SHA256SUMS`
