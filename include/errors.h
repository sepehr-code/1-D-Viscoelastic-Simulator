#ifndef VISCO_ERRORS_H
#define VISCO_ERRORS_H

typedef enum {
    VISCO_OK = 0,
    VISCO_ERR_INVALID_PARAM,
    VISCO_ERR_ALLOCATION,
    VISCO_ERR_FILE_IO,
    VISCO_ERR_PARSE,
    VISCO_ERR_INVALID_CONFIG,
    VISCO_ERR_UNKNOWN
} visco_error_t;

const char* visco_error_string(visco_error_t err);

void visco_log_error(const char* fmt, ...);
void visco_log_info(const char* fmt, ...);

#endif