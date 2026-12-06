#ifndef CRC_H

#define CRC_H

#include <stdio.h>
#include <stddef.h>

uint32_t crc32_update(uint32_t crc, const void *data, size_t len);

#endif