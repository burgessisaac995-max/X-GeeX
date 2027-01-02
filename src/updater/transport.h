
#ifndef XGEEX_TRANSPORT_H
#define XGEEX_TRANSPORT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define XGEE_TRANSPORT_OK             0
#define XGEE_TRANSPORT_E_ARGUMENT    -1
#define XGEE_TRANSPORT_E_NETWORK     -2
#define XGEE_TRANSPORT_E_PROTOCOL    -3
#define XGEE_TRANSPORT_E_AUTH        -4
#define XGEE_TRANSPORT_E_IO          -5
#define XGEE_TRANSPORT_E_LIMIT       -6

typedef struct xgeex_ftp_iiu_config {
    const char *host;
    unsigned short port;
    const char *username;
    const char *password;
    const char *remote_root;
    unsigned int timeout_ms;
} xgeex_ftp_iiu_config;

typedef struct xgeex_transport_provider {
    const char *id;
    const char *display_name;
    int (*list)(const xgeex_ftp_iiu_config *, const char *, char **, size_t *);
    int (*download)(const xgeex_ftp_iiu_config *, const char *,
                    const char *, unsigned long);
} xgeex_transport_provider;

int xgeex_ftp_iiu_list(const xgeex_ftp_iiu_config *cfg,
                       const char *relative_path,
                       char **listing_out,
                       size_t *listing_size_out);

int xgeex_ftp_iiu_download(const xgeex_ftp_iiu_config *cfg,
                           const char *relative_path,
                           const char *local_path,
                           unsigned long max_bytes);

const xgeex_transport_provider *xgeex_ftp_iiu_provider(void);
const char *xgeex_ftp_iiu_name(void);

#ifdef __cplusplus
}
#endif
#endif
