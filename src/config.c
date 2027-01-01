#include "config.h"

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
