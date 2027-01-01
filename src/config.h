#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    unsigned int garbage_truck_count;
    unsigned int garbage_truck_max_mass;
    unsigned int garbage_truck_max_volume;
    unsigned int main_belt_max_volume;
    unsigned int main_belt_max_mass;
    unsigned int hazardous_truck_max_volume;
    unsigned int hazardous_truck_max_mass;
    unsigned int work_start_hour;
    unsigned int work_end_hour;
} SimulationConfig;

SimulationConfig simulation_config_defaults(void);
int simulation_config_parse_args(SimulationConfig *config, int argc, char *argv[]);
int simulation_config_validate(const SimulationConfig *config);

#endif
