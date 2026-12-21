#ifndef LINUX_MONITOR_COLLECTORS_DISK_H
#define LINUX_MONITOR_COLLECTORS_DISK_H

#include <stdint.h>
#include <stdbool.h>

typedef struct disk_info {
    uint64_t total_bytes;
    uint64_t used_bytes;
    uint64_t available_bytes;
    float usage_percent;
} disk_info_t;

int get_disk_info(const char *path, disk_info_t *info);

unsigned int get_disk_count();
int get_disk_info_by_index(unsigned int index, disk_info_t *info);
char* get_disk_name_by_index(unsigned int index);
#endif
