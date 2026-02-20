#pragma once

#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdbool.h>
#include "string.h"



typedef struct {
    char* buff;
    size_t len;
} String;
#define STR(str) ((const String) { str, sizeof(str) - 1 })

static bool match(String str, const char *lit) {
    return (str.len == (int) strlen(lit) && strncmp(str.buff, lit, str.len) == 0);
}

static bool matchEx(String a, String b) {
    return (a.len == b.len && memcmp(a.buff, b.buff, a.len) == 0);
}

static uint64_t stringToUint(String str) {
    uint64_t ans = 0;
    for (int i = 0; i < str.len; i++) {
        if (str.buff[i] >= '0' && str.buff[i] <= '9') {
            ans = ans * 10 + (str.buff[i] - '0');
        }
    }
    return ans;
}

static void panic(const char* const message, ...) {
    va_list args;

    printf("\033[1;31mERROR\033[0m" ": ");

    va_start(args, message);
    vprintf(message, args);
    va_end(args);

    printf("\n");

    exit(1);
}

static void note(const char* message, ...) {
    va_list args;
    va_start(args, message);
    vprintf(message, args);
    va_end(args);
    printf("\n");
}
