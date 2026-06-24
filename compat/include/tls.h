#ifndef NC_TLS_STUB_H
#define NC_TLS_STUB_H

#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define TLS_WANT_POLLIN (-2)
#define TLS_WANT_POLLOUT (-3)
#define TLS_OCSP_RESPONSE_SUCCESSFUL 0

struct tls;
struct tls_config;

const char *tls_default_ca_cert_file(void);
struct tls_config *tls_config_new(void);
void tls_config_free(struct tls_config *config);
const char *tls_config_error(struct tls_config *config);
int tls_config_set_ca_file(struct tls_config *config, const char *path);
int tls_config_set_cert_file(struct tls_config *config, const char *path);
int tls_config_set_key_file(struct tls_config *config, const char *path);
int tls_config_set_ocsp_staple_file(struct tls_config *config,
    const char *path);
int tls_config_parse_protocols(uint32_t *protocols, const char *protostr);
int tls_config_set_protocols(struct tls_config *config, uint32_t protocols);
int tls_config_set_ciphers(struct tls_config *config, const char *ciphers);
int tls_config_set_alpn(struct tls_config *config, const char *alpn);
void tls_config_insecure_noverifyname(struct tls_config *config);
void tls_config_insecure_noverifycert(struct tls_config *config);
void tls_config_ocsp_require_stapling(struct tls_config *config);
void tls_config_verify_client_optional(struct tls_config *config);

struct tls *tls_client(void);
struct tls *tls_server(void);
void tls_free(struct tls *ctx);
int tls_configure(struct tls *ctx, struct tls_config *config);
const char *tls_error(struct tls *ctx);
int tls_connect_socket(struct tls *ctx, int s, const char *servername);
int tls_accept_socket(struct tls *ctx, struct tls **cctx, int s);
int tls_handshake(struct tls *ctx);
int tls_close(struct tls *ctx);
ssize_t tls_write(struct tls *ctx, const void *buf, size_t buflen);
ssize_t tls_read(struct tls *ctx, void *buf, size_t buflen);

const char *tls_peer_cert_hash(struct tls *ctx);
const char *tls_peer_cert_chain_pem(struct tls *ctx, size_t *len);
int tls_peer_cert_provided(struct tls *ctx);
int tls_peer_cert_contains_name(struct tls *ctx, const char *name);
const char *tls_conn_version(struct tls *ctx);
const char *tls_conn_cipher(struct tls *ctx);
const char *tls_peer_cert_subject(struct tls *ctx);
const char *tls_peer_cert_issuer(struct tls *ctx);
time_t tls_peer_cert_notbefore(struct tls *ctx);
time_t tls_peer_cert_notafter(struct tls *ctx);
const char *tls_peer_ocsp_url(struct tls *ctx);
int tls_peer_ocsp_response_status(struct tls *ctx);
const char *tls_peer_ocsp_result(struct tls *ctx);
int tls_peer_ocsp_cert_status(struct tls *ctx);
int tls_peer_ocsp_crl_reason(struct tls *ctx);
time_t tls_peer_ocsp_this_update(struct tls *ctx);
time_t tls_peer_ocsp_next_update(struct tls *ctx);
time_t tls_peer_ocsp_revocation_time(struct tls *ctx);
const char *tls_conn_alpn_selected(struct tls *ctx);

#endif /* NC_TLS_STUB_H */
