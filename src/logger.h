#ifndef LOGGER_H
#define LOGGER_H

#include <stdint.h>

int log_message(uint64_t simulation_minutes, const char *format, ...);

#endif
