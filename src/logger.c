#include "logger.h"

#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

int log_message(uint64_t simulation_minutes, const char *format, ...)
{
    va_list arguments;

    if (fprintf(stdout, "[%02" PRIu64 ":%02" PRIu64 "] [PID %ld] ",
                simulation_minutes / 60,
                simulation_minutes % 60,
                (long)getpid()) < 0) {
        perror("fprintf");
        return -1;
    }

    va_start(arguments, format);
    if (vfprintf(stdout, format, arguments) < 0) {
        va_end(arguments);
        perror("vfprintf");
        return -1;
    }
    va_end(arguments);

    if (fputc('\n', stdout) == EOF || fflush(stdout) == EOF) {
        perror("write log");
        return -1;
    }

    return 0;
}
