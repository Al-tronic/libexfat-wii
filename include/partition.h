// Defines structs and functions for reading/maniputlating the underlying partition data/structure

#include "disk.h"
#include <sys/iosupport.h>
#include <ogc/disc_io.h>
#include <gccore.h>

struct Partition {
	const DISC_INTERFACE* disk;
	char name[10];
	bool readonly;
	uint32_t startsector;
	uint64_t partitionoffset;
	uint64_t volumesize;
	uint32_t sectorsize;
	uint32_t sectorspercluster;
	uint32_t fatlength;
	uint32_t fatsize;
	bool dualfat; // true if theres 2 fats present
	uint32_t clustercount;
	uint32_t clusteroffset;
	uint32_t rootdir;
	uint32_t openfiles;
	struct File* firstopen;
	mutex_t lock;
};

bool exfat_CreatePartition(struct Partition* partition, uint8_t* buffer);

void exfat_DestroyPartition(struct Partition* partition);
