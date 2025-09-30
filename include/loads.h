#ifndef VISCO_LOADS_H
#define VISCO_LOADS_H

#include "errors.h"

typedef enum {
    LOAD_STEP,
    LOAD_RAMP,
    LOAD_SINE,
    LOAD_CSV
} load_type_t;

typedef struct {
    double amp;
    double t_start;
} load_step_t;

typedef struct {
    double rate;
} load_ramp_t;

typedef struct {
    double amp;
    double freq_hz;
    double phase;
} load_sine_t;

typedef struct {
    int n_points;
    double* t;
    double* eps;
} load_csv_t;

typedef struct {
    load_type_t type;
    union {
        load_step_t step;
        load_ramp_t ramp;
        load_sine_t sine;
        load_csv_t csv;
    } params;
} load_t;

visco_error_t load_init_step(load_t* load, double amp, double t_start);
visco_error_t load_init_ramp(load_t* load, double rate);
visco_error_t load_init_sine(load_t* load, double amp, double freq_hz, double phase);
visco_error_t load_init_csv(load_t* load, const char* filename);

void load_free(load_t* load);

double load_eval(const load_t* load, double t);

#endif