#ifndef COMMANDS_H
#define COMMANDS_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

typedef float (__cdecl *Integral)(float, float, float);
typedef char *(__cdecl *Translate)(long);

typedef struct {
    Integral integral;
    Translate translate;
    HMODULE module;
    int number;
} Library;

static int read_float(char *text, float *value)
{
    char *end;
    errno = 0;
    *value = strtof(text, &end);
    return !errno && *end == 0 && isfinite(*value);
}

static int run(Library *lib, int (*change)(Library *))
{
    char line[256];
    const char *spaces = " \t\r\n";
    while (fgets(line, sizeof(line), stdin)) {
        if (!strchr(line, '\n') && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            fprintf(stderr, "Line too long\n");
            continue;
        }
        char *args[5];
        int n = 0;
        char *word = strtok(line, spaces);
        while (word && n < 5) {
            args[n++] = word;
            word = strtok(NULL, spaces);
        }
        if (!n)
            continue;
        if (n == 1 && !strcmp(args[0], "q"))
            break;

        if (n == 1 && !strcmp(args[0], "0") && change) {
            if (change(lib))
                printf("Implementation %d\n", lib->number);
        } else if (n == 4 && !strcmp(args[0], "1")) {
            float a, b, e;
            if (!read_float(args[1], &a) || !read_float(args[2], &b) ||
                !read_float(args[3], &e) || e <= 0) {
                fprintf(stderr, "Invalid integral parameters\n");
                continue;
            }
            float value = lib->integral(a, b, e);
            if (isfinite(value))
                printf("%.9g\n", value);
            else
                fprintf(stderr, "Integration step too small\n");
        } else if (n == 2 && !strcmp(args[0], "2")) {
            char *end;
            errno = 0;
            long x = strtol(args[1], &end, 10);
            if (errno || *end) {
                fprintf(stderr, "Invalid integer\n");
                continue;
            }
            char *value = lib->translate(x);
            if (!value) {
                fprintf(stderr, "Allocation failed\n");
                return 1;
            }
            puts(value);
            HeapFree(GetProcessHeap(), 0, value);
        } else {
            fprintf(stderr, "Invalid command\n");
        }
    }
    return ferror(stdin) || ferror(stdout);
}

#endif
