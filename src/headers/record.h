#ifndef RECORD_H

#define RECORD_H

#include <stddef.h>
#include <stdint.h>

#define RECORD_HEADER_SIZE 8
#define RECORD_MAX_PAYLOAD (1u << 20)

typedef enum {
    RECORD_OK, 
    RECORD_INCOMPLETE, 
    RECORD_TOO_LARGE, 
    RECORD_BAD_CRC
} RECORD_STATUS;

void record_encode(const void *payload, uint32_t len, unsigned char *out);
RECORD_STATUS record_decode(const unsigned char *buf, size_t avail, const unsigned char **payload, uint32_t *len, size_t *consumed);

#endif