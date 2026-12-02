/*
 * Fil-C support (https://fil-c.org).
 *
 * Fil-C is a memory-safe implementation of C. Every pointer carries bounds
 * and every access is checked, so an out-of-bounds read or write panics the
 * process instead of corrupting memory. A window manager is a long-lived
 * process fed by untrusted peers (X clients, IPC sockets, rule/command
 * files), which makes it a good fit.
 *
 * Fil-C already checks each individual access. The helpers below add
 * *explicit* range checks at the places where a whole buffer crosses a trust
 * boundary (property data, socket buffers, copies into fixed-size fields), so
 * that a bad length fails fast at the boundary, before any partial write
 * happens, rather than in the middle of a copy loop.
 *
 * With any other compiler every helper collapses to the plain libc call (or
 * to nothing); the build is unchanged and there is no run-time cost.
 *
 *   make filc            build with the Fil-C compiler (FILC=filcc)
 *   -DBSPWM_NO_FILC      force-disable even when <stdfil.h> is available
 */

#ifndef BSPWM_FILC_H
#define BSPWM_FILC_H

#include <stddef.h>
#include <string.h>

#if !defined(BSPWM_NO_FILC) && defined(__has_include)
#  if __has_include(<stdfil.h>)
#    include <stdfil.h>
#    define BSPWM_FILC 1
#  endif
#endif

#ifdef BSPWM_FILC

/* Panics unless [p, p+n) is readable and writable. */
static inline void filc_check_rw(void *p, size_t n)
{
	if (n > 0)
		zcheck(p, n);
}

/* Panics unless [p, p+n) is readable. */
static inline void filc_check_ro(const void *p, size_t n)
{
	if (n > 0)
		zcheck_readonly((void *) p, n);
}

/* Run-time Fil-C version, for `bspwm -v`. */
static inline unsigned filc_version(void)
{
	return zversion();
}

#else /* !BSPWM_FILC */

static inline void filc_check_rw(void *p, size_t n)
{
	(void) p;
	(void) n;
}

static inline void filc_check_ro(const void *p, size_t n)
{
	(void) p;
	(void) n;
}

static inline unsigned filc_version(void)
{
	return 0;
}

#endif /* BSPWM_FILC */

/* Checked counterparts of memcpy/memmove: validate both ranges up front. */
static inline void *bspwm_memcpy(void *restrict dst, const void *restrict src, size_t n)
{
	filc_check_rw(dst, n);
	filc_check_ro(src, n);
	return memcpy(dst, src, n);
}

static inline void *bspwm_memmove(void *dst, const void *src, size_t n)
{
	filc_check_rw(dst, n);
	filc_check_ro(src, n);
	return memmove(dst, src, n);
}

#endif /* BSPWM_FILC_H */
