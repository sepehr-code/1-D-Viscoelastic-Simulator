#ifndef VISCO_SOLVER_H
#define VISCO_SOLVER_H

#include "prony.h"
#include "errors.h"

typedef struct {
    prony_model_t* model;
    double* q;              // Internal state variables [n_branches]
    double t;               // Current time
    double eps;             // Current strain
    double sig;             // Current stress
} solver_state_t;

visco_error_t solver_init(solver_state_t* state, prony_model_t* model);
void solver_free(solver_state_t* state);

// Single time step update: closed-form exact integration for each Maxwell branch
void solver_step(solver_state_t* state, double eps_new, double dt);

// Compute total stress from equilibrium + branch contributions
double solver_get_stress(const solver_state_t* state);

#endif