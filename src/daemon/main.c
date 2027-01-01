#include <stdio.h>
#include <stdlib.h>

#include "../../include/linux_monitor/daemon/daemon.h"

int main(void)
{
    Daemon daemon;

    if (daemonInit(&daemon, 1) != 0) {
        fprintf(stderr, "Echec de l'initialisation du daemon\n");
        return EXIT_FAILURE;
    }

    printf("Daemon initialisé\n");

    daemonDestroy(&daemon);
    return EXIT_SUCCESS;
}