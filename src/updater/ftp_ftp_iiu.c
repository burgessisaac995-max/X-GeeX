
/*
 * X-GeeX FTPiiU transport provider.
 * Native C, read-only FTP LIST/RETR, passive mode.
 * _WIN32 support exists only to permit a host-side protocol test on New_Dell.
 */
#include "transport.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
# include <winsock2.h>
# include <ws2tcpip.h>
# include <windows.h>
typedef SOCKET xg_socket;
# define XG_INVALID_SOCKET INVALID_SOCKET
# define xg_close_socket closesocket
#else
# include <sys/types.h>
# include <sys/socket.h>
# include <sys/time.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <unistd.h>
typedef int xg_socket;
# define XG_INVALID_SOCKET (-1)
# define xg_close_socket close
#endif

#define XG_LINE_MAX 1024
#define XG_REPLY_MAX 4096
#define XG_IO_BUFFER 4096
#define XG_DEFAULT_TIMEOUT 10000

typedef struct xg_session {
    xg_socket control;
    const xgeex_ftp_iiu_config *cfg;
    char reply[XG_REPLY_MAX];
} xg_session;

#ifdef _WIN32
static int xg_winsock_started;
static int xg_socket_startup(void)
{
    WSADATA data;
    if (xg_winsock_started) return 0;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return -1;
    xg_winsock_started = 1;
    return 0;
}
#else
static int xg_socket_startup(void) { return 0; }
#endif

static void xg_set_timeout(xg_socket s, unsigned int ms)
{
    if (!ms) ms = XG_DEFAULT_TIMEOUT;
#ifdef _WIN32
    {
        DWORD t = (DWORD)ms;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&t, sizeof(t));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, (const char *)&t, sizeof(t));
    }
#else
    {
        struct timeval tv;
        tv.tv_sec = (long)(ms / 1000);
        tv.tv_usec = (long)((ms % 1000) * 1000);
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
    }
#endif
}

static int xg_send_all(xg_socket s, const char *p, size_t len)
{
    size_t done = 0;
    while (done < len) {
#ifdef _WIN32
        int n = send(s, p + done, (int)(len - done), 0);
#else
        ssize_t n = send(s, p + done, len - done, 0);
#endif
        if (n <= 0) return -1;
        done += (size_t)n;
    }
    return 0;
}

static int xg_read_line(xg_socket s, char *out, size_t cap)
{
    size_t used = 0;
    char ch;
    while (used + 1 < cap) {
#ifdef _WIN32
        int n = recv(s, &ch, 1, 0);
#else
        ssize_t n = recv(s, &ch, 1, 0);
#endif
        if (n <= 0) return -1;
        if (ch == '\n') break;
        if (ch != '\r') out[used++] = ch;
    }
    out[used] = '\0';
    return (int)used;
}

static int xg_read_reply(xg_session *s)
{
    char line[XG_LINE_MAX];
    int n, code, multi;
    size_t used = 0;
    n = xg_read_line(s->control, line, sizeof(line));
    if (n < 3 || !isdigit((unsigned char)line[0]) ||
        !isdigit((unsigned char)line[1]) || !isdigit((unsigned char)line[2]))
        return -1;
    code = (line[0]-'0')*100 + (line[1]-'0')*10 + (line[2]-'0');
    multi = (n >= 4 && line[3] == '-');
    s->reply[0] = '\0';
    for (;;) {
        size_t len = strlen(line);
        if (used + len + 2 < sizeof(s->reply)) {
            memcpy(s->reply + used, line, len);
            used += len;
            s->reply[used++] = '\n';
            s->reply[used] = '\0';
        }
        if (!multi) break;
        n = xg_read_line(s->control, line, sizeof(line));
        if (n < 0) return -1;
        if (n >= 4 && isdigit((unsigned char)line[0]) &&
            isdigit((unsigned char)line[1]) && isdigit((unsigned char)line[2]) &&
            line[3] == ' ' &&
            (line[0]-'0')*100 + (line[1]-'0')*10 + (line[2]-'0') == code)
            break;
    }
    return code;
}

