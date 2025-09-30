#include "solver.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

visco_error_t solver_init(solver_state_t* state, prony_model_t* model) {
    if (!state || !model) {
        return VISCO_ERR_INVALID_PARAM;
    }

    state->model = model;
    state->q = calloc(model->n_branches, sizeof(double));
    if (!state->q) {
        return VISCO_ERR_ALLOCATION;
    }

    state->t = 0.0;
    state->eps = 0.0;
    state->sig = 0.0;

    return VISCO_OK;
}

void solver_free(solver_state_t* state) {
    if (state) {
        free(state->q);
        state->q = NULL;
        state->model = NULL;
    }
}

void solver_step(solver_state_t* state, double eps_new, double dt) {
    double deps = eps_new - state->eps;

    // Update each Maxwell branch with exact exponential integration
    for (int i = 0; i < state->model->n_branches; i++) {
        double tau_i = state->model->tau[i];
        double E_i = state->model->E[i];
        double exp_factor = exp(-dt / tau_i);

        // Exact update: q_new = q_old * exp(-dt/tau) + E * deps * (1 - exp(-dt/tau)) / (dt/tau)
        // For small dt/tau, use series expansion to avoid numerical issues
        double ratio = dt / tau_i;
        double correction;

        if (ratio < 1e-4) {
            // Taylor series: (1 - exp(-x))/x ≈ 1 - x/2 + x²/6
            correction = 1.0 - ratio * 0.5 + ratio * ratio / 6.0;
        } else {
            correction = (1.0 - exp_factor) / ratio;
        }

        state->q[i] = state->q[i] * exp_factor + E_i * deps * correction;
    }

    state->eps = eps_new;
    state->t += dt;
    state->sig = solver_get_stress(state);
}

double solver_get_stress(const solver_state_t* state) {
    double sig = state->model->E_inf * state->eps;

    for (int i = 0; i < state->model->n_branches; i++) {
        sig += state->q[i];
    }

    return sig;
}