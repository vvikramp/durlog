#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint32_t crc_lookup[256];\
static bool lookup_ready = false;

// reversed poly = 0xEDB88320 = x32 + x26 + x23 + x22 + x16 + x12 + x11 + x10 + x8 + x7 + x5 + x4 + x2 + x + 1

static void build_table(void) {
    for(int i=0; i<256; i++) {
        uint32_t c = (uint32_t)i;
        for(int j=0; j<8; j++) {
            if(c&1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c = c >> 1;
            }
        }
        crc_lookup[i] = c;
    }
    lookup_ready = true;
}


uint32_t crc32_update(uint32_t crc, const void *data, size_t len) {
    if(!lookup_ready) {
        build_table();
    }

    unsigned char *p = data;
    uint32_t c = crc ^ 0xFFFFFFFF; // initializing the checksum

    for(size_t i=0; i<len; i++) {
        uint8_t table_index = (c ^ p[i]) & 0xFF;
        c = crc_lookup[table_index] ^ (c >> 8);
    }

    return c ^ 0xFFFFFFFF;
}