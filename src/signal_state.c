#define _POSIX_C_SOURCE 200809L

#include "signal_state.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t g_should_exit = 0;

static void handle_signal(int sig)
{
    (void)sig;
    g_should_exit = 1;
    ssize_t ignored = write(STDERR_FILENO, "\nSignal received\n", 18);
    (void)ignored;
}

void signal_state_init(void)
{
    struct sigaction sa = {0};
    sa.sa_handler = handle_signal;

    sigaction(SIGINT,  &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGHUP,  &sa, NULL);
}

int signal_should_exit(void)
{
    return g_should_exit;
}
