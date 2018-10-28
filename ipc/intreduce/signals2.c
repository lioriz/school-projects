#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

volatile sig_atomic_t got_usr1;

void sigusr1_handler(int sig)
{
    got_usr1 = 1;
}

void sigint_handler(int sig)
{
    write(0, "Ahhh! SIGINT!\n", 14);
}

int main(void)
{
    struct sigaction sa;
    struct sigaction sb;

    got_usr1 = 0;

    sa.sa_handler = sigusr1_handler;
    sa.sa_flags = SA_RESTART; // 0 or SA_RESTART
    sigemptyset(&sa.sa_mask);

    printf("\n\nhallo\n\n");

    sb.sa_handler = sigint_handler;
    sb.sa_flags = SA_RESTART; // 0 or SA_RESTART
    sigemptyset(&sb.sa_mask);

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    if (sigaction(SIGINT, &sb, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    while (!got_usr1) {
        printf("PID %d: working hard...\n", getpid());
        sleep(1);
    }

    printf("Done in by SIGUSR1!\n");

    return 0;
}