#include <stdio.h>
#include <assert.h>
#include "../../../include/linux_monitor/collectors/disk.h"

int main(void)
{
    disk_info_t info;

    int result = get_disk_info("/", &info);

    assert(result == 0);
    assert(info.total_bytes > 0);
    assert(info.used_bytes > 0);
    assert(info.available_bytes > 0);

    printf("=== TEST DU MODULE DISQUE ===\n");
    printf("Capacité totale : %lu octets\n",
           (unsigned long)info.total_bytes);
    printf("Espace utilisé : %lu octets\n",
           (unsigned long)info.used_bytes);
    printf("Espace disponible : %lu octets\n",
           (unsigned long)info.available_bytes);
    printf("Taux d'utilisation : %.2f %%\n",
           info.usage_percent);

    printf("Test réussi !\n");

    return 0;
}
