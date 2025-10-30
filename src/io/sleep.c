#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include <time.h>

unsigned int sleep(unsigned int sec) {
    struct timespec req, rem;
    req.tv_sec = sec;
    req.tv_nsec = 0;

    while (nanosleep(&req, &rem) == -1) {
        req = rem;
    }

    return 0;
}
