#include "partition.h"
#include "utils.h"
#include <sys/iosupport.h>
#include <string.h>
#include <errno.h>

struct GCC_PACKED MBREntry {
	uint8_t status;
	uint8_t CHSfirstaddr[3];
	uint8_t type;
	uint8_t CHSlastaddr[3];
	uint32_t LBA;
	uint32_t sectors;
};

enum VolumeFlags { ActiveFat = 1, VolumeDirty = 2, MediaFailure = 4 };

bool exfat_CreatePartition(struct Partition* partition, uint8_t* buffer)
{
	LWP_MutexInit(&partition->lock, false);
	// Handle MBR and GPT formatted disks
	if (buffer[510] == 0x55 && buffer[511] == 0xAA)
	{
		uint8_t tempbuf[4096] = {};
		for (int i = 0; i < 3; i++)
		{
			struct MBREntry entry = {};
			memcpy(&entry, &buffer[466 + (i * 16)], 16);
			entry.LBA = __builtin_bswap16(entry.LBA);
			partition->disk->readSectors(entry.LBA, 1, tempbuf);
			if (!strncmp((const char*)&(tempbuf[3]), "EXFAT   ", 8))
				continue;
			partition->startsector = entry.LBA;
		}
		if (!partition->startsector)
			return false;
		partition->volumesize = __builtin_bswap64(*(uint64_t*)&tempbuf[72]);
		partition->dualfat = (tempbuf[110] == 2);
		partition->sectorsize = tempbuf[108];
		partition->clustersize = tempbuf[109];
		partition->clustercount = __builtin_bswap32(*(uint32_t*)&tempbuf[92]);
		partition->clusteroffset = __builtin_bswap32(*(uint32_t*)&tempbuf[88]);
		partition->volumesize = __builtin_bswap64(*(uint64_t*)&tempbuf[72]);
		partition->readonly = !(partition->disk->features & FEATURE_MEDIUM_CANWRITE);
		partition->rootdir = __builtin_bswap32(*(uint32_t*)&tempbuf[96]);
		partition->fatlength =  __builtin_bswap32(*(uint32_t*)&tempbuf[84]);
		partition->fatoffset = __builtin_bswap32(*(uint32_t*)&tempbuf[80]);
		uint8_t flags = tempbuf[106];
		partition->activefat = flags & ActiveFat;
		if (flags & VolumeDirty || flags & MediaFailure)
		{
			errno = EIO;
			return false;
		}
		return true;
	}
	return false;
}

