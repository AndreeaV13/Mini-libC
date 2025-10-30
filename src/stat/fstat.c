// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	/* TODO: Implement fstat(). */
	int p = syscall(__NR_fstat, fd, st);
	if (p < 0) {
		errno = -p;
		return -1;
	}
	return p;
}
