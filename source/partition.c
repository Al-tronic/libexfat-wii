#include "partition.h"
#include "utils.h"
#include <sys/iosupport.h>
#include <string.h>

struct GCC_PACKED MBREntry {
	uint8_t status;
	uint8_t CHSfirstaddr[3];
	uint8_t type;
	uint8_t CHSlastaddr[3];
	uint32_t LBA;
	uint32_t sectors;
};

bool exfat_CreatePartition(struct Partition* partition, uint8_t* buffer)
{
	LWP_MutexInit(&partition->lock, false);
	// Handle MBR and GPT formatted disks
	if (buffer[510] == 0x55 && buffer[511] == 0xAA)
	{
		for (int i = 0; i < 3; i++)
		{
			struct MBREntry entry = {};
			memcpy(&entry, &buffer[466 + (i * 16)], 16);
			entry.LBA = __builtin_bswap16(entry.LBA);
			uint8_t tempbuf[4096] = {};
			partition->disk->readSectors(entry.LBA, 1, tempbuf);
			if (!strncmp(&(tempbuf[3]), "EXFAT   ", 8))
				continue;
			partition->startsector = entry.LBA;
		}
		if (!partition->startsector)
			return false;
		return true;
	}
	return false;
}

