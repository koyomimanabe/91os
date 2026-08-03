#include "stdio.h"
#include "libc.h"
#include "elk.h"

static jsval_t js_print(struct js *js, jsval_t *args, int nargs) {
    for (int i = 0; i < nargs; i++) {
        if (i > 0) {
            putchar(' ');
        }
        if (js_type(args[i]) == JS_STR) {
            size_t len;
            char *str = js_getstr(js, args[i], &len);
            for (size_t j = 0; j < len; j++) {
                putchar(str[j]);
            }
        } else {
            const char *str = js_str(js, args[i]);
            while (*str != '\0') {
                putchar(*str);
                str++;
            }
        }
    }
    putchar('\n');
    return js_mkundef();
}

void main(void) {
    static unsigned char js_memory[4 * 1024 * 1024];
    static unsigned char heap[1024 * 1024];
    heap_init(heap, sizeof(heap));
    struct js *js = js_create(js_memory, sizeof(js_memory));
    js_set(
        js,
        js_glob(js),
        "print",
        js_mkfun(js_print)
    );
    const char *source =
        "let answer = 6 * 7;"
        "print('Hello from Elk');"
        "print(answer);";
    jsval_t result = js_eval(js, source, ~0U);
    if (js_type(result) == JS_ERR) {
        printf("%s\n", js_str(js, result));
        exit(1);
    }
    printf("JavaScript finished.\n");
}
