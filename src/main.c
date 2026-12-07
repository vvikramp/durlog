#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include<durlog.h>

int main(void) {
    durlog *log = NULL;
    DURLOG_STATUS status;

    status = durlog_open("./mylog_dir", &log);

    const char *msg1 = "hello world";
    const char *msg2 = "this is vikram";

    uint32_t idx1;
    uint32_t idx2;

    status = durlog_append(log, msg1, strlen(msg1) + 1, &idx1);
    status = durlog_append(log, msg2, strlen(msg2) + 1, &idx2);

    // read test
    void *read1 = NULL;
    size_t read1_len = 0;

    for(int i )
    DURLOG_STATUS read1_status = durlog_read(log, 0, &read1, &read1_len);
    if(read1 != NULL && read1_len > 0 && read1_status == DURLOG_OK) {
        fwrite(read1, 1, read1_len, stdout);
    }
    
    DURLOG_STATUS read2_status = durlog_read(log, 1, &read1, &read1_len);
    if(read1 != NULL && read1_len > 0 && read2_status == DURLOG_OK) {
        fwrite(read1, 1, read1_len, stdout);
    }
    free(read1);

    durlog_close(log);
    printf("all done.\n");

    return 0;
}