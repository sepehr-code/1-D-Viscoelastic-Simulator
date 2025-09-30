#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "errors.h"
#include "prony.h"
#include "solver.h"
#include "loads.h"
#include "io_csv.h"
#include "config.h"
#include "analysis_dma.h"

static void print_usage(const char* prog) {
    printf("Usage:\n");
    printf("  %s run --config <file.ini>    Run simulation from config file\n", prog);
    printf("  %s dma --in <file.csv> --freq <Hz> [--settle <cycles>]\n", prog);
    printf("                                Analyze DMA from sine response\n");
    printf("  %s help                       Show this help\n", prog);
}

static int cmd_run(int argc, char** argv) {
    const char* config_file = NULL;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--config") == 0 && i + 1 < argc) {
            config_file = argv[++i];
        }
    }

    if (!config_file) {
        visco_log_error("Missing --config argument");
        return 1;
    }

    // Parse config
    config_t cfg;
    if (config_parse_ini(&cfg, config_file) != VISCO_OK) {
        return 1;
    }

    // Initialize material model
    prony_model_t model;
    if (prony_init(&model, cfg.E_inf, cfg.E, cfg.tau, cfg.n_branches) != VISCO_OK) {
        config_free(&cfg);
        return 1;
    }

    // Initialize solver
    solver_state_t state;
    if (solver_init(&state, &model) != VISCO_OK) {
        prony_free(&model);
        config_free(&cfg);
        return 1;
    }

    // Initialize CSV writer
    csv_writer_t writer;
    if (csv_writer_init(&writer, cfg.output_file, cfg.write_branches,
                        model.n_branches) != VISCO_OK) {
        solver_free(&state);
        prony_free(&model);
        config_free(&cfg);
        return 1;
    }

    visco_log_info("Starting simulation: t_end=%.3f, dt=%.6f", cfg.t_end, cfg.dt);

    // Time integration loop
    int n_steps = (int)(cfg.t_end / cfg.dt);
    for (int step = 0; step <= n_steps; step++) {
        double t = step * cfg.dt;
        double eps = load_eval(&cfg.load, t);

        solver_step(&state, eps, cfg.dt);

        // Write output
        csv_writer_write_row(&writer, state.t, state.eps, state.sig,
                             cfg.write_branches ? state.q : NULL);
    }

    csv_writer_close(&writer);
    solver_free(&state);
    prony_free(&model);
    config_free(&cfg);

    visco_log_info("Simulation complete. Output written to: %s", cfg.output_file);
    return 0;
}

static int cmd_dma(int argc, char** argv) {
    const char* input_file = NULL;
    double freq_hz = 1.0;
    int settle_cycles = 5;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--in") == 0 && i + 1 < argc) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "--freq") == 0 && i + 1 < argc) {
            freq_hz = atof(argv[++i]);
        } else if (strcmp(argv[i], "--settle") == 0 && i + 1 < argc) {
            settle_cycles = atoi(argv[++i]);
        }
    }

    if (!input_file) {
        visco_log_error("Missing --in argument");
        return 1;
    }

    dma_result_t result;
    if (dma_analyze_csv(input_file, freq_hz, settle_cycles, &result) != VISCO_OK) {
        return 1;
    }

    printf("DMA Analysis Results:\n");
    printf("  Frequency:       %.3f Hz\n", freq_hz);
    printf("  Storage modulus (G'):  %.6e\n", result.G_prime);
    printf("  Loss modulus (G\"):     %.6e\n", result.G_double_prime);
    printf("  tan(δ):                %.6f\n", result.tan_delta);

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char* cmd = argv[1];

    if (strcmp(cmd, "run") == 0) {
        return cmd_run(argc, argv);
    } else if (strcmp(cmd, "dma") == 0) {
        return cmd_dma(argc, argv);
    } else if (strcmp(cmd, "help") == 0) {
        print_usage(argv[0]);
        return 0;
    } else {
        visco_log_error("Unknown command: %s", cmd);
        print_usage(argv[0]);
        return 1;
    }
}