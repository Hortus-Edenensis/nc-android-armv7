#ifndef NC_COMPAT_H
#define NC_COMPAT_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <sys/types.h>
#include <sys/socket.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t compat_strlcpy(char *dst, const char *src, size_t dsize);
long long compat_strtonum(const char *numstr, long long minval,
    long long maxval, const char **errstrp);
uint32_t compat_arc4random_uniform(uint32_t upper_bound);
void compat_explicit_bzero(void *p, size_t n);
int compat_b64_ntop(unsigned char const *src, size_t srclength,
    char *target, size_t targsize);
int compat_socket(int domain, int type, int protocol);
int compat_accept4(int sockfd, struct sockaddr *addr, socklen_t *addrlen,
    int flags);
int compat_pledge(const char *promises, const char *execpromises);
int compat_unveil(const char *path, const char *permissions);
int compat_setrtable(int rtableid);

#ifdef strlcpy
#undef strlcpy
#endif
#ifdef explicit_bzero
#undef explicit_bzero
#endif
#define strlcpy compat_strlcpy
#define strtonum compat_strtonum
#define arc4random_uniform compat_arc4random_uniform
#define explicit_bzero compat_explicit_bzero
#define b64_ntop compat_b64_ntop
#define socket compat_socket
#define accept4 compat_accept4
#define pledge compat_pledge
#define unveil compat_unveil
#define setrtable compat_setrtable

#ifndef SOCK_NONBLOCK
#include <fcntl.h>
#define SOCK_NONBLOCK O_NONBLOCK
#endif

#ifndef SOCK_CLOEXEC
#include <fcntl.h>
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#define SOCK_CLOEXEC O_CLOEXEC
#endif

#ifndef RT_TABLEID_MAX
#define RT_TABLEID_MAX 0
#endif

#ifndef SO_BINDANY
#define SO_BINDANY (-1)
#endif

#ifndef TCP_MD5SIG
#define TCP_MD5SIG (-1)
#endif

#ifndef IP_MINTTL
#define IP_MINTTL (-1)
#endif

#ifndef IPV6_MINHOPCOUNT
#define IPV6_MINHOPCOUNT (-1)
#endif

#ifndef IPTOS_DSCP_AF11
#define IPTOS_DSCP_AF11 0x28
#endif
#ifndef IPTOS_DSCP_AF12
#define IPTOS_DSCP_AF12 0x30
#endif
#ifndef IPTOS_DSCP_AF13
#define IPTOS_DSCP_AF13 0x38
#endif
#ifndef IPTOS_DSCP_AF21
#define IPTOS_DSCP_AF21 0x48
#endif
#ifndef IPTOS_DSCP_AF22
#define IPTOS_DSCP_AF22 0x50
#endif
#ifndef IPTOS_DSCP_AF23
#define IPTOS_DSCP_AF23 0x58
#endif
#ifndef IPTOS_DSCP_AF31
#define IPTOS_DSCP_AF31 0x68
#endif
#ifndef IPTOS_DSCP_AF32
#define IPTOS_DSCP_AF32 0x70
#endif
#ifndef IPTOS_DSCP_AF33
#define IPTOS_DSCP_AF33 0x78
#endif
#ifndef IPTOS_DSCP_AF41
#define IPTOS_DSCP_AF41 0x88
#endif
#ifndef IPTOS_DSCP_AF42
#define IPTOS_DSCP_AF42 0x90
#endif
#ifndef IPTOS_DSCP_AF43
#define IPTOS_DSCP_AF43 0x98
#endif
#ifndef IPTOS_DSCP_CS0
#define IPTOS_DSCP_CS0 0x00
#endif
#ifndef IPTOS_DSCP_CS1
#define IPTOS_DSCP_CS1 0x20
#endif
#ifndef IPTOS_DSCP_CS2
#define IPTOS_DSCP_CS2 0x40
#endif
#ifndef IPTOS_DSCP_CS3
#define IPTOS_DSCP_CS3 0x60
#endif
#ifndef IPTOS_DSCP_CS4
#define IPTOS_DSCP_CS4 0x80
#endif
#ifndef IPTOS_DSCP_CS5
#define IPTOS_DSCP_CS5 0xa0
#endif
#ifndef IPTOS_DSCP_CS6
#define IPTOS_DSCP_CS6 0xc0
#endif
#ifndef IPTOS_DSCP_CS7
#define IPTOS_DSCP_CS7 0xe0
#endif
#ifndef IPTOS_DSCP_EF
#define IPTOS_DSCP_EF 0xb8
#endif
#ifndef IPTOS_DSCP_VA
#define IPTOS_DSCP_VA 0xb0
#endif
#ifndef IPTOS_PREC_NETCONTROL
#define IPTOS_PREC_NETCONTROL 0xe0
#endif
#ifndef IPTOS_PREC_INTERNETCONTROL
#define IPTOS_PREC_INTERNETCONTROL 0xc0
#endif
#ifndef IPTOS_PREC_CRITIC_ECP
#define IPTOS_PREC_CRITIC_ECP 0xa0
#endif

#ifdef __cplusplus
}
#endif

#endif /* NC_COMPAT_H */
