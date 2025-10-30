// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */
	mode_t mod = 0;

	if ((flags & O_CREAT) != 0) {
		va_list ap;
		va_start(ap, flags);
		mod = va_arg(ap, mode_t);
		va_end(ap);
	}

	long ret = syscall(__NR_open, filename, flags, mod);

    if (ret < 0) {
		errno = -ret;
        return -1;
	}

    return ret;
}
