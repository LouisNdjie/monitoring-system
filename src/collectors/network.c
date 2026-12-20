#include "../../include/linux_monitor/collectors/network.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

int collect_network_metrics (NetworkMetrics *metrics, size_t max_interfaces, size_t *count) {

    if (metrics == NULL || count == NULL || max_interfaces == 0)
        return -1;

    *count = 0;

    FILE *fp = fopen("/proc/net/dev", "r");
    if (fp == NULL) {
        return -1;
    }

    char buffer[512];

    if(fgets(buffer, sizeof(buffer), fp) == NULL || fgets(buffer, sizeof(buffer), fp) == NULL) {
        fclose(fp);
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL && *count < max_interfaces) {
        char *colon = strchr(buffer, ':');
        if (colon == NULL) {
            continue;
        }

        *colon = ' ';

        char ifname[64] = {0};
        uint64_t rx_b = 0, rx_p = 0, rx_e = 0, rx_d = 0;
        uint64_t rx_dummy1 = 0, rx_dummy2 = 0, rx_dummy3 = 0, rx_dummy4 = 0;
        uint64_t tx_b = 0, tx_p = 0, tx_e = 0, tx_d = 0;

        int items = sscanf(buffer, "%63s %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 
                                    "%" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 
                                    " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64,
                            ifname,
                        &rx_b, &rx_p, &rx_e, &rx_d,
                        &rx_dummy1, &rx_dummy2, &rx_dummy3, &rx_dummy4,
                        &tx_b, &tx_p, &tx_e, &tx_d);
        
        if (items >= 13) {
            NetworkMetrics *m = &metrics[*count];

            strncpy(m->interface_name, ifname, MAX_IFACE_NAME - 1);
            m->interface_name[MAX_IFACE_NAME - 1] = '\0';

            m->rx_bytes = rx_b;
            m->rx_packets = rx_p;
            m->rx_errors = rx_e;
            m->rx_dropped = rx_d;

            m->tx_bytes = tx_b;
            m->tx_packets = tx_p;
            m->tx_errors = tx_e;
            m->tx_dropped = tx_d;

            (*count)++;
        }
    }
    fclose(fp);
    return 0;

}