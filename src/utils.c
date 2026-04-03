#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int safe_fgets(char *s, int n, FILE *stream)
{
    if (!fgets(s, n, stream)) {
        s[0] = '\0';
        return 0;
    }

    if (!strchr(s, '\n')) {
        int c;
        while ((c = getc(stream) != '\n') && c != EOF)
            ;
        return -1;
    }

    s[strcspn(s, "\n")] = '\0';
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

void discard_stdin_line()
{
    // You need to press Enter to continue
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
