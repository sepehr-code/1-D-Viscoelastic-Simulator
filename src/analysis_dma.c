#include "analysis_dma.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

visco_error_t dma_analyze_csv(const char* filename, double freq_hz,
                               int settle_cycles, dma_result_t* result) {
    if (!filename || !result || freq_hz <= 0.0) {
        return VISCO_ERR_INVALID_PARAM;
    }

    FILE* fp = fopen(filename, "r");
    if (!fp) {
        visco_log_error("Cannot open CSV file: %s", filename);
        return VISCO_ERR_FILE_IO;
    }

    // Count data points
    char line[256];
    int n_points = 0;
    if (fgets(line, sizeof(line), fp)) {} // Skip header
    while (fgets(line, sizeof(line), fp)) {
        n_points++;
    }

    if (n_points < 10) {
        fclose(fp);
        visco_log_error("Not enough data points for DMA analysis");
        return VISCO_ERR_INVALID_PARAM;
    }

    // Read data
    double* t = malloc(n_points * sizeof(double));
    double* eps = malloc(n_points * sizeof(double));
    double* sig = malloc(n_points * sizeof(double));

    if (!t || !eps || !sig) {
        free(t);
        free(eps);
        free(sig);
        fclose(fp);
        return VISCO_ERR_ALLOCATION;
    }

    rewind(fp);
    if (!fgets(line, sizeof(line), fp)) {} // Skip header

    int i = 0;
    while (fscanf(fp, "%lf,%lf,%lf", &t[i], &eps[i], &sig[i]) == 3 && i < n_points) {
        i++;
    }
    fclose(fp);

    if (i != n_points) {
        free(t);
        free(eps);
        free(sig);
        visco_log_error("CSV parsing error in DMA analysis");
        return VISCO_ERR_PARSE;
    }

    // Find start of analysis window (after settle_cycles)
    double period = 1.0 / freq_hz;
    double t_settle = settle_cycles * period;
    int start_idx = 0;
    while (start_idx < n_points && t[start_idx] < t_settle) {
        start_idx++;
    }

    if (start_idx >= n_points - 10) {
        free(t);
        free(eps);
        free(sig);
        visco_log_error("Not enough data after settling period");
        return VISCO_ERR_INVALID_PARAM;
    }

    // Fourier analysis: fit stress = A*cos(ωt) + B*sin(ωt)
    // Use least squares over the analysis window
    double omega = 2.0 * M_PI * freq_hz;
    double sum_cos2 = 0.0, sum_sin2 = 0.0, sum_cos_sin = 0.0;
    double sum_sig_cos = 0.0, sum_sig_sin = 0.0;
    int n_analysis = 0;

    for (int j = start_idx; j < n_points; j++) {
        double cos_val = cos(omega * t[j]);
        double sin_val = sin(omega * t[j]);

        sum_cos2 += cos_val * cos_val;
        sum_sin2 += sin_val * sin_val;
        sum_cos_sin += cos_val * sin_val;
        sum_sig_cos += sig[j] * cos_val;
        sum_sig_sin += sig[j] * sin_val;
        n_analysis++;
    }

    // Solve 2x2 system for A, B
    double det = sum_cos2 * sum_sin2 - sum_cos_sin * sum_cos_sin;
    if (fabs(det) < 1e-12) {
        free(t);
        free(eps);
        free(sig);
        visco_log_error("Singular matrix in DMA analysis");
        return VISCO_ERR_INVALID_PARAM;
    }

    double A = (sum_sig_cos * sum_sin2 - sum_sig_sin * sum_cos_sin) / det;
    double B = (sum_sig_sin * sum_cos2 - sum_sig_cos * sum_cos_sin) / det;

    // Get strain amplitude (assume sine response is well-established)
    double eps_amp = 0.0;
    for (int j = start_idx; j < n_points; j++) {
        double eps_mag = fabs(eps[j]);
        if (eps_mag > eps_amp) eps_amp = eps_mag;
    }

    if (eps_amp < 1e-12) {
        free(t);
        free(eps);
        free(sig);
        visco_log_error("Strain amplitude too small for DMA analysis");
        return VISCO_ERR_INVALID_PARAM;
    }

    // Stress response: sig = A*cos(ωt) + B*sin(ωt)
    // Strain input: eps = eps_amp * sin(ωt)
    // G' = (in-phase component) / eps_amp = B / eps_amp
    // G" = (out-of-phase component) / eps_amp = A / eps_amp

    result->G_prime = B / eps_amp;
    result->G_double_prime = A / eps_amp;
    result->tan_delta = result->G_double_prime / result->G_prime;

    free(t);
    free(eps);
    free(sig);

    return VISCO_OK;
}