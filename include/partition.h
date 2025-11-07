// Defines structs and functions for reading/maniputlating the underlying partition data/structure

#include "disk.h"
#include <sys/iosupport.h>

struct Partition {
	const DISC_INTERFACE* disk;
	
	uint32_t openfiles;
	struct File* firstopen;
	mutex_t lock;
};

bool exfat_InitPartition(struct Partition* partition);
