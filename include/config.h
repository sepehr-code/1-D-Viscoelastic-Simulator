#ifndef VISCO_CONFIG_H
#define VISCO_CONFIG_H

#include "errors.h"
#include "prony.h"
#include "loads.h"

typedef struct {
    // Material
    double E_inf;
    double* E;
    double* tau;
    int n_branches;

    // Time
    double t_end;
    double dt;
    int write_branches;

    // Load
    load_t load;

    // Output
    char output_file[256];
} config_t;

visco_error_t config_parse_ini(config_t* cfg, const char* filename);
void config_free(config_t* cfg);

// Helper to parse comma-separated doubles
visco_error_t parse_double_array(const char* str, double** arr, int* n);

#endif