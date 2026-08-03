#include "stdio.h"

int printf(const char *format, ...) {
    int count = 0;
    while (*format != '\0') {
        putchar(*format);
        format++;
        count++;
    }
    return count;
}
