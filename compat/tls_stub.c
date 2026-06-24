#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include <tls.h>

struct tls {
	int unused;
};

struct tls_config {
	int unused;
};

static const char tls_stub_error[] = "TLS support not built in";

const char *
tls_default_ca_cert_file(void)
{
	return "/system/etc/security/cacerts";
}

struct tls_config *
tls_config_new(void)
{
	errno = ENOSYS;
	return NULL;
}

void
tls_config_free(struct tls_config *config)
{
	(void)config;
}

const char *
tls_config_error(struct tls_config *config)
{
	(void)config;
	return tls_stub_error;
}

int
tls_config_set_ca_file(struct tls_config *config, const char *path)
{
	(void)config;
	(void)path;
	errno = ENOSYS;
	return -1;
}

int
tls_config_set_cert_file(struct tls_config *config, const char *path)
{
	(void)config;
	(void)path;
	errno = ENOSYS;
	return -1;
}

int
tls_config_set_key_file(struct tls_config *config, const char *path)
{
	(void)config;
	(void)path;
	errno = ENOSYS;
	return -1;
}

int
tls_config_set_ocsp_staple_file(struct tls_config *config, const char *path)
{
	(void)config;
	(void)path;
	errno = ENOSYS;
	return -1;
}

int
tls_config_parse_protocols(uint32_t *protocols, const char *protostr)
{
	(void)protostr;
	if (protocols != NULL)
		*protocols = 0;
	return 0;
}

int
tls_config_set_protocols(struct tls_config *config, uint32_t protocols)
{
	(void)config;
	(void)protocols;
	return 0;
}

int
tls_config_set_ciphers(struct tls_config *config, const char *ciphers)
{
	(void)config;
	(void)ciphers;
	return 0;
}

int
tls_config_set_alpn(struct tls_config *config, const char *alpn)
{
	(void)config;
	(void)alpn;
	return 0;
}

void tls_config_insecure_noverifyname(struct tls_config *config) { (void)config; }
void tls_config_insecure_noverifycert(struct tls_config *config) { (void)config; }
void tls_config_ocsp_require_stapling(struct tls_config *config) { (void)config; }
void tls_config_verify_client_optional(struct tls_config *config) { (void)config; }

struct tls *tls_client(void) { errno = ENOSYS; return NULL; }
struct tls *tls_server(void) { errno = ENOSYS; return NULL; }
void tls_free(struct tls *ctx) { (void)ctx; }
int tls_configure(struct tls *ctx, struct tls_config *config) { (void)ctx; (void)config; errno = ENOSYS; return -1; }
const char *tls_error(struct tls *ctx) { (void)ctx; return tls_stub_error; }
int tls_connect_socket(struct tls *ctx, int s, const char *servername) { (void)ctx; (void)s; (void)servername; errno = ENOSYS; return -1; }
int tls_accept_socket(struct tls *ctx, struct tls **cctx, int s) { (void)ctx; (void)cctx; (void)s; errno = ENOSYS; return -1; }
int tls_handshake(struct tls *ctx) { (void)ctx; errno = ENOSYS; return -1; }
int tls_close(struct tls *ctx) { (void)ctx; return 0; }
ssize_t tls_write(struct tls *ctx, const void *buf, size_t buflen) { (void)ctx; (void)buf; (void)buflen; errno = ENOSYS; return -1; }
ssize_t tls_read(struct tls *ctx, void *buf, size_t buflen) { (void)ctx; (void)buf; (void)buflen; errno = ENOSYS; return -1; }

const char *tls_peer_cert_hash(struct tls *ctx) { (void)ctx; return NULL; }
const char *tls_peer_cert_chain_pem(struct tls *ctx, size_t *len) { (void)ctx; if (len != NULL) *len = 0; return NULL; }
int tls_peer_cert_provided(struct tls *ctx) { (void)ctx; return 0; }
int tls_peer_cert_contains_name(struct tls *ctx, const char *name) { (void)ctx; (void)name; return 0; }
const char *tls_conn_version(struct tls *ctx) { (void)ctx; return ""; }
const char *tls_conn_cipher(struct tls *ctx) { (void)ctx; return ""; }
const char *tls_peer_cert_subject(struct tls *ctx) { (void)ctx; return NULL; }
const char *tls_peer_cert_issuer(struct tls *ctx) { (void)ctx; return NULL; }
time_t tls_peer_cert_notbefore(struct tls *ctx) { (void)ctx; return -1; }
time_t tls_peer_cert_notafter(struct tls *ctx) { (void)ctx; return -1; }
const char *tls_peer_ocsp_url(struct tls *ctx) { (void)ctx; return NULL; }
int tls_peer_ocsp_response_status(struct tls *ctx) { (void)ctx; return -1; }
const char *tls_peer_ocsp_result(struct tls *ctx) { (void)ctx; return NULL; }
int tls_peer_ocsp_cert_status(struct tls *ctx) { (void)ctx; return -1; }
int tls_peer_ocsp_crl_reason(struct tls *ctx) { (void)ctx; return -1; }
time_t tls_peer_ocsp_this_update(struct tls *ctx) { (void)ctx; return -1; }
time_t tls_peer_ocsp_next_update(struct tls *ctx) { (void)ctx; return -1; }
time_t tls_peer_ocsp_revocation_time(struct tls *ctx) { (void)ctx; return -1; }
const char *tls_conn_alpn_selected(struct tls *ctx) { (void)ctx; return NULL; }
