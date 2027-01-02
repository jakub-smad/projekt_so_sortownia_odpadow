#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "clock.h"
#include "logger.h"

static void print_usage(const char *program_name, FILE *stream)
{
    fprintf(stream,
            "Użycie: %s [parametr wartość ...]\n"
            "Parametry:\n"
            "  --trucks N          liczba śmieciarek\n"
            "  --truck-mass N      maksymalna masa ładunku śmieciarki\n"
            "  --truck-volume N    maksymalna objętość ładunku śmieciarki\n"
            "  --belt-volume N     pojemność objętościowa Taśmy 1\n"
            "  --belt-mass N       udźwig Taśmy 1\n"
            "  --hazard-volume N   pojemność objętościowa ciężarówki P4\n"
            "  --hazard-mass N     udźwig ciężarówki P4\n"
            "  --start-hour N      godzina rozpoczęcia pracy\n"
            "  --end-hour N        godzina zakończenia pracy\n"
            "  --help              wyświetla tę pomoc\n",
            program_name);
}

int main(int argc, char *argv[])
{
    SimulationConfig config = simulation_config_defaults();
    SimulationClock clock;
    uint64_t elapsed_minutes;

    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        print_usage(argv[0], stdout);
        return EXIT_SUCCESS;
    }

    if (simulation_config_parse_args(&config, argc, argv) != 0) {
        print_usage(argv[0], stderr);
        return EXIT_FAILURE;
    }

    if (simulation_config_validate(&config) != 0) {
        return EXIT_FAILURE;
    }

    if (simulation_clock_start(&clock, config.work_start_hour,
                               config.work_end_hour) != 0
        || simulation_clock_elapsed_minutes(&clock, &elapsed_minutes) != 0) {
        return EXIT_FAILURE;
    }

    if (log_message(elapsed_minutes,
                    "Konfiguracja: smieciarki=%u, limit smieciarki=%u/%u "
                    "(masa/objetosc), tasma=%u/%u (objetosc/masa), "
                    "ciezarowka P4=%u/%u (objetosc/masa), "
                    "czas=%02u:00-%02u:00",
                    config.garbage_truck_count,
                    config.garbage_truck_max_mass,
                    config.garbage_truck_max_volume,
                    config.main_belt_max_volume,
                    config.main_belt_max_mass,
                    config.hazardous_truck_max_volume,
                    config.hazardous_truck_max_mass,
                    config.work_start_hour,
                    config.work_end_hour) != 0) {
        return EXIT_FAILURE;
    }

    return 0;
}
