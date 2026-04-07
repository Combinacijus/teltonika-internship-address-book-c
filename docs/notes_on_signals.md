# HOW TO HANDLE SIGNALS

```
Name      Num  Default            Description                  Suggestion

✅ HANDLE (graceful exit)
SIGHUP     1   (Terminate)        Reload config / terminal hangup
SIGINT     2   (Terminate)        Ctrl+C, user interrupt
SIGQUIT    3   (Core dump)        Quit + core dump (handling prevents core dump)
SIGTERM    15  (Terminate)        Graceful termination request
SIGPWR     30  (Terminate)        Power failure warning

✅ HANDLE or IGNORE (graceful exit or ignore)
SIGPIPE    13  (Terminate)        Broken pipe (often ignored)

✅ IGNORE or HANDLE (ignore if not used else handle)
SIGUSR1    10  (Terminate)        User-defined signal 1
SIGUSR2    12  (Terminate)        User-defined signal 2

✅ SKIP (ignored by default, can be handled if needed)
SIGCHLD    17  (Ignore)           Child process exited
SIGURG     23  (Ignore)           Out-of-band socket data
SIGWINCH   28  (Ignore)           Terminal window resized
SIGIO      29  (Ignore)           Asynchronous I/O event

⚠️ DECIDE EACH ONE (default or handle or ignore)
SIGTSTP    20  (Stop)             Ctrl+Z terminal stop         (ignore)
SIGTTIN    21  (Stop)             Background read from TTY     (default)
SIGTTOU    22  (Stop)             Background write to TTY      (ignore)
SIGCONT    18  (Continue)         Resume stopped process       (default)

⚠️ CHANGE ONLY IF NEEDED (let terminate)
SIGALRM    14  (Terminate)         Alarm timer expired
SIGVTALRM  26  (Terminate)         Virtual timer expired
SIGPROF    27  (Terminate)         Profiling timer expired
SIGRTMIN   34  (Terminate)         Real-time signal range start
SIGRTMAX   64  (Terminate)         Real-time signal range end
SIGRTMIN…SIGRTMAX (Terminate)      Real-time queued signals

❌ DO NOT TOUCH (let terminate, keep default)
SIGILL     4   (Core dump)         Illegal instruction
SIGTRAP    5   (Core dump)         Debug breakpoint / trap
SIGABRT    6   (Core dump)         abort()
SIGBUS     7   (Core dump)         Bus error
SIGFPE     8   (Core dump)         Arithmetic error
SIGSEGV    11  (Core dump)         Segmentation fault
SIGSTKFLT  16  (Terminate)         Stack fault (obsolete)
SIGXCPU    24  (Core dump)         CPU time limit exceeded
SIGXFSZ    25  (Core dump)         File size limit exceeded
SIGSYS     31  (Core dump)         Bad system call

❌ IMPOSSIBLE to handle
SIGKILL    9   (Terminate)         Immediate kill (cannot catch/ignore)
SIGSTOP    19  (Stop)              Immediate stop (cannot catch/ignore)
```

## List of signals

```
1   SIGHUP     [Common / Useful]            -	Terminal hangup, daemon reload config, reopen logs
2   SIGINT     [Very common / Essential]    -	Keyboard interrupt (Ctrl+C), user-requested stop
3   SIGQUIT    [Common / Useful]            -	Quit request, usually terminates with core dump
4   SIGILL     [Rare / Debug only]          -	Illegal CPU instruction (programming error)
5   SIGTRAP    [Rare / Debug only]          -	Breakpoint or trace trap (debuggers)
6   SIGABRT    [Uncommon / Diagnostics]     -	abort() called, intentional crash
7   SIGBUS     [Rare / Hardware-related]    -	Invalid memory access (alignment, bus error)
8   SIGFPE     [Rare / Bug-related]         -	Arithmetic error (divide by zero, overflow)
9   SIGKILL    [Common / Administrative]    -	Immediate termination, cannot be handled
10  SIGUSR1    [Occasional / App-defined]   -	Custom application signal
11  SIGSEGV    [Common / Bug-related]       -	Segmentation fault, invalid memory access
12  SIGUSR2    [Occasional / App-defined]   -	Custom application signal
13  SIGPIPE    [Common / Useful to ignore]  -	Write to closed pipe or socket
14  SIGALRM    [Occasional / Optional]      -	Alarm or timer expired
15  SIGTERM    [Very common / Essential]    -	Graceful termination request (standard shutdown)
16  SIGSTKFLT  [Very rare / Obsolete]       -	Stack fault (mostly obsolete)
17  SIGCHLD    [Common / Context-dependent] -	Child process exited or stopped
18  SIGCONT    [Common / Job control]       -	Resume stopped process
19  SIGSTOP    [Common / Administrative]   -	Stop process immediately, cannot be handled
20  SIGTSTP    [Common / Terminal]          -	User suspend (Ctrl+Z)
21  SIGTTIN    [Rare / Terminal]            -	Background process read from tty
22  SIGTTOU    [Rare / Terminal]            -	Background process write to tty
23  SIGURG     [Rare / Specialized I/O]     -	Out-of-band data on socket
24  SIGXCPU    [Rare / Resource limits]     -	CPU time limit exceeded
25  SIGXFSZ    [Rare / Resource limits]     -	File size limit exceeded
26  SIGVTALRM  [Rare / Profiling]           -	Virtual CPU-time timer expired
27  SIGPROF    [Rare / Profiling]           -	Profiling timer expired
28  SIGWINCH   [Common / UI-related]        -	Terminal window size change
29  SIGIO      [Rare / Advanced I/O]        -	Asynchronous I/O event
30  SIGPWR     [Very rare / Platform-specif]-	Power failure / power warning
31  SIGSYS     [Rare / Bug-related]         -	Bad system call
34  SIGRTMIN   [Advanced / Specialized]     -	Start of real-time signal range
35–63 SIGRT*   [Advanced / IPC]             -	Real-time signals: queued, ordered, payload-capable
64  SIGRTMAX   [Advanced / Specialized]     -	End of real-time signal range
```

## Example code
```c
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
    write(STDERR_FILENO, prefix, sizeof prefix - 1);

    char buf[4];
    int i = 3;
    buf[i] = '\0';

    int n = sig;
    do {
        buf[--i] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    write(STDERR_FILENO, &buf[i], 3 - i);
    write(STDERR_FILENO, "\n", 1);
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

```