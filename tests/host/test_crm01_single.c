/* SPDX-License-Identifier: GPL-3.0-or-later
 * CRM-01: a live Prism5 is found; stale files, reused PIDs and other web pages are not. */
#include <arpa/inet.h>
#include <assert.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include "loader_internal.h"

static char g_dir[] = "/tmp/crm01XXXXXX";
static char g_file[64];

static void lock_file(const char *text) {
    FILE *f = fopen(g_file, "w");
    assert(f && fputs(text, f) >= 0 && fclose(f) == 0);
}

struct page { int fd; const char *a, *b; char req[256]; };
static void *serve(void *arg) {
    struct page *p = arg;
    const int c = accept(p->fd, NULL, NULL);
    assert(c >= 0 && recv(c, p->req, sizeof(p->req) - 1u, 0) > 0);
    assert(send(c, p->a, strlen(p->a), 0) > 0);
    nanosleep(&(struct timespec){0, 50000000L}, NULL);  /* the reply arrives in two pieces */
    assert(send(c, p->b, strlen(p->b), 0) > 0);
    close(c);
    return NULL;
}
static int32_t with_page(const char *a, const char *b) {
    struct page p = {socket(AF_INET, SOCK_STREAM, 0), a, b, {0}};
    struct sockaddr_in sa = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(0x7F000001u)};
    socklen_t n = sizeof(sa);
    pthread_t t;
    assert(!bind(p.fd, (struct sockaddr *)&sa, n) && !listen(p.fd, 1) && !getsockname(p.fd, (struct sockaddr *)&sa, &n));
    assert(!pthread_create(&t, NULL, serve, &p));
    const int32_t r = opti_handoff_find_live(g_dir, ntohs(sa.sin_port));
    pthread_join(t, NULL);
    close(p.fd);
    assert(!strncmp(p.req, "GET /api/status ", 16) && !strstr(p.req, "shutdown"));
    return r;
}

int main(void) {
    char text[64];
    assert(mkdtemp(g_dir));
    snprintf(g_file, sizeof(g_file), "%s/crimsonfx.pid", g_dir);
    assert(opti_handoff_find_live(g_dir, 0) == 0);                       /* first start */
    snprintf(text, sizeof(text), "%d 1\n", (int)getppid());              /* the PC build reports start time 1 */
    lock_file(text);
    assert(opti_handoff_find_live(g_dir, 0) == (int32_t)getppid());      /* alive */
    snprintf(text, sizeof(text), "%d 777\n", (int)getppid());
    lock_file(text);
    assert(opti_handoff_find_live(g_dir, 0) == 0);                       /* same PID, other process */
    snprintf(text, sizeof(text), "%d\n", (int)getppid());
    lock_file(text);
    assert(opti_handoff_find_live(g_dir, 0) == 0);                       /* no start time: not proof */
    lock_file("99999999 1\n");
    assert(opti_handoff_find_live(g_dir, 0) == 0);                       /* left behind by a panic */
    lock_file("garbage");
    assert(opti_handoff_find_live(g_dir, 0) == 0);
    remove(g_file);
    assert(with_page("HTTP/1.1 200 OK\r\n\r\n{\"config_generation\":9,", "\"lifecycle_state\":\"active\"}") == 1);
    assert(with_page("HTTP/1.1 200 OK\r\n\r\n{\"version\":\"other\",", "\"status\":\"active\"}") == 0);
    rmdir(g_dir);
    puts("PASS: test_crm01_single");
    return 0;
}
