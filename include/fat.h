// Structs and functions to manipulate the FAT
#pragma once

#include "partition.h"

struct Fat {

};

#define BADCLUSTER 0xFFFFFFF7
#define CLUSTER_CHAINEND 0xFFFFFFFF 
// Get the next cluster in this cluster chain
uint32_t exfat_ReadNextClusterChain(uint64_t cluster, struct Partition* partition);
