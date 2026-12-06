#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>
#include<errno.h>

#include "durlog.h"
#include "record.h"

struct durlog {
    int dirfd;
    int fd;
    uint64_t *positions;
    uint64_t count;
    uint64_t cap;    
    uint64_t end;
};

DURLOG_STATUS durlog_open(const char *dir, durlog **out) {
    int dirfd = open(dir, O_RDONLY | O_DIRECTORY);
    if (dirfd == -1) {
        return DURLOG_ERR_IO;
    }

    int fd = openat(dirfd, "log", O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        close(dirfd);
        return DURLOG_ERR_IO;
    }

    fsync(dirfd);
    durlog *log = calloc(1, sizeof(*log));

    if(log == NULL) {
        close(fd);
        close(dirfd);
    }

    log->dirfd = dirfd;
    log->fd = fd;
    log->count = 0;
    log->cap = 0;
    log->end = 0;

    *out = log;
    return DURLOG_OK;
}


void durlog_close (durlog *log) {
    if(log == NULL) {
        return;
    }
    free(log->positions);
    close(log->fd);
    close(log->dirfd);
    free(log);
}