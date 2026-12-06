#ifndef DURLOG_H

#define DURLOG_H

#include<stdint.h>
#include<stddef.h>
#include<string.h>
#include <stdbool.h>

typedef struct durlog durlog;

typedef enum {
    DURLOG_OK, // all done
    DURLOG_ERR_IO, // error for io operations
    DURLOG_ERR_CORRUPT, // the data is corrupt - crc mismatch
    DURLOG_ERR_OUT_OF_RANGE, //no record at that offset
    DURLOG_ERR_TOO_LARGE, //payload > 1 MiB
    DURLOG_ERR_INVALID // NULL arguments, error, etc.
} DURLOG_STATUS;

DURLOG_STATUS durlog_open(const char *dir, durlog **out);
DURLOG_STATUS durlog_append(durlog *log, const void *data, size_t len, uint32_t *offset_out);
// DURLOG_STATUS durlog_read(durlog *log, uint32_t offset, void **data_out, size_t *len_out);
// DURLOG_STATUS durlog_sync(durlog *log);
// uint32_t durlog_count(const durlog *log);
void durlog_close(durlog *log);

#endif