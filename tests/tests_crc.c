#include<stdio.h>
#include "check.h"
#include "crc.h" 

void test_check_value() {
    CHECK(crc32_update(0, "123456789", 9) == 0xCBF43926);
}

void test_empty() {
    CHECK(crc32_update(0, "", 0) == 0);
}

void test_every_split() {
    const char *s = "123456789";

    for(int i =0; i<=9; i++) {
        uint32_t first = crc32_update(0, s, i); 
        uint32_t both  = crc32_update(first, s + i, 9 - i);
        CHECK(both == 0xCBF43926);
    }
}

void test_four_zero_bytes() {
    char zeros[4] = {0};
    CHECK( crc32_update(0, zeros, 4) == 0x2144DF1C);
}

int main(void) {
    test_check_value();
    test_empty();
    test_every_split();
    test_four_zero_bytes();
    CHECK_DONE();
}    