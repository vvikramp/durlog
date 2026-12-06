#include<string.h>
#include "record.h"
#include "crc.h"

static void put_u32le(unsigned char *p, uint32_t v) {
    p[0] = v & 0xFF; 
    p[1] = (v >> 8) & 0xFF; 
    p[2] = (v >> 16) & 0xFF; 
    p[3] = (v >> 24) & 0xFF;
}

static uint32_t get_u32le(const unsigned char *p) {
   return ((uint32_t)p[0] | (uint32_t)p[1] << 8 |(uint32_t)p[2] << 16 | (uint32_t)p[3] << 24);
}


void record_encode(const void *payload, uint32_t len, unsigned char *out) {
    put_u32le(out, len);
    if(len > 0) {
        memcpy(out + 8, payload, len); // payload copy
    }
    uint32_t c = crc32_update(0, out, 4); // length crc
    c = crc32_update(c, out + 8, len); // payload crc
    put_u32le(out + 4, c);
}

RECORD_STATUS record_decode(const unsigned char *buf, size_t avail, const unsigned char **payload, uint32_t *len, size_t *consumed) {
    if(avail < 8) {
        return RECORD_INCOMPLETE;
    }

    uint32_t n = get_u32le(buf);
    if(n > RECORD_MAX_PAYLOAD) {
        return RECORD_TOO_LARGE;
    }

    uint32_t c = crc32_update(0, buf, 4);
    c = crc32_update(c, buf + 8, n);

    // crc mismatch
    if(c != get_u32le(buf + 4)) {
        return RECORD_BAD_CRC; 
    }

    *payload = buf + 8;
    *len = n;
    *consumed = 8 + n;

    return RECORD_OK;
}