static int xg_command(xg_session *s, const char *cmd, int expect_a, int expect_b)
{
    char wire[XG_LINE_MAX];
    int code;
    if (!cmd || strchr(cmd, '\r') || strchr(cmd, '\n')) return -1;
    if (snprintf(wire, sizeof(wire), "%s\r\n", cmd) >= (int)sizeof(wire))
        return -1;
    if (xg_send_all(s->control, wire, strlen(wire)) != 0) return -1;
    code = xg_read_reply(s);
    if (code == expect_a || (expect_b && code == expect_b)) return code;
    return -1;
}

static xg_socket xg_connect_host(const char *host, unsigned short port,
                                unsigned int timeout_ms)
{
    struct hostent *he;
    struct sockaddr_in addr;
    xg_socket sock;
    if (!host || !*host || xg_socket_startup() != 0) return XG_INVALID_SOCKET;
    he = gethostbyname(host);
    if (!he || !he->h_addr_list || !he->h_addr_list[0]) return XG_INVALID_SOCKET;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    memcpy(&addr.sin_addr, he->h_addr_list[0], sizeof(addr.sin_addr));
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == XG_INVALID_SOCKET) return XG_INVALID_SOCKET;
    xg_set_timeout(sock, timeout_ms);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        xg_close_socket(sock);
        return XG_INVALID_SOCKET;
    }
    return sock;
}

static void xg_ftp_close(xg_session *s)
{
    if (s->control != XG_INVALID_SOCKET) {
        xg_send_all(s->control, "QUIT\r\n", 6);
        xg_close_socket(s->control);
        s->control = XG_INVALID_SOCKET;
    }
}

static int xg_ftp_open(xg_session *s, const xgeex_ftp_iiu_config *cfg)
{
    char cmd[XG_LINE_MAX];
    const char *user, *pass;
    int code;
    memset(s, 0, sizeof(*s));
    s->control = XG_INVALID_SOCKET;
    s->cfg = cfg;
    s->control = xg_connect_host(cfg->host, cfg->port ? cfg->port : 21,
                                 cfg->timeout_ms);
    if (s->control == XG_INVALID_SOCKET) return XGEE_TRANSPORT_E_NETWORK;
    if (xg_read_reply(s) != 220) return XGEE_TRANSPORT_E_PROTOCOL;
    user = (cfg->username && *cfg->username) ? cfg->username : "anonymous";
    pass = (cfg->password && *cfg->password) ? cfg->password : "anonymous@";
    if (snprintf(cmd, sizeof(cmd), "USER %s", user) >= (int)sizeof(cmd))
        return XGEE_TRANSPORT_E_ARGUMENT;
    code = xg_command(s, cmd, 230, 331);
    if (code == 331) {
        if (snprintf(cmd, sizeof(cmd), "PASS %s", pass) >= (int)sizeof(cmd))
            return XGEE_TRANSPORT_E_ARGUMENT;
        code = xg_command(s, cmd, 230, 0);
    }
    return code == 230 ? XGEE_TRANSPORT_OK : XGEE_TRANSPORT_E_AUTH;
}

static int xg_remote_path(const xgeex_ftp_iiu_config *cfg,
                          const char *relative, char *out, size_t cap)
{
    const char *root = (cfg->remote_root && *cfg->remote_root) ?
                       cfg->remote_root : "/";
    size_t i, root_len = strlen(root);
    if (!relative || !*relative || strchr(relative, '\r') || strchr(relative, '\n'))
        return -1;
    if (relative[0] == '/' || relative[0] == '\\') return -1;
    for (i = 0; relative[i]; ++i) {
        if (relative[i] == ':' || relative[i] == '\\') return -1;
        if (relative[i] == '.' && (i == 0 || relative[i-1] == '/') &&
            relative[i+1] == '.' &&
            (relative[i+2] == '/' || relative[i+2] == '\0')) return -1;
    }
    if (snprintf(out, cap, "%s%s%s", root,
                 root[root_len-1] == '/' ? "" : "/", relative) >= (int)cap)
        return -1;
    return 0;
}

