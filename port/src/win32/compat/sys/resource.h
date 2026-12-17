/* RKO (11/12/26 19:12) — T10.2 (F10, ADR 009): sys/resource.h; solo RLIMIT_AS (test_gxfifo: sin memoria → abort), con un objeto job
 * (JOB_OBJECT_LIMIT_PROCESS_MEMORY: memoria comprometida, no espacio de direcciones; para «no cabe 1 GiB» da igual). plat_win32.c. */
#ifndef SCON4_WIN32_SYS_RESOURCE_H
#define SCON4_WIN32_SYS_RESOURCE_H
typedef unsigned long long rlim_t;
#define RLIM_INFINITY (~(rlim_t)0)
#define RLIMIT_AS 9
struct rlimit {
    rlim_t rlim_cur, rlim_max;
};
#ifdef __cplusplus
extern "C" {
#endif
int setrlimit(int recurso, const struct rlimit* rl);
int getrlimit(int recurso, struct rlimit* rl);
#ifdef __cplusplus
}
#endif
#endif
