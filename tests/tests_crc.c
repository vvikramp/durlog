#include<stdio.h>
#include<string.h>

#include "check.h"
#include "crc.h" 
#include "record.h"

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

void test_encode_decode_1() {
    const char *payload = "hello world!";
    uint32_t payload_len = (uint32_t)strlen(payload);
    unsigned char out_buf[payload_len + 8]; 
    record_encode(payload, payload_len, out_buf);

    const unsigned char *decoded_payload = NULL;
    uint32_t decoded_len = 0;
    size_t consumed = 0;
    RECORD_STATUS code = record_decode(out_buf, payload_len + 8, &decoded_payload, &decoded_len, &consumed);
    
    CHECK(code == RECORD_OK);
}

int main(void) {
    test_check_value();
    test_empty();
    test_every_split();
    test_four_zero_bytes();
    test_encode_decode_1();
    CHECK_DONE();
}    