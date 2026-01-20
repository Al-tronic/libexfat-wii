#include "fat.h"

uint32_t exfat_ReadNextClusterChain(uint64_t cluster, struct Partition* partition)
{
	uint8_t buffer[4098] = {};
	uint32_t sectors = ((cluster + 1) * 4) % partition->sectorsize;
	partition->disk->readSectors(partition->startsector + partition->fatoffset +
		sectors, 1, buffer);
	uint32_t i = ((cluster + 1) * 4) * sectors
}
