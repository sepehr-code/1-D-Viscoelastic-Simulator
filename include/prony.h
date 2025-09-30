#ifndef VISCO_PRONY_H
#define VISCO_PRONY_H

#include "errors.h"

typedef struct {
    double E_inf;       // Equilibrium modulus
    int n_branches;     // Number of Maxwell branches
    double* E;          // Branch moduli [n_branches]
    double* tau;        // Relaxation times [n_branches]
} prony_model_t;

visco_error_t prony_init(prony_model_t* model, double E_inf,
                         const double* E, const double* tau, int n_branches);
void prony_free(prony_model_t* model);
visco_error_t prony_validate(const prony_model_t* model);

#endif