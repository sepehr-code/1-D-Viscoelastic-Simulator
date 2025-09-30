#include "loads.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

visco_error_t load_init_step(load_t* load, double amp, double t_start) {
    if (!load) return VISCO_ERR_INVALID_PARAM;

    load->type = LOAD_STEP;
    load->params.step.amp = amp;
    load->params.step.t_start = t_start;
    return VISCO_OK;
}

visco_error_t load_init_ramp(load_t* load, double rate) {
    if (!load) return VISCO_ERR_INVALID_PARAM;

    load->type = LOAD_RAMP;
    load->params.ramp.rate = rate;
    return VISCO_OK;
}

visco_error_t load_init_sine(load_t* load, double amp, double freq_hz, double phase) {
    if (!load) return VISCO_ERR_INVALID_PARAM;

    load->type = LOAD_SINE;
    load->params.sine.amp = amp;
    load->params.sine.freq_hz = freq_hz;
    load->params.sine.phase = phase;
    return VISCO_OK;
}

visco_error_t load_init_csv(load_t* load, const char* filename) {
    if (!load || !filename) return VISCO_ERR_INVALID_PARAM;

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        visco_log_error("Cannot open CSV file: %s", filename);
        return VISCO_ERR_FILE_IO;
    }

    // Count lines (skip header)
    char line[256];
    int n_points = 0;
    if (fgets(line, sizeof(line), fp)) {
        // Skip header
    }
    while (fgets(line, sizeof(line), fp)) {
        n_points++;
    }

    if (n_points == 0) {
        fclose(fp);
        visco_log_error("CSV file has no data points");
        return VISCO_ERR_PARSE;
    }

    // Allocate and read data
    double* t = malloc(n_points * sizeof(double));
    double* eps = malloc(n_points * sizeof(double));

    if (!t || !eps) {
        free(t);
        free(eps);
        fclose(fp);
        return VISCO_ERR_ALLOCATION;
    }

    rewind(fp);
    fgets(line, sizeof(line), fp); // Skip header

    int i = 0;
    while (fscanf(fp, "%lf,%lf", &t[i], &eps[i]) == 2 && i < n_points) {
        i++;
    }
    fclose(fp);

    if (i != n_points) {
        free(t);
        free(eps);
        visco_log_error("CSV parsing error");
        return VISCO_ERR_PARSE;
    }

    load->type = LOAD_CSV;
    load->params.csv.n_points = n_points;
    load->params.csv.t = t;
    load->params.csv.eps = eps;

    return VISCO_OK;
}

void load_free(load_t* load) {
    if (load && load->type == LOAD_CSV) {
        free(load->params.csv.t);
        free(load->params.csv.eps);
        load->params.csv.t = NULL;
        load->params.csv.eps = NULL;
    }
}

double load_eval(const load_t* load, double t) {
    switch (load->type) {
        case LOAD_STEP:
            return (t >= load->params.step.t_start) ? load->params.step.amp : 0.0;

        case LOAD_RAMP:
            return load->params.ramp.rate * t;

        case LOAD_SINE: {
            double omega = 2.0 * M_PI * load->params.sine.freq_hz;
            return load->params.sine.amp * sin(omega * t + load->params.sine.phase);
        }

        case LOAD_CSV: {
            // Linear interpolation
            const load_csv_t* csv = &load->params.csv;

            if (t <= csv->t[0]) return csv->eps[0];
            if (t >= csv->t[csv->n_points - 1]) return csv->eps[csv->n_points - 1];

            // Binary search for interval
            int lo = 0, hi = csv->n_points - 1;
            while (hi - lo > 1) {
                int mid = (lo + hi) / 2;
                if (csv->t[mid] <= t) {
                    lo = mid;
                } else {
                    hi = mid;
                }
            }

            // Linear interpolation between lo and hi
            double t0 = csv->t[lo];
            double t1 = csv->t[hi];
            double eps0 = csv->eps[lo];
            double eps1 = csv->eps[hi];

            return eps0 + (eps1 - eps0) * (t - t0) / (t1 - t0);
        }

        default:
            return 0.0;
    }
}