#ifndef CHECK_H 

#define CHECK_H

#include <stdio.h>

static int check_failures = 0;

#define CHECK(condition)\
    do {\
        if(!(condition)) {\
            fprintf(stderr, "%s:%d: Check failed: %s\n", __FILE__, __LINE__, #condition);\
            check_failures++;\
        }\
    } while(0)

#define CHECK_DONE()\
    do {\
        if (check_failures > 0) {\
            fprintf(stderr, "Testing failed with %d failure(s).\n", check_failures);\
            return 1;\
        }\
        printf("All checks passed.\n");\
        return 0;\
    } while(0)

#endif