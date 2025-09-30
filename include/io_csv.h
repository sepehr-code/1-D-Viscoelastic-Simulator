#ifndef VISCO_IO_CSV_H
#define VISCO_IO_CSV_H

#include <stdio.h>
#include "errors.h"
#include "solver.h"

typedef struct {
    FILE* fp;
    int write_branches;
    int n_branches;
} csv_writer_t;

visco_error_t csv_writer_init(csv_writer_t* writer, const char* filename,
                               int write_branches, int n_branches);
void csv_writer_close(csv_writer_t* writer);

visco_error_t csv_writer_write_row(csv_writer_t* writer, double t, double eps,
                                    double sig, const double* branch_stresses);

#endif