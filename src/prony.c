#include "prony.h"
#include <stdlib.h>
#include <string.h>

visco_error_t prony_init(prony_model_t* model, double E_inf,
                         const double* E, const double* tau, int n_branches) {
    if (!model || !E || !tau || n_branches <= 0) {
        return VISCO_ERR_INVALID_PARAM;
    }

    model->E_inf = E_inf;
    model->n_branches = n_branches;

    model->E = malloc(n_branches * sizeof(double));
    model->tau = malloc(n_branches * sizeof(double));

    if (!model->E || !model->tau) {
        free(model->E);
        free(model->tau);
        return VISCO_ERR_ALLOCATION;
    }

    memcpy(model->E, E, n_branches * sizeof(double));
    memcpy(model->tau, tau, n_branches * sizeof(double));

    return prony_validate(model);
}

void prony_free(prony_model_t* model) {
    if (model) {
        free(model->E);
        free(model->tau);
        model->E = NULL;
        model->tau = NULL;
        model->n_branches = 0;
    }
}

visco_error_t prony_validate(const prony_model_t* model) {
    if (!model) {
        return VISCO_ERR_INVALID_PARAM;
    }

    if (model->E_inf < 0.0) {
        visco_log_error("E_inf must be non-negative");
        return VISCO_ERR_INVALID_PARAM;
    }

    for (int i = 0; i < model->n_branches; i++) {
        if (model->E[i] <= 0.0) {
            visco_log_error("Branch modulus E[%d] must be positive", i);
            return VISCO_ERR_INVALID_PARAM;
        }
        if (model->tau[i] <= 0.0) {
            visco_log_error("Relaxation time tau[%d] must be positive", i);
            return VISCO_ERR_INVALID_PARAM;
        }
    }

    return VISCO_OK;
}