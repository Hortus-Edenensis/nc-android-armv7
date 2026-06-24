#ifndef NC_READPASSPHRASE_H
#define NC_READPASSPHRASE_H

#include <stddef.h>

#define RPP_REQUIRE_TTY 0x01

char *readpassphrase(const char *prompt, char *buf, size_t bufsiz, int flags);

#endif /* NC_READPASSPHRASE_H */
