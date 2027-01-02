#include <stdio.h>
#include <stdlib.h>

#include "../../include/linux_monitor/daemon/daemon.h"

int main(void)
{
    Daemon daemon;
    static Sample sample;

    if (daemonInit(&daemon, 1) != 0) {
        fprintf(stderr, "Echec de l'initialisation du daemon\n");
        return EXIT_FAILURE;
    }

    printf("Daemon initialisé\n");

    int status = daemonRun(&daemon, &sample, 0);

    daemonDestroy(&daemon);
    return status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}