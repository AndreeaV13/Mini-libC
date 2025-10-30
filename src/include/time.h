#ifndef MY_TIME_H
#define MY_TIME_H

struct timespec {
    long tv_sec;
    long tv_nsec;
};

#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};

int nanosleep(const struct timespec *req, struct timespec *rem);

#endif
