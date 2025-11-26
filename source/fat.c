#include "fat.h"

uint32_t exfat_ReadNextClusterChain(uint64_t cluster, struct Partition* partition)
{
	uint8_t buffer[4098] = {};
	uint32_t value = ((cluster + 1) * 4) % partition->sectorsize; 
	partition->disk->readSectors(partition->startsector + partition->fatoffset +

}
