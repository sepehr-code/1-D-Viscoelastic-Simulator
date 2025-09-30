#define _POSIX_C_SOURCE 200809L
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static char* trim(char* s) {
    while (isspace(*s)) s++;
    char* end = s + strlen(s) - 1;
    while (end > s && isspace(*end)) end--;
    *(end + 1) = '\0';
    return s;
}

visco_error_t parse_double_array(const char* str, double** arr, int* n) {
    if (!str || !arr || !n) return VISCO_ERR_INVALID_PARAM;

    // Count commas to get array size
    int count = 1;
    for (const char* p = str; *p; p++) {
        if (*p == ',') count++;
    }

    *arr = malloc(count * sizeof(double));
    if (!*arr) return VISCO_ERR_ALLOCATION;

    *n = 0;
    char* str_copy = strdup(str);
    char* token = strtok(str_copy, ",");

    while (token && *n < count) {
        (*arr)[*n] = atof(trim(token));
        (*n)++;
        token = strtok(NULL, ",");
    }

    free(str_copy);
    return VISCO_OK;
}

visco_error_t config_parse_ini(config_t* cfg, const char* filename) {
    if (!cfg || !filename) return VISCO_ERR_INVALID_PARAM;

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        visco_log_error("Cannot open config file: %s", filename);
        return VISCO_ERR_FILE_IO;
    }

    // Defaults
    cfg->E_inf = 0.0;
    cfg->E = NULL;
    cfg->tau = NULL;
    cfg->n_branches = 0;
    cfg->t_end = 1.0;
    cfg->dt = 0.001;
    cfg->write_branches = 0;
    strcpy(cfg->output_file, "output.csv");

    char line[512];
    char section[64] = "";

    // Load parameters
    char load_type[32] = "step";
    double step_amp = 0.01, step_t_start = 0.0;
    double ramp_rate = 0.01;
    double sine_amp = 0.01, sine_freq = 1.0, sine_phase = 0.0;
    char csv_file[256] = "";

    while (fgets(line, sizeof(line), fp)) {
        char* s = trim(line);
        if (*s == '\0' || *s == '#' || *s == ';') continue;

        // Section header
        if (*s == '[') {
            char* end = strchr(s, ']');
            if (end) {
                *end = '\0';
                strncpy(section, s + 1, sizeof(section) - 1);
            }
            continue;
        }

        // Key = value
        char* eq = strchr(s, '=');
        if (!eq) continue;

        *eq = '\0';
        char* key = trim(s);
        char* val = trim(eq + 1);

        if (strcmp(section, "material") == 0) {
            if (strcmp(key, "E_inf") == 0) {
                cfg->E_inf = atof(val);
            } else if (strcmp(key, "E") == 0) {
                parse_double_array(val, &cfg->E, &cfg->n_branches);
            } else if (strcmp(key, "tau") == 0) {
                int n_tau;
                double* tau_tmp;
                parse_double_array(val, &tau_tmp, &n_tau);
                if (cfg->tau) free(cfg->tau);
                cfg->tau = tau_tmp;
            }
        } else if (strcmp(section, "time") == 0) {
            if (strcmp(key, "t_end") == 0) {
                cfg->t_end = atof(val);
            } else if (strcmp(key, "dt") == 0) {
                cfg->dt = atof(val);
            } else if (strcmp(key, "write_branches") == 0) {
                cfg->write_branches = atoi(val);
            }
        } else if (strcmp(section, "load") == 0) {
            if (strcmp(key, "type") == 0) {
                strncpy(load_type, val, sizeof(load_type) - 1);
            } else if (strcmp(key, "step_amp") == 0) {
                step_amp = atof(val);
            } else if (strcmp(key, "step_t_start") == 0) {
                step_t_start = atof(val);
            } else if (strcmp(key, "ramp_rate") == 0) {
                ramp_rate = atof(val);
            } else if (strcmp(key, "sine_amp") == 0) {
                sine_amp = atof(val);
            } else if (strcmp(key, "sine_freq_hz") == 0) {
                sine_freq = atof(val);
            } else if (strcmp(key, "sine_phase") == 0) {
                sine_phase = atof(val);
            } else if (strcmp(key, "csv_file") == 0) {
                strncpy(csv_file, val, sizeof(csv_file) - 1);
            }
        } else if (strcmp(section, "output") == 0) {
            if (strcmp(key, "csv") == 0) {
                strncpy(cfg->output_file, val, sizeof(cfg->output_file) - 1);
            }
        }
    }

    fclose(fp);

    // Initialize load
    visco_error_t err = VISCO_OK;
    if (strcmp(load_type, "step") == 0) {
        err = load_init_step(&cfg->load, step_amp, step_t_start);
    } else if (strcmp(load_type, "ramp") == 0) {
        err = load_init_ramp(&cfg->load, ramp_rate);
    } else if (strcmp(load_type, "sine") == 0) {
        err = load_init_sine(&cfg->load, sine_amp, sine_freq, sine_phase);
    } else if (strcmp(load_type, "csv") == 0) {
        err = load_init_csv(&cfg->load, csv_file);
    } else {
        visco_log_error("Unknown load type: %s", load_type);
        err = VISCO_ERR_INVALID_CONFIG;
    }

    return err;
}

void config_free(config_t* cfg) {
    if (cfg) {
        free(cfg->E);
        free(cfg->tau);
        load_free(&cfg->load);
        cfg->E = NULL;
        cfg->tau = NULL;
    }
}