#include "errors.h"
#include <stdio.h>
#include <stdarg.h>

const char* visco_error_string(visco_error_t err) {
    switch (err) {
        case VISCO_OK: return "Success";
        case VISCO_ERR_INVALID_PARAM: return "Invalid parameter";
        case VISCO_ERR_ALLOCATION: return "Memory allocation failed";
        case VISCO_ERR_FILE_IO: return "File I/O error";
        case VISCO_ERR_PARSE: return "Parse error";
        case VISCO_ERR_INVALID_CONFIG: return "Invalid configuration";
        default: return "Unknown error";
    }
}

void visco_log_error(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, "ERROR: ");
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\n");
    va_end(args);
}

void visco_log_info(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("INFO: ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}