static xg_socket xg_ftp_pasv(xg_session *s)
{
    char *left, *right, host[64];
    int a,b,c,d,p1,p2;
    unsigned short port;
    if (xg_command(s, "PASV", 227, 0) != 227) return XG_INVALID_SOCKET;
    left = strchr(s->reply, '(');
    right = left ? strchr(left, ')') : NULL;
    if (!left || !right ||
        sscanf(left + 1, "%d,%d,%d,%d,%d,%d", &a,&b,&c,&d,&p1,&p2) != 6)
        return XG_INVALID_SOCKET;
    if (a<0||a>255||b<0||b>255||c<0||c>255||d<0||d>255||
        p1<0||p1>255||p2<0||p2>255) return XG_INVALID_SOCKET;
    port = (unsigned short)(p1 * 256 + p2);
    if (a==0 && b==0 && c==0 && d==0)
        strncpy(host, s->cfg->host, sizeof(host)-1);
    else
        snprintf(host, sizeof(host), "%d.%d.%d.%d", a,b,c,d);
    host[sizeof(host)-1] = '\0';
    return xg_connect_host(host, port, s->cfg->timeout_ms);
}

static int xg_ftp_begin_transfer(xg_session *s, const char *cmd, xg_socket *data)
{
    int code;
    *data = xg_ftp_pasv(s);
    if (*data == XG_INVALID_SOCKET) return -1;
    code = xg_command(s, cmd, 150, 125);
    if (code < 0) {
        xg_close_socket(*data);
        *data = XG_INVALID_SOCKET;
        return -1;
    }
    return 0;
}

static int xg_ftp_end_transfer(xg_session *s)
{
    int code = xg_read_reply(s);
    return (code == 226 || code == 250) ? 0 : -1;
}

static int xg_ftp_binary(xg_session *s)
{
    return xg_command(s, "TYPE I", 200, 0) == 200 ? 0 : -1;
}

int xgeex_ftp_iiu_list(const xgeex_ftp_iiu_config *cfg,
                       const char *relative_path,
                       char **listing_out,
                       size_t *listing_size_out)
{
    xg_session s;
    char remote[XG_LINE_MAX], cmd[XG_LINE_MAX], chunk[XG_IO_BUFFER];
    char *buffer = NULL;
    size_t used = 0, cap = 4096;
    xg_socket data = XG_INVALID_SOCKET;
    int result;
    if (!cfg || !cfg->host || !listing_out) return XGEE_TRANSPORT_E_ARGUMENT;
    *listing_out = NULL;
    if (listing_size_out) *listing_size_out = 0;
    if (xg_remote_path(cfg, relative_path, remote, sizeof(remote)) != 0)
        return XGEE_TRANSPORT_E_ARGUMENT;
    result = xg_ftp_open(&s, cfg);
    if (result != XGEE_TRANSPORT_OK) { xg_ftp_close(&s); return result; }
    if (xg_ftp_binary(&s) != 0) { result = XGEE_TRANSPORT_E_PROTOCOL; goto done; }
    if (snprintf(cmd, sizeof(cmd), "LIST %s", remote) >= (int)sizeof(cmd)) {
        result = XGEE_TRANSPORT_E_ARGUMENT; goto done;
    }
    if (xg_ftp_begin_transfer(&s, cmd, &data) != 0) {
        result = XGEE_TRANSPORT_E_PROTOCOL; goto done;
    }
    buffer = (char *)malloc(cap);
    if (!buffer) { result = XGEE_TRANSPORT_E_IO; goto done; }
    for (;;) {
#ifdef _WIN32
        int n = recv(data, chunk, sizeof(chunk), 0);
#else
        ssize_t n = recv(data, chunk, sizeof(chunk), 0);
#endif
        if (n == 0) break;
        if (n < 0) { result = XGEE_TRANSPORT_E_NETWORK; goto done; }
        if (used + (size_t)n + 1 > cap) {
            size_t next = cap * 2;
            char *grown;
            while (next < used + (size_t)n + 1) next *= 2;
            grown = (char *)realloc(buffer, next);
            if (!grown) { result = XGEE_TRANSPORT_E_IO; goto done; }
            buffer = grown; cap = next;
        }
        memcpy(buffer + used, chunk, (size_t)n);
        used += (size_t)n;
    }
    xg_close_socket(data); data = XG_INVALID_SOCKET;
    if (xg_ftp_end_transfer(&s) != 0) {
        result = XGEE_TRANSPORT_E_PROTOCOL; goto done;
    }
    buffer[used] = '\0';
    *listing_out = buffer; buffer = NULL;
    if (listing_size_out) *listing_size_out = used;
    result = XGEE_TRANSPORT_OK;
done:
    if (data != XG_INVALID_SOCKET) xg_close_socket(data);
    if (buffer) free(buffer);
    xg_ftp_close(&s);
    return result;
}

int xgeex_ftp_iiu_download(const xgeex_ftp_iiu_config *cfg,
                           const char *relative_path,
                           const char *local_path,
                           unsigned long max_bytes)
{
    xg_session s;
    char remote[XG_LINE_MAX], cmd[XG_LINE_MAX], chunk[XG_IO_BUFFER];
    char *part;
    FILE *file = NULL;
    xg_socket data = XG_INVALID_SOCKET;
    unsigned long total = 0;
    int result;
    if (!cfg || !cfg->host || !local_path || !*local_path)
        return XGEE_TRANSPORT_E_ARGUMENT;
    if (xg_remote_path(cfg, relative_path, remote, sizeof(remote)) != 0)
        return XGEE_TRANSPORT_E_ARGUMENT;
    part = (char *)malloc(strlen(local_path) + 6);
    if (!part) return XGEE_TRANSPORT_E_IO;
    sprintf(part, "%s.part", local_path);
    result = xg_ftp_open(&s, cfg);
    if (result != XGEE_TRANSPORT_OK) { xg_ftp_close(&s); free(part); return result; }
    if (xg_ftp_binary(&s) != 0) { result = XGEE_TRANSPORT_E_PROTOCOL; goto done; }
    if (snprintf(cmd, sizeof(cmd), "RETR %s", remote) >= (int)sizeof(cmd)) {
        result = XGEE_TRANSPORT_E_ARGUMENT; goto done;
    }
    if (xg_ftp_begin_transfer(&s, cmd, &data) != 0) {
        result = XGEE_TRANSPORT_E_PROTOCOL; goto done;
    }
    file = fopen(part, "wb");
    if (!file) { result = XGEE_TRANSPORT_E_IO; goto done; }
    for (;;) {
#ifdef _WIN32
        int n = recv(data, chunk, sizeof(chunk), 0);
#else
        ssize_t n = recv(data, chunk, sizeof(chunk), 0);
#endif
        if (n == 0) break;
        if (n < 0) { result = XGEE_TRANSPORT_E_NETWORK; goto done; }
        total += (unsigned long)n;
        if (max_bytes && total > max_bytes) {
            result = XGEE_TRANSPORT_E_LIMIT; goto done;
        }
        if (fwrite(chunk, 1, (size_t)n, file) != (size_t)n) {
            result = XGEE_TRANSPORT_E_IO; goto done;
        }
    }
    if (fclose(file) != 0) { file = NULL; result = XGEE_TRANSPORT_E_IO; goto done; }
    file = NULL;
    xg_close_socket(data); data = XG_INVALID_SOCKET;
    if (xg_ftp_end_transfer(&s) != 0) {
        result = XGEE_TRANSPORT_E_PROTOCOL; goto done;
    }
    if (rename(part, local_path) != 0) {
        result = XGEE_TRANSPORT_E_IO; goto done;
    }
    result = XGEE_TRANSPORT_OK;
done:
    if (file) fclose(file);
    if (data != XG_INVALID_SOCKET) xg_close_socket(data);
    if (result != XGEE_TRANSPORT_OK) remove(part);
    xg_ftp_close(&s);
    free(part);
    return result;
}

const char *xgeex_ftp_iiu_name(void)
{
    return "FTPiiU update source";
}

static const xgeex_transport_provider xg_ftp_iiu_provider = {
    "ftp-iiu",
    "FTPiiU update source",
    xgeex_ftp_iiu_list,
    xgeex_ftp_iiu_download
};

const xgeex_transport_provider *xgeex_ftp_iiu_provider(void)
{
    return &xg_ftp_iiu_provider;
}
