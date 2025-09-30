#include "io_csv.h"
#include <stdio.h>

visco_error_t csv_writer_init(csv_writer_t* writer, const char* filename,
                               int write_branches, int n_branches) {
    if (!writer || !filename) {
        return VISCO_ERR_INVALID_PARAM;
    }

    writer->fp = fopen(filename, "w");
    if (!writer->fp) {
        visco_log_error("Cannot open output file: %s", filename);
        return VISCO_ERR_FILE_IO;
    }

    writer->write_branches = write_branches;
    writer->n_branches = n_branches;

    // Write header
    fprintf(writer->fp, "t,eps,sig");
    if (write_branches) {
        for (int i = 0; i < n_branches; i++) {
            fprintf(writer->fp, ",sig_%d", i);
        }
    }
    fprintf(writer->fp, "\n");

    return VISCO_OK;
}

void csv_writer_close(csv_writer_t* writer) {
    if (writer && writer->fp) {
        fclose(writer->fp);
        writer->fp = NULL;
    }
}

visco_error_t csv_writer_write_row(csv_writer_t* writer, double t, double eps,
                                    double sig, const double* branch_stresses) {
    if (!writer || !writer->fp) {
        return VISCO_ERR_INVALID_PARAM;
    }

    fprintf(writer->fp, "%.12e,%.12e,%.12e", t, eps, sig);

    if (writer->write_branches && branch_stresses) {
        for (int i = 0; i < writer->n_branches; i++) {
            fprintf(writer->fp, ",%.12e", branch_stresses[i]);
        }
    }

    fprintf(writer->fp, "\n");

    return VISCO_OK;
}