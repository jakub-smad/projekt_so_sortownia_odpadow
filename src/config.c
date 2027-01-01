#include "config.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    OPTION_TRUCKS,
    OPTION_TRUCK_MASS,
    OPTION_TRUCK_VOLUME,
    OPTION_BELT_VOLUME,
    OPTION_BELT_MASS,
    OPTION_HAZARDOUS_VOLUME,
    OPTION_HAZARDOUS_MASS,
    OPTION_START_HOUR,
    OPTION_END_HOUR
} ConfigOption;

typedef struct {
    const char *name;
    ConfigOption option;
} ConfigOptionDefinition;

static const ConfigOptionDefinition config_options[] = {
    { "--trucks", OPTION_TRUCKS },
    { "--truck-mass", OPTION_TRUCK_MASS },
    { "--truck-volume", OPTION_TRUCK_VOLUME },
    { "--belt-volume", OPTION_BELT_VOLUME },
    { "--belt-mass", OPTION_BELT_MASS },
    { "--hazard-volume", OPTION_HAZARDOUS_VOLUME },
    { "--hazard-mass", OPTION_HAZARDOUS_MASS },
    { "--start-hour", OPTION_START_HOUR },
    { "--end-hour", OPTION_END_HOUR }
};

SimulationConfig simulation_config_defaults(void)
{
    return (SimulationConfig) {
        .garbage_truck_count = 3,
        .garbage_truck_max_mass = 60,
        .garbage_truck_max_volume = 30,
        .main_belt_max_volume = 10,
        .main_belt_max_mass = 12,
        .hazardous_truck_max_volume = 30,
        .hazardous_truck_max_mass = 60,
        .work_start_hour = 8,
        .work_end_hour = 16
    };
}

static int parse_unsigned_value(const char *text, unsigned int *value)
{
    char *end;
    unsigned long parsed;

    if (text[0] < '0' || text[0] > '9') {
        return -1;
    }

    errno = 0;
    parsed = strtoul(text, &end, 10);
    if (errno == ERANGE || *end != '\0' || parsed > UINT_MAX) {
        return -1;
    }

    *value = (unsigned int)parsed;
    return 0;
}

static void assign_option(SimulationConfig *config, ConfigOption option,
                          unsigned int value)
{
    switch (option) {
    case OPTION_TRUCKS:
        config->garbage_truck_count = value;
        break;
    case OPTION_TRUCK_MASS:
        config->garbage_truck_max_mass = value;
        break;
    case OPTION_TRUCK_VOLUME:
        config->garbage_truck_max_volume = value;
        break;
    case OPTION_BELT_VOLUME:
        config->main_belt_max_volume = value;
        break;
    case OPTION_BELT_MASS:
        config->main_belt_max_mass = value;
        break;
    case OPTION_HAZARDOUS_VOLUME:
        config->hazardous_truck_max_volume = value;
        break;
    case OPTION_HAZARDOUS_MASS:
        config->hazardous_truck_max_mass = value;
        break;
    case OPTION_START_HOUR:
        config->work_start_hour = value;
        break;
    case OPTION_END_HOUR:
        config->work_end_hour = value;
        break;
    }
}

int simulation_config_parse_args(SimulationConfig *config, int argc, char *argv[])
{
    int index;

    for (index = 1; index < argc; index += 2) {
        size_t option_index;
        unsigned int value;
        int option_found = 0;

        for (option_index = 0;
             option_index < sizeof(config_options) / sizeof(config_options[0]);
             ++option_index) {
            if (strcmp(argv[index], config_options[option_index].name) == 0) {
                option_found = 1;
                break;
            }
        }

        if (!option_found) {
            fprintf(stderr, "Nieznany parametr: %s\n", argv[index]);
            return -1;
        }

        if (index + 1 >= argc) {
            fprintf(stderr, "Brak wartości dla parametru: %s\n", argv[index]);
            return -1;
        }

        if (parse_unsigned_value(argv[index + 1], &value) != 0) {
            fprintf(stderr, "Nieprawidłowa wartość dla parametru %s: %s\n",
                    argv[index], argv[index + 1]);
            return -1;
        }

        assign_option(config, config_options[option_index].option, value);
    }

    return 0;
}
