/*
 * The Chimera^W Copacabana Linux unified mimalloc configuration.
 * Originally made by Nina Kolesová (q66); received modifications
 * in late 2026 by Luiz Antônio Rangel (takusuman) for mimalloc 3.7.0
 */

/*
 * reduce virt memory usage
 * taks note: I'm not sure if this is still needed on
 * mimalloc >= 3, since versions from the 2.x series
 * were known for consuming more memory than they should.
 * For now, I'll keep these, since Copacabana 0.5 is still
 * a developer release in any case.
 */
#ifdef MI_DEFAULT_ARENA_RESERVE
#undef MI_DEFAULT_ARENA_RESERVE
#define MI_DEFAULT_ARENA_RESERVE 64L*1024L
#endif

/*
 * These are defined per CMake at build time, but,
 * for the record, here it is:
 *
 * #define MI_LIBC_MUSL ON
 * #define MI_SECURE BASIC
 */
#define MI_PRIM_HAS_PROCESS_ATTACH 1
#define MI_NO_GETENV 1

/*
 * this would be nice to have, but unfortunately it
 * makes some things a lot slower (e.g. sort(1) becomes
 * roughly 2.5x slower) so disable unless we figure out
 * some way to make it acceptable...
 */
#define MI_PADDING 0

/* use smaller segments to accommodate smaller arenas */
#define MI_SEGMENT_SHIFT (7 + MI_SEGMENT_SLICE_SHIFT)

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
