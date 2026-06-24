# Upstream Source

This repository vendors only OpenBSD `usr.bin/nc` from:

- Repository: <https://github.com/openbsd/src.git>
- Commit: `2fd051cec50ede7791bff55dc2b486261340d384`
- Upstream path: `usr.bin/nc`

Vendored files:

- `src/netcat.c`
- `src/socks.c`
- `src/atomicio.c`
- `src/atomicio.h`
- `src/nc.1`

The original BSD license notices remain in each vendored source file.
Local changes are limited to Android/Linux portability, no-TLS builds, and
fork-per-connection handling for `nc -l -k` stream listeners.
