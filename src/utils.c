#include "utils.h"
#include <stdio.h>
#include <string.h>

int safe_fgets(char *s, int n, FILE *stream)
{
    if (!fgets(s, n, stream)) {
        s[0] = '\0';
        return 0;
    }

    if (!strchr(s, '\n')) {
        while (getc(stream) != '\n');
        return -1;
    }

    s[strcspn(s, "\n")] = '\0';
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}