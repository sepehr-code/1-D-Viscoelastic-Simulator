#ifndef VISCO_ANALYSIS_DMA_H
#define VISCO_ANALYSIS_DMA_H

#include "errors.h"

typedef struct {
    double G_prime;     // Storage modulus
    double G_double_prime; // Loss modulus
    double tan_delta;   // tan(δ) = G"/G'
} dma_result_t;

// Analyze sine response from CSV output
// freq_hz: frequency of sine wave
// settle_cycles: number of cycles to skip before analysis (for transient decay)
visco_error_t dma_analyze_csv(const char* filename, double freq_hz,
                               int settle_cycles, dma_result_t* result);

#endif