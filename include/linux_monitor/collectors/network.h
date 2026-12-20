#ifndef LINUX_MONITOR_NETWORK_H
#define LINUX_MONITOR_NETWORK_H

#include <stdint.h>
#include <stddef.h>

#define MAX_IFACE_NAME 32
#define MAX_NETWORK_INTERFACES 16

typedef struct {
    char interface_name[MAX_IFACE_NAME];

    uint64_t rx_bytes;
    uint64_t rx_packets;
    uint64_t rx_errors;
    uint64_t rx_dropped;
    
    uint64_t tx_bytes;
    uint64_t tx_packets;
    uint64_t tx_errors;
    uint64_t tx_dropped;


} NetworkMetrics;

int collect_network_metrics(NetworkMetrics *metrics, size_t max_interfaces, size_t *count);
//char *get_network_interface_name();
//char *get_network_interface_ip(const char *interface_name);

#endif