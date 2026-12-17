#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdint.h>
#include <sys/statvfs.h>

#include "../../include/linux_monitor/collectors/disk.h"

int get_disk_info(const char *path, disk_info_t *info)
{
    struct statvfs disk;

    if (path == NULL || info == NULL) {
        return -1;
    }

    if (statvfs(path, &disk) != 0) {
        perror("Erreur lors de la lecture du disque");
        return -1;
    }

    info->total_bytes = (uint64_t)disk.f_blocks * disk.f_frsize;
    info->available_bytes = (uint64_t)disk.f_bavail * disk.f_frsize;
    info->used_bytes = (uint64_t)disk.f_blocks * disk.f_frsize
                     - (uint64_t)disk.f_bfree * disk.f_frsize;

    if (info->total_bytes > 0) {
        info->usage_percent =
            (float)info->used_bytes * 100.0f / (float)info->total_bytes;
    } else {
        info->usage_percent = 0.0f;
    }

    return 0;
}
