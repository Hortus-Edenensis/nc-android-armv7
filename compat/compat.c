#include "compat.h"

#undef strlcpy
#undef strtonum
#undef arc4random_uniform
#undef explicit_bzero
#undef b64_ntop
#undef socket
#undef accept4
#undef pledge
#undef unveil
#undef setrtable

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(__linux__)
#include <sys/syscall.h>
#endif

size_t
compat_strlcpy(char *dst, const char *src, size_t dsize)
{
	size_t srclen = strlen(src);
	size_t copylen;

	if (dsize != 0) {
		copylen = srclen >= dsize ? dsize - 1 : srclen;
		memcpy(dst, src, copylen);
		dst[copylen] = '\0';
	}
	return srclen;
}

long long
compat_strtonum(const char *numstr, long long minval, long long maxval,
    const char **errstrp)
{
	char *ep;
	long long val;
	const char *errstr = NULL;

	if (minval > maxval) {
		if (errstrp != NULL)
			*errstrp = "invalid";
		errno = EINVAL;
		return 0;
	}

	errno = 0;
	val = strtoll(numstr, &ep, 10);
	if (numstr == ep || *ep != '\0')
		errstr = "invalid";
	else if ((val == LLONG_MIN || val == LLONG_MAX) && errno == ERANGE)
		errstr = val == LLONG_MIN ? "too small" : "too large";
	else if (val < minval)
		errstr = "too small";
	else if (val > maxval)
		errstr = "too large";

	if (errstr != NULL)
		errno = EINVAL;
	if (errstrp != NULL)
		*errstrp = errstr;
	return errstr == NULL ? val : 0;
}

static uint32_t
compat_random32(void)
{
	uint32_t value;
	FILE *fp;

	fp = fopen("/dev/urandom", "rb");
	if (fp != NULL) {
		if (fread(&value, sizeof(value), 1, fp) == 1) {
			fclose(fp);
			return value;
		}
		fclose(fp);
	}

	srand((unsigned int)(time(NULL) ^ getpid()));
	return ((uint32_t)rand() << 16) ^ (uint32_t)rand();
}

uint32_t
compat_arc4random_uniform(uint32_t upper_bound)
{
	uint32_t min;
	uint32_t r;

	if (upper_bound < 2)
		return 0;

	min = (uint32_t)(-upper_bound) % upper_bound;
	do {
		r = compat_random32();
	} while (r < min);
	return r % upper_bound;
}

void
compat_explicit_bzero(void *p, size_t n)
{
	volatile unsigned char *vp = p;

	while (n-- != 0)
		*vp++ = 0;
}

int
compat_b64_ntop(unsigned char const *src, size_t srclength, char *target,
    size_t targsize)
{
	static const char table[] =
	    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	size_t i;
	size_t out = 0;
	unsigned int c0, c1, c2;

	for (i = 0; i < srclength; i += 3) {
		if (out + 4 >= targsize) {
			errno = EMSGSIZE;
			return -1;
		}
		c0 = src[i];
		c1 = i + 1 < srclength ? src[i + 1] : 0;
		c2 = i + 2 < srclength ? src[i + 2] : 0;

		target[out++] = table[c0 >> 2];
		target[out++] = table[((c0 & 0x03) << 4) | (c1 >> 4)];
		target[out++] = i + 1 < srclength ?
		    table[((c1 & 0x0f) << 2) | (c2 >> 6)] : '=';
		target[out++] = i + 2 < srclength ? table[c2 & 0x3f] : '=';
	}

	if (out >= targsize) {
		errno = EMSGSIZE;
		return -1;
	}
	target[out] = '\0';
	return (int)out;
}

int
res_9_b64_ntop(unsigned char const *src, size_t srclength, char *target,
    size_t targsize)
{
	return compat_b64_ntop(src, srclength, target, targsize);
}

int
__b64_ntop(unsigned char const *src, size_t srclength, char *target,
    size_t targsize)
{
	return compat_b64_ntop(src, srclength, target, targsize);
}

static int
set_fd_flags(int fd, int flags)
{
	int old;

	if ((flags & SOCK_NONBLOCK) != 0) {
		old = fcntl(fd, F_GETFL, 0);
		if (old == -1 || fcntl(fd, F_SETFL, old | O_NONBLOCK) == -1)
			return -1;
	}
#ifdef FD_CLOEXEC
	if ((flags & SOCK_CLOEXEC) != 0) {
		old = fcntl(fd, F_GETFD, 0);
		if (old == -1 || fcntl(fd, F_SETFD, old | FD_CLOEXEC) == -1)
			return -1;
	}
#endif
	return 0;
}

int
compat_socket(int domain, int type, int protocol)
{
	int flags = type & (SOCK_NONBLOCK | SOCK_CLOEXEC);
	int base_type = type & ~(SOCK_NONBLOCK | SOCK_CLOEXEC);
	int fd;

	fd = socket(domain, type, protocol);
	if (fd == -1 && flags != 0 &&
	    (errno == EINVAL || errno == EPROTONOSUPPORT ||
	    errno == EPROTOTYPE)) {
		fd = socket(domain, base_type, protocol);
		if (fd != -1 && set_fd_flags(fd, flags) == -1) {
			int save_errno = errno;
			close(fd);
			errno = save_errno;
			return -1;
		}
	}
	return fd;
}

int
compat_accept4(int sockfd, struct sockaddr *addr, socklen_t *addrlen, int flags)
{
	int fd;

#if defined(__linux__) && defined(SYS_accept4)
	fd = syscall(SYS_accept4, sockfd, addr, addrlen, flags);
	if (fd != -1 || errno != ENOSYS)
		return fd;
#endif

	fd = accept(sockfd, addr, addrlen);
	if (fd == -1)
		return -1;
	if (set_fd_flags(fd, flags) == -1) {
		int save_errno = errno;
		close(fd);
		errno = save_errno;
		return -1;
	}
	return fd;
}

int
compat_pledge(const char *promises, const char *execpromises)
{
	(void)promises;
	(void)execpromises;
	return 0;
}

int
compat_unveil(const char *path, const char *permissions)
{
	(void)path;
	(void)permissions;
	return 0;
}

int
compat_setrtable(int rtableid)
{
	(void)rtableid;
	errno = ENOSYS;
	return -1;
}
