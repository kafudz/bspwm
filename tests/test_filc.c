/* Checked memcpy/memmove wrappers behave like libc (and compile away without
 * Fil-C). Under Fil-C an out-of-range call panics instead; that path is
 * exercised by running the whole suite with `make filc`. */
#include <stdio.h>
#include <string.h>
#include "../src/filc.h"

static int failures;
#define CHECK(c) do { if (!(c)) { printf("FAIL: %s (line %d)\n", #c, __LINE__); failures++; } else { printf("PASS: %s\n", #c); } } while (0)

int main(void)
{
	char dst[8] = "XXXXXXX";
	const char src[] = "abc";

	CHECK(bspwm_memcpy(dst, src, sizeof(src)) == dst);
	CHECK(strcmp(dst, "abc") == 0);

	/* Zero-length copies with NULL are allowed and must not trip a check. */
	CHECK(bspwm_memcpy(dst, NULL, 0) == dst);
	CHECK(strcmp(dst, "abc") == 0);

	/* Overlapping move. */
	char buf[] = "123456";
	bspwm_memmove(buf + 1, buf, 5);
	CHECK(strcmp(buf, "112345") == 0);

	/* Explicit range checks accept in-bounds ranges. */
	filc_check_rw(dst, sizeof(dst));
	filc_check_ro(src, sizeof(src));
	filc_check_rw(NULL, 0);
	CHECK(1);

#ifdef BSPWM_FILC
	CHECK(filc_version() != 0);
#else
	CHECK(filc_version() == 0);
#endif
	return failures ? 1 : 0;
}
