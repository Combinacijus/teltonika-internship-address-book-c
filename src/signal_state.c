#define _POSIX_C_SOURCE 200809L

#include "signal_state.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t g_should_exit = 0;

static const int signals_terminate[] = {
    SIGHUP,
    SIGINT,
    SIGQUIT,
    SIGTERM,
    SIGPWR
};

static const int signals_ignored[] = {
    SIGPIPE,
    SIGUSR1,
    SIGUSR2,
    SIGTSTP,
    // SIGTTIN, // don't ignore intentionally
    SIGTTOU,
    // SIGCONT, // don't ignore intentionally
};

static void handle_signal_terminate(int sig)
{
    (void)sig;
    g_should_exit = 1;
    ssize_t ret = write(STDERR_FILENO, "\nSignal received, terminating...\n", 34);
    (void)ret;
}

static void handle_signal_ignore(int sig)
{
    static const char prefix[] = "\nSignal ignored: ";
    ssize_t ret = write(STDERR_FILENO, prefix, sizeof prefix - 1);

    char buf[4];
    int i = 3;
    buf[i] = '\0';

    int n = sig;
    do {
        buf[--i] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    ret = write(STDERR_FILENO, &buf[i], 3 - i);
    ret = write(STDERR_FILENO, "\n", 1);
    (void)ret;
}

void signal_state_init(void)
{
    struct sigaction sa_terminate = {0};
    struct sigaction sa_ignore = {0};

    sa_terminate.sa_handler = handle_signal_terminate;
    sa_ignore.sa_handler = handle_signal_ignore; // = SIG_IGN; // or can be just ignored

    if (sigemptyset(&sa_terminate.sa_mask) == -1)
        perror("sigemptyset");
    if (sigemptyset(&sa_ignore.sa_mask) == -1)
        perror("sigemptyset");

    for (size_t i = 0; i < sizeof(signals_terminate) / sizeof(signals_terminate[0]); i++)
        sigaction(signals_terminate[i],  &sa_terminate, NULL);

    for (size_t i = 0; i < sizeof(signals_ignored) / sizeof(signals_ignored[0]); i++)
    {
        if (sigaction(signals_ignored[i], &sa_ignore, NULL) == -1)
            perror("sigaction");
    }
}

int signal_should_exit(void)
{
    return g_should_exit;
}
