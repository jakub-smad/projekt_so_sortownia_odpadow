#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#include <time.h>

typedef struct {
    struct timespec started_at;
    uint64_t work_duration_minutes;
} SimulationClock;

int simulation_clock_start(SimulationClock *clock, unsigned int start_hour,
                          unsigned int end_hour);
int simulation_clock_elapsed_minutes(const SimulationClock *clock,
                                    uint64_t *elapsed_minutes);

#endif
