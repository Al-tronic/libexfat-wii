// Defines structs and functions for reading/maniputlating the underlying partition data/structure

#include "disk.h"
#include <sys/iosupport.h>
#include <ogc/disc_io.h>
#include <gccore.h>

struct Partition {
	alignas(4) const DISC_INTERFACE* disk;
	char name[10];
	bool readonly;
	uint32_t startsector;
	uint64_t volumesize;
	uint32_t sectorsize;
	uint32_t clustersize;
	uint32_t fatlength;
	uint32_t fatoffset;
	bool dualfat; // true if theres 2 fats present
	uint8_t activefat;
	uint32_t clustercount;
	uint32_t clusteroffset;
	uint32_t rootdir;
	uint32_t cwdcluster;
	uint32_t openfiles;
	struct File* firstopen;
	struct File* lastopen; // most recently opened file
	mutex_t lock;
};

bool exfat_CreatePartition(struct Partition* partition, uint8_t* buffer);

void exfat_DestroyPartition(struct Partition* partition);
