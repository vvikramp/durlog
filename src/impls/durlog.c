#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>
#include<errno.h>

#include "durlog.h"
#include "record.h"

struct durlog {
    int dirfd;
    int fd;
    uint32_t *positions;
    uint32_t count;
    uint32_t cap;    
    uint32_t end;
};

static int write_in_file(int fd, const void *buffer, size_t n, uint32_t offset) {
    const unsigned char *p = buffer;
    while(n > 0) {
        int r = pwrite(fd, p, n, offset);
        if(r < 0) {
            return -1;
        }
        p += r;
        offset += r;
        n -= r;
    }

    return 0;
}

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
        return DURLOG_ERR_IO;
    }

    log->dirfd = dirfd;
    log->fd = fd;
    log->count = 0;
    log->cap = 0;
    log->end = 0;

    *out = log;
    return DURLOG_OK;
}

DURLOG_STATUS durlog_append(durlog *log, const void *data, size_t len, uint32_t *offset_out) {
    if(len > RECORD_MAX_PAYLOAD) {
        return DURLOG_ERR_TOO_LARGE;
    }

    if(log->count == log->cap) {
        uint32_t newcap = log->cap ? log->cap * 2 : 64;
        uint32_t *temp = realloc(log->positions, newcap * sizeof(uint32_t));
        if(temp == NULL) {
            return DURLOG_ERR_IO;
        }
        log->positions = temp;
        log->cap = newcap;
    }

    uint32_t total = RECORD_HEADER_SIZE + len;
    unsigned char *buffer = malloc(total);
    record_encode(data, len, buffer);

    if(write_in_file(log->fd, buffer, total, log->end) == -1) {
        ftruncate(log->fd, log->end); // remove anyrhing thats written
        free(buffer);
        return DURLOG_ERR_IO;
    }

    log->positions[log->count] = log->end;
    *offset_out = log->count;
    log->count += 1;
    log->end += total;
    free(buffer);
    return DURLOG_OK;
}
// DURLOG_STATUS durlog_read  (durlog *log, uint32_t offset, void **data_out, size_t *len_out);
// DURLOG_STATUS durlog_sync  (durlog *log);
// uint32_t durlog_count (const durlog *log);

void durlog_close (durlog *log) {
    if(log == NULL) {
        return;
    }
    free(log->positions);
    close(log->fd);
    close(log->dirfd);
    free(log);
}