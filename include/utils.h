#ifndef H_UTILS
#define H_UTILS

#include <stdio.h>

int safe_fgets(char *s, int n, FILE *stream);
void discard_stdin_line();

#endif