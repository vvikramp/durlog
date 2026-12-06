#include<stdio.h>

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

    durlog_close(log);
    printf("all done.\n");

    return 0;
}