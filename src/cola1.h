/*
 * The Chimera^W Copacabana Linux unified mimalloc configuration.
 * Originally made by Nina Kolesová (q66); received modifications
 * in late 2026 by Luiz Antônio Rangel (takusuman) for mimalloc 3.7.i0
 * Fixes for mimalloc v3 proposed by Daan Leijen (daanx).
 */

/*
 * These are defined per CMake at build time, but,
 * for the record, here it is:
 *
 * #define MI_SECURE BASIC
 */
#define MI_LIBC_MUSL 1
#define MI_NO_GETENV 1
#define MI_TLS_MODEL_FIXED          1
#define MI_PRIM_THREAD_POINTER()    ((void**)__pthread_self())
#define MI_TLS_MODEL_FIXED_DEFAULT  ((int)(offsetof(struct pthread, malloc_tls) / sizeof(void*)))
#define MI_TLS_MODEL_FIXED_CACHED   (MI_TLS_MODEL_FIXED_DEFAULT + 1)
#define MI_PRIM_THREAD_ID()         ((size_t)__pthread_self()->malloc_tls[2])
#define MI_PRIM_HAS_PROCESS_ATTACH  1       /* we call _mi_auto_process_init ourselves */
#define MI_MALLOC_OVERRIDE          1       /* provides malloc, free, ..., and __libc_malloc etc. */
#define MI_ENV_PREFIX               "MUSL"  /* read options as MUSL_MIMALLOC_<option> */

/*
 * this would be nice to have, but unfortunately it
 * makes some things a lot slower (e.g. sort(1) becomes
 * roughly 2.5x slower) so disable unless we figure out
 * some way to make it acceptable...
 */
#define MI_PADDING 0

#include <features.h>

#include "mimalloc.h"
#include "mimalloc/internal.h"

#define madvise __madvise
#define MADV_DONTNEED POSIX_MADV_DONTNEED

/* some verification whether we can make a valid build */
#include <stdatomic.h>

#if ATOMIC_LONG_LOCK_FREE != 2 || ATOMIC_CHAR_LOCK_FREE != 2
#error Words and bytes must always be lock-free in this context
#endif

/* arena purge timing stuff (may fix later), stats (can patch out) */
#if ATOMIC_LLONG_LOCK_FREE != 2
#error 64-bit atomics must be lock-free for now
#endif
