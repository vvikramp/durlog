// final design:

1. Record layout - 
2. Max payload: 1 MB
3. Offsets: uint64_t, counting from 0
4. Read memory: the library mallocs the result and the caller frees it
5. Sync: explicit durlog_sync(), using F_FULLFSYNC
6. Recovery: a bad record at the end gets truncated; a bad record with more bytes after it makes open refuse with a corrupt error
7. Errors: an enum, plus a function that returns a readable message
