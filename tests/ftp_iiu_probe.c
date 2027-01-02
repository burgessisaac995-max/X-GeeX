
#include "../src/updater/transport.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int provider_self_test(void)
{
    const xgeex_transport_provider *provider = xgeex_ftp_iiu_provider();
    if (!provider || !provider->id || !provider->display_name ||
        !provider->list || !provider->download) {
        fprintf(stderr, "Provider registration is incomplete.\n");
        return 1;
    }
    printf("Provider ID: %s\n", provider->id);
    printf("Provider name: %s\n", provider->display_name);
    puts("Provider registration: PASS");
    return 0;
}

int main(int argc, char **argv)
{
    xgeex_ftp_iiu_config cfg;
    const xgeex_transport_provider *provider;
    char *listing = NULL;
    size_t listing_size = 0;
    int rc;

    if (argc == 2 && strcmp(argv[1], "--self-test") == 0)
        return provider_self_test();

    if (argc < 3) {
        fprintf(stderr, "Usage: %s HOST REMOTE_ROOT [RELATIVE_FILE_TO_DOWNLOAD]\n",
                argv[0]);
        fprintf(stderr, "       %s --self-test\n", argv[0]);
        return 2;
    }

    provider = xgeex_ftp_iiu_provider();
    if (!provider || !provider->list || !provider->download)
        return 3;

    memset(&cfg, 0, sizeof(cfg));
    cfg.host = argv[1];
    cfg.port = 21;
    cfg.username = "anonymous";
    cfg.password = "anonymous@";
    cfg.remote_root = argv[2];
    cfg.timeout_ms = 10000;

    printf("Provider: %s (%s)\n", provider->display_name, provider->id);
    rc = provider->list(&cfg, ".", &listing, &listing_size);
    if (rc != XGEE_TRANSPORT_OK) {
        fprintf(stderr, "LIST failed: %d\n", rc);
        return 1;
    }
    printf("LIST OK (%lu bytes):\n%s", (unsigned long)listing_size, listing);
    free(listing);

    if (argc >= 4) {
        rc = provider->download(&cfg, argv[3], "ftp-iiu-retr-test.bin",
                                1024UL * 1024UL);
        if (rc != XGEE_TRANSPORT_OK) {
            fprintf(stderr, "RETR failed: %d\n", rc);
            return 1;
        }
        puts("RETR OK: ftp-iiu-retr-test.bin");
    }
    return 0;
}
