// Defines structs and functions for reading/maniputlating the underlying partition data/structure

#include "disk.h"
#include <sys/iosupport.h>
#include <ogc/disc_io.h>
#include <gccore.h>

struct Partition {
	const DISC_INTERFACE* disk;
	char name[10];
	uint32_t startsector;
	uint32_t openfiles;
	struct File* firstopen;
	mutex_t lock;
};

bool exfat_CreatePartition(struct Partition* partition, uint8_t* buffer);

void exfat_DestroyPartition(struct Partition* partition);
