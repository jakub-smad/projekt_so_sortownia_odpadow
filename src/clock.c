#define _POSIX_C_SOURCE 200809L

#include "clock.h"

#include <errno.h>
#include <stdio.h>
#include <time.h>

enum {
    REAL_SECONDS_PER_SIMULATION_MINUTE = 1
};

int simulation_clock_start(SimulationClock *clock, unsigned int start_hour,
                           unsigned int end_hour)
{
    if (clock_gettime(CLOCK_MONOTONIC, &clock->started_at) == -1) {
        perror("clock_gettime");
        return -1;
    }

    clock->work_duration_minutes =
        (uint64_t)(end_hour - start_hour) * 60;
    return 0;
}

int simulation_clock_elapsed_minutes(const SimulationClock *clock,
                                    uint64_t *elapsed_minutes)
{
    struct timespec now;
    time_t elapsed_seconds;
    long elapsed_nanoseconds;

    if (clock_gettime(CLOCK_MONOTONIC, &now) == -1) {
        perror("clock_gettime");
        return -1;
    }

    elapsed_seconds = now.tv_sec - clock->started_at.tv_sec;
    elapsed_nanoseconds = now.tv_nsec - clock->started_at.tv_nsec;
    if (elapsed_nanoseconds < 0) {
        --elapsed_seconds;
        elapsed_nanoseconds += 1000000000L;
    }

    if (elapsed_seconds < 0) {
        errno = EINVAL;
        perror("simulation clock elapsed time");
        return -1;
    }

    *elapsed_minutes = (uint64_t)elapsed_seconds
        / REAL_SECONDS_PER_SIMULATION_MINUTE;
    if (*elapsed_minutes > clock->work_duration_minutes) {
        *elapsed_minutes = clock->work_duration_minutes;
    }

    return 0;
